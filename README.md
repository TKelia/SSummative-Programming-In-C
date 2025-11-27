# Summative Programming in C

This repository contains five small projects I built to practise core systems programming concepts in C and shell scripting. Each project focuses on different ideas like structures, dynamic memory, file handling, function pointers, basic concurrency, and scripting.

All the code is meant to be simple enough for a student to understand and explain, but still show real concepts that matter in practice.

---

## Environment & Setup

I developed and tested these projects on **Windows** using **WSL (Windows Subsystem for Linux)** with an Ubuntu distribution. This gives me a Linux terminal while I still work from my normal Windows desktop.

General requirements:

- A Linux/WSL terminal (Ubuntu or similar)
- `gcc` (build-essential) for compiling C programs
- `bash` for the shell script
- For Project 5: `libcurl` and `pthread` development libraries

On Ubuntu you can install the basics with:

```bash
sudo apt-get update
sudo apt-get install -y build-essential libcurl4-openssl-dev
```

Then, in WSL, the repository is accessible under a path like:

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C"
```

From there you can go into each project folder and build/run it.

---

## Project 1 – Smart Traffic Control and Monitoring System (C)

**Folder:** `project1_traffic_system/`

This project simulates a very simple "smart" traffic control system for multiple intersections. There is no real hardware, so I model everything with C structures and simulate sensors and timing in software.

### Main ideas

- **Structures and pointers:**
  - `Lane` stores lane ID, number of vehicles, signal durations, current light state, and total wait time.
  - `Intersection` has an array of lanes.
  - `TrafficSystem` has a dynamically allocated array of intersections.
- **Dynamic memory:** intersections and lanes are created at runtime with `malloc` and freed at the end.
- **Dynamic timing:** the green light duration is adjusted based on how many vehicles are waiting in that lane.
- **Simulation of sensors:** each cycle randomly increases or decreases the number of vehicles per lane to act like IR sensors or button presses.
- **Basic concurrency simulation:** instead of real threads, I separate the logic into different functions (vehicle detection, timing adjustment, signal updates, and logging) and call them each cycle. Time-based state changes are handled with `time()` so lights change after their configured durations.
- **Logging and persistence:** after each cycle, the program appends summaries to `traffic_log.txt` so traffic data builds up over time.
- **Error handling:** the code checks for invalid states such as multiple green lights in the same intersection and logs an error.

### What the user can do

The program is menu-driven. When you run it, you can:

- Display current signal states for each intersection and lane.
- View recent traffic log entries from `traffic_log.txt`.
- Manually override a lane’s light (for example, to force green for an emergency vehicle).
- Run one full simulation cycle (sensors + dynamic timing + signal updates + logging).

### Build and run

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C/project1_traffic_system"
gcc traffic_system.c -o traffic_system
./traffic_system
```

---

## Project 2 – Automated System Monitoring Shell Script (Bash)

**Folder:** `project2_sys_monitor/`

This project is a Bash script that monitors basic system resources and logs them to a file with simple alerts.

### Main ideas

- **System monitoring:** uses standard Linux utilities:
  - `top` to get CPU usage,
  - `free` for memory usage,
  - `df` for disk usage.
- **Parsing and formatting:** uses tools like `awk` to extract percentage values from command output.
- **Thresholds and alerts:** allows the user to set custom thresholds for CPU, memory, and disk. When usage is above a threshold, the script records an alert in the log.
- **Logging with timestamps:** all status and alert messages are appended to `system_monitor.log` with time information.
- **Interactive menu:** text-based menu to:
  - view current status,
  - change thresholds,
  - view recent logs,
  - clear the log file,
  - or start a periodic monitoring loop.
- **Periodic monitoring:** runs in a loop with `sleep` so the script can automatically log system status every N seconds.
- **Error handling:** checks for required commands and validates user input for thresholds and intervals.

