#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_URL_LEN 512

typedef struct {
    char url[MAX_URL_LEN];
    int index;
} ThreadArg;

typedef struct {
    char *data;
    size_t size;
} Memory;

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    Memory *mem = (Memory *)userp;

    char *ptr = realloc(mem->data, mem->size + realsize + 1);
    if (!ptr) {
        return 0;
    }
    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->data[mem->size] = '\0';

    return realsize;
}

void *fetch_url(void *arg) {
    ThreadArg *targ = (ThreadArg *)arg;
    CURL *curl;
    CURLcode res;
    Memory chunk = {0};

    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Thread %d: Failed to initialize CURL.\n", targ->index);
        pthread_exit(NULL);
    }

    curl_easy_setopt(curl, CURLOPT_URL, targ->url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Thread %d: curl_easy_perform() failed: %s\n", targ->index, curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(chunk.data);
        pthread_exit(NULL);
    }

    curl_easy_cleanup(curl);

    char filename[64];
    snprintf(filename, sizeof(filename), "page_%d.txt", targ->index);
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Thread %d: Failed to open output file.\n", targ->index);
        free(chunk.data);
        pthread_exit(NULL);
    }
    fwrite(chunk.data, 1, chunk.size, f);
    fclose(f);

    printf("Thread %d: Saved %s to %s\n", targ->index, targ->url, filename);

    free(chunk.data);
    pthread_exit(NULL);
}

int main() {
    int n;
    printf("Enter number of URLs: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid number of URLs.\n");
        return 1;
    }

    pthread_t *threads = malloc(n * sizeof(pthread_t));
    ThreadArg *args = malloc(n * sizeof(ThreadArg));
    if (!threads || !args) {
        fprintf(stderr, "Memory allocation failure.\n");
        free(threads);
        free(args);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);

    for (int i = 0; i < n; ++i) {
        printf("URL %d: ", i + 1);
        scanf("%s", args[i].url);
        args[i].index = i + 1;
        if (pthread_create(&threads[i], NULL, fetch_url, &args[i]) != 0) {
            fprintf(stderr, "Failed to create thread %d.\n", i + 1);
        }
    }

    for (int i = 0; i < n; ++i) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();
    free(threads);
    free(args);

    return 0;
}
