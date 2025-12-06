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

#ifndef ATLAS_STORAGE_H
#define ATLAS_STORAGE_H

#include <stdbool.h>
#include <stddef.h>

// Forward declaration for cJSON struct
typedef struct cJSON cJSON;

// --- Data Structures ---

typedef struct RunConfig_ {
    cJSON* json; // Holds key-value hyperparameters
} RunConfig;

typedef struct RunMetadata_ {
    char* run_id;
    char* run_name;
    char* user;
    char* host;
    char* os;
    char* python;
    char* gpu_name;
    char* disk_total;
    char* ram_total;
    char* command;
    int cpu_count;
    int gpu_count;
} RunMetadata;

typedef struct RunSummary_ {
    char* status;
    double runtime;
    double timestamp;
    int step;
    int epoch;
    cJSON* json; // Holds additional summary fields
} RunSummary;

typedef struct MetricEntry_ {
    int step;
    double timestamp;
    cJSON* json; // Holds metric values for this step
} MetricEntry;

// --- Core File Operations ---

// Finds and returns the path to the most recent run directory.
// Usually resolves the 'latest-run' symlink inside the base_dir.
// base_dir The root directory containing runs (e.g., "atlas_runs")
char* Storage_findLatestRun(const char* base_dir);

// --- Config Operations ---
RunConfig* Storage_readConfig(const char* run_dir);
void Storage_freeRunConfig(RunConfig* config);

// --- Metadata Operations ---
RunMetadata* Storage_readMetadata(const char* run_dir);
void Storage_freeRunMetadata(RunMetadata* meta);

// --- Summary Operations ---
RunSummary* Storage_readSummary(const char* run_dir);
void Storage_freeRunSummary(RunSummary* summary);

// --- Metric Stream Operations ---

// Opens the metrics file for sequential reading and returns an opaque handle
void* Storage_openMetrics(const char* run_dir);

// Reads the next metric entry from an open metrics handle, or NULL if no more entries
MetricEntry* Storage_readNextMetric(void* handle);

// Closes an open metrics handle and releases associated resources
void Storage_closeMetrics(void* handle);

// Frees memory allocated for a MetricEntry structure
void Storage_freeMetricEntry(MetricEntry* entry);

#endif // ATLAS_STORAGE_H