### Run

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C/project2_sys_monitor"
chmod +x sys_monitor.sh
./sys_monitor.sh
```

Use the menu to explore the different features.

---

## Project 3 – Student Management System using Structures (C)

**Folder:** `project3_student_mgmt/`

This project is a small, menu-based student management system in C that uses structures, dynamic memory, and file handling.

### Main ideas

- **`Student` structure:** stores ID, name, age, course, an array of grades, number of subjects, and GPA.
- **Dynamic array of students:**
  - All students are stored in a dynamically allocated array.
  - When a new student is added or deleted, the array is resized with `realloc`.
- **Persistent storage:**
  - Data is saved to and loaded from a binary file `students.dat`.
  - On startup, the program tries to read existing records.
  - After changes (add/update/delete), the file is updated so records are persistent.
- **CRUD operations:**
  - Add student: validates unique ID, age, subject count, and grade values.
  - Display students: prints ID, name, age, course, and GPA.
  - Update student: edit age and grades, then recompute GPA.
  - Delete student: remove a record by ID and shrink the dynamic array.
- **Search, sorting, and analytics:**
  - Search by ID is done with a simple linear scan.
  - Sorting by GPA is done with `qsort` and a custom comparator.
  - Class statistics: computes average GPA, min, and max across all students.
  - Top N students: prints the top N by GPA after sorting.
- **Validation and safety:** checks for invalid input values and handles memory allocation failures gracefully.

### Menu options

- `1` – Add student
- `2` – Display students
- `3` – Update student
- `4` – Delete student
- `5` – Class statistics
- `6` – Top N students
- `0` – Exit (saves data and frees memory)

### Build and run

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C/project3_student_mgmt"
gcc student_mgmt.c -o student_mgmt
./student_mgmt
```

---

## Project 4 – Dynamic Math and Data Processing Engine (C + Function Pointers)

**Folder:** `project4_data_engine/`

This project is a small data processing engine that uses function pointers to choose operations at runtime.

### Main ideas

- **Dataset structure:**
  - `Dataset` holds a dynamic array of integers and its size.
  - The dataset can be entered manually or loaded from a text file.
- **Function pointers for operations:**
  - Uses `typedef void (*Operation)(Dataset *);` and an array of function pointers.
  - Based on the user’s choice, the code calls the appropriate function through a pointer.
- **Supported operations:**
  - Sum of all elements.
  - Average value.
  - Maximum and minimum.
  - Sort ascending.
  - Sort descending.
  - Linear search for a specific value.
- **File I/O integration:**
  - Can load values from `data_input.txt` (first line: count, then values).
  - Can save the current dataset to `data_output.txt`.
- **Dynamic memory:**
  - Uses `realloc` to resize the dataset as needed.
  - Frees the array before the program exits.

### Menu options

- `1` – Input dataset manually
- `2` – Load dataset from `data_input.txt`
- `3` – Show dataset
- `4` – Sum
- `5` – Average
- `6` – Max
- `7` – Min
- `8` – Sort ascending
- `9` – Sort descending
- `10` – Search value
- `11` – Save dataset to `data_output.txt`
- `0` – Exit

### Build and run

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C/project4_data_engine"
gcc data_engine.c -o data_engine
./data_engine
```

---

## Project 5 – Multi-threaded Web Scraper (C, pthreads, libcurl)

**Folder:** `project5_web_scraper/`

The last project is a basic multi-threaded web scraper written in C. It uses POSIX threads to fetch multiple web pages in parallel and libcurl to handle HTTP requests.

### Main ideas

- **Threads per URL:**
  - The program first asks how many URLs the user wants to fetch.
  - For each URL, it creates a thread with its own small `ThreadArg` structure holding the URL and an index.
- **No shared data between threads:**
  - Each thread uses its own buffer and writes to its own output file (e.g., `page_1.txt`, `page_2.txt`).
  - Because of this design, threads don’t need mutexes or complex synchronization.
- **libcurl integration:**
  - Uses libcurl’s easy interface with a custom write callback to accumulate the response body in a dynamically allocated buffer.
  - On success, the content is written to a text file.
- **Error handling:**
  - Checks for CURL initialization errors.
  - Handles download errors and prints the libcurl error string.
  - Checks for file open and memory allocation failures.
- **Cleanup:**
  - Waits for all threads with `pthread_join`.
  - Calls `curl_global_cleanup` and frees any dynamic arrays.

### Build and run

Make sure `libcurl` and pthread support are installed (see top of this README). Then:

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C/project5_web_scraper"
gcc web_scraper.c -o web_scraper -lcurl -lpthread
./web_scraper
```

When prompted, enter the number of URLs and then each URL on its own line. The pages will be saved into `page_1.txt`, `page_2.txt`, and so on.

---

## GitHub Usage

To track all projects together, I use a single Git repository at the root of this folder.

Basic commands (from the root directory):

```bash
cd "/mnt/c/Users/ailek/OneDrive/Desktop/Summative Programing in C"
git init
git add .
git commit -m "Initial commit: C summative projects"
```

After creating a repo on GitHub, I can add it as a remote and push:

```bash
git remote add origin https://github.com/<your-username>/summative-programming-in-c.git
git branch -M main
git push -u origin main
```

This way all five projects live in one place, but each project has its own folder and is easy to run and explain separately.
