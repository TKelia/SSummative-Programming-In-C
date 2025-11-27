#!/usr/bin/env bash

LOG_FILE="system_monitor.log"
CPU_THRESHOLD=80
MEM_THRESHOLD=80
DISK_THRESHOLD=80

log() {
    local msg="$1"
    echo "$(date '+%Y-%m-%d %H:%M:%S') - $msg" | tee -a "$LOG_FILE"
}

check_commands() {
    local missing=0
    for cmd in top free df ps awk sed grep; do
        if ! command -v "$cmd" >/dev/null 2>&1; then
            echo "[ERROR] Required command '$cmd' not found. Please install it." >&2
            missing=1
        fi
    done
    return $missing
}

get_cpu_usage() {
    top -bn1 | grep '%Cpu' | awk '{print 100 - $8}' | awk '{printf "%d", $1}'
}

get_mem_usage() {
    free | awk '/Mem:/ {printf "%d", ($3/$2)*100}'
}

get_disk_usage() {
    df / | awk 'NR==2 {gsub("%","",$5); print $5}'
}

view_status() {
    local cpu mem disk
    cpu=$(get_cpu_usage)
    mem=$(get_mem_usage)
    disk=$(get_disk_usage)

    echo "Current System Status:"
    echo "  CPU Usage:  $cpu%"
    echo "  Memory Use: $mem%"
    echo "  Disk Use:   $disk%"

    log "STATUS - CPU=${cpu}% MEM=${mem}% DISK=${disk}%"

    if (( cpu > CPU_THRESHOLD )); then
        log "ALERT - CPU usage above threshold (${CPU_THRESHOLD}%)"
    fi
    if (( mem > MEM_THRESHOLD )); then
        log "ALERT - Memory usage above threshold (${MEM_THRESHOLD}%)"
    fi
    if (( disk > DISK_THRESHOLD )); then
        log "ALERT - Disk usage above threshold (${DISK_THRESHOLD}%)"
    fi
}

set_thresholds() {
    read -rp "Enter CPU threshold (%): " cpu
    read -rp "Enter Memory threshold (%): " mem
    read -rp "Enter Disk threshold (%): " disk

    if [[ ! "$cpu" =~ ^[0-9]+$ || ! "$mem" =~ ^[0-9]+$ || ! "$disk" =~ ^[0-9]+$ ]]; then
        echo "Invalid threshold values. Must be integers." >&2
        return
    fi
    CPU_THRESHOLD=$cpu
    MEM_THRESHOLD=$mem
    DISK_THRESHOLD=$disk
    log "Thresholds updated: CPU=$CPU_THRESHOLD MEM=$MEM_THRESHOLD DISK=$DISK_THRESHOLD"
}

view_logs() {
    if [[ ! -f "$LOG_FILE" ]]; then
        echo "No logs yet."
        return
    fi
    echo "--- Last 50 log lines ---"
    tail -n 50 "$LOG_FILE"
}

clear_logs() {
    : > "$LOG_FILE"
    echo "Logs cleared."
}

monitor_loop() {
    read -rp "Enter interval in seconds (e.g., 60): " interval
    if [[ ! "$interval" =~ ^[0-9]+$ || "$interval" -le 0 ]]; then
        echo "Invalid interval." >&2
        return
    fi
    log "Starting monitoring loop with interval ${interval}s"
    while true; do
        view_status
        sleep "$interval"
    done
}

show_menu() {
    cat <<EOF

===== System Monitoring Script =====
1) View system status now
2) Set alert thresholds
3) View logs
4) Clear logs
5) Start periodic monitoring loop
0) Exit
EOF
}

main() {
    if ! check_commands; then
        echo "Missing required commands. Exiting." >&2
        exit 1
    fi

    while true; do
        show_menu
        read -rp "Choose an option: " choice
        case "$choice" in
            1) view_status ;;
            2) set_thresholds ;;
            3) view_logs ;;
            4) clear_logs ;;
            5) monitor_loop ;;
            0) echo "Exiting."; exit 0 ;;
            *) echo "Invalid option." ;;
        esac
    done
}

main "$@"
