/*
 * +---------------------------------------------------------------------------+
 * |  atlas - Terminal based ML experiment tracker                             |
 * |                                                                           |
 * |  A local ML tracker with a fast C based TUI.                              |
 * |  Everything runs in your terminal with zero network dependency.           |
 * |                                                                           |
 * |  Repository: https://github.com/Sureshmohan19/atlas-ml                    |
 * +---------------------------------------------------------------------------+
 */

#define _POSIX_C_SOURCE 200809L

#include "Log.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

// Global log state with mutex for thread safety
static struct {
    FILE* file;
    int level;
    pthread_mutex_t lock;
    bool initialized;
} g_log = {
    .file = NULL,
    .level = LOG_LEVEL_INFO,
    .lock = PTHREAD_MUTEX_INITIALIZER,
    .initialized = false
};

// TODO: Reduce this list in next version (simplify to ERROR, WARN, INFO, DEBUG)
static const char* level_names[] = {
    "",
    "EMERG",
    "ALERT",
    "CRIT",
    "ERROR",
    "WARN",
    "NOTICE",
    "INFO",
    "DEBUG"
};

// Generates current timestamp with millisecond precision
static void get_timestamp(char* buf, size_t size) {
    struct timeval tv;
    struct tm tm_info;
    
    gettimeofday(&tv, NULL);
    localtime_r(&tv.tv_sec, &tm_info);
    
    size_t len = strftime(buf, size, "%Y-%m-%d %H:%M:%S", &tm_info);
    snprintf(buf + len, size - len, ".%03ld", tv.tv_usec / 1000);
}

// Opens log file and sets up thread safety
bool Log_init(const char* log_file, int level) {
    pthread_mutex_lock(&g_log.lock);
    
    if (g_log.initialized && g_log.file) {
        fclose(g_log.file);
        g_log.file = NULL;
    }
    
    if (level < LOG_LEVEL_EMERG || level > LOG_LEVEL_DEBUG) {
        level = LOG_LEVEL_INFO;
    }
    
    g_log.level = level;
    
    g_log.file = fopen(log_file, "a");
    if (!g_log.file) {
        pthread_mutex_unlock(&g_log.lock);
        return false;
    }
    
    // Disable buffering for immediate writes (safety over performance)
    setbuf(g_log.file, NULL);
    
    g_log.initialized = true;
    
    // Direct write to avoid recursive locking during init
    char timestamp[32];
    get_timestamp(timestamp, sizeof(timestamp));
    fprintf(g_log.file, "%s [INFO] Logging initialized (level=%s, file=%s)\n", 
            timestamp, level_names[level], log_file);

    pthread_mutex_unlock(&g_log.lock);
    return true;
}

// Cleanly shuts down logging and closes file handle
void Log_close(void) {
    pthread_mutex_lock(&g_log.lock);
    
    if (g_log.initialized && g_log.file) {
        fprintf(g_log.file, "[INFO] Logging shutdown\n");
        fflush(g_log.file);
        fclose(g_log.file);
        g_log.file = NULL;
    }
    
    g_log.initialized = false;
    pthread_mutex_unlock(&g_log.lock);
}

// Thread-safe level update
void Log_setLevel(int level) {
    pthread_mutex_lock(&g_log.lock);
    if (level >= LOG_LEVEL_EMERG && level <= LOG_LEVEL_DEBUG) {
        g_log.level = level;
    }
    pthread_mutex_unlock(&g_log.lock);
}

// Main logging routine with mutex locking
void Log_write(int level, const char* fmt, ...) {
    // Quick check to avoid locking if level is too low
    if (!g_log.initialized || level > g_log.level) {
        return;
    }
    
    pthread_mutex_lock(&g_log.lock);
    
    if (!g_log.initialized || !g_log.file || level > g_log.level) {
        pthread_mutex_unlock(&g_log.lock);
        return;
    }
    
    if (level < LOG_LEVEL_EMERG || level > LOG_LEVEL_DEBUG) {
        pthread_mutex_unlock(&g_log.lock);
        return;
    }
    
    char timestamp[32];
    get_timestamp(timestamp, sizeof(timestamp));
    
    fprintf(g_log.file, "%s [%s] ", timestamp, level_names[level]);
    
    va_list args;
    va_start(args, fmt);
    vfprintf(g_log.file, fmt, args);
    va_end(args);
    
    fprintf(g_log.file, "\n");
    
    // Always flush critical errors immediately
    if (level <= LOG_LEVEL_CRIT) {
        fflush(g_log.file);
    }
    
    pthread_mutex_unlock(&g_log.lock);
}