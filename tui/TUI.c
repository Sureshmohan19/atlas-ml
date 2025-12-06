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

#include "TUI.h"
#include "Log.h"
#include "Panel.h"
#include "Storage.h"
#include "Terminal.h"
#include "Constants.h"
#include "RunPanel.h"
#include "DataLoader.h"
#include "FunctionBar.h"
#include "SystemPanel.h"
#include "MetricsPanel.h"
#include "ScreenManager.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <cjson/cJSON.h>

// --- App Context ---

typedef struct {
    char* run_path;
    Panel* runPanel;
    Panel* metricsPanel;
    Panel* systemPanel;
    FunctionBar* funcBar;
    ScreenManager* sm;
} AppContext;

// --- Callbacks ---

// Triggered by ScreenManager timer to reload data from disk
static void on_refresh(void* userdata) {
   AppContext* ctx = (AppContext*)userdata;

   // 1. Reload Metrics (Preserve selection)
   int saved_metrics_selection = Panel_getSelectedIndex(ctx->metricsPanel);
   DataLoader_loadMetrics(ctx->run_path, ctx->metricsPanel, ctx->systemPanel);
   Panel_setSelected(ctx->metricsPanel, saved_metrics_selection);

   // 2. Reload Metadata & Summary
   RunSummary* summary = Storage_readSummary(ctx->run_path);
   RunConfig* config = Storage_readConfig(ctx->run_path);
   RunMetadata* meta = Storage_readMetadata(ctx->run_path);

   if (summary || config || meta) { 
       RunPanel_setData(ctx->runPanel, config, meta, summary); 
   }
   
   // 3. Update Header & Status Bar
   if (summary) {
        ScreenManager_setHeaderStatus(ctx->sm, summary->status);
        ScreenManager_setHeaderRuntime(ctx->sm, summary->runtime);

        const char* r_name = (meta && meta->run_name) ? meta->run_name : "Unknown";
        const char* status = summary->status ? summary->status : "UNKNOWN";

        FunctionBar_setContext(ctx->funcBar, 
            " Run: %s | State: %s | Runtime: %.0fs | Step: %d", 
            r_name,
            status, 
            summary->runtime, 
            summary->step
        );

        // Optimization: Stop auto-refresh if experiment is finished
        if (strcmp(status, "FINISHED") == 0 || 
            strcmp(status, "FAILED") == 0 || 
            strcmp(status, "CRASHED") == 0 || 
            strcmp(status, "STOPPED") == 0) {
            
            ScreenManager_setRefreshCallback(ctx->sm, NULL, NULL);
        }
   }
   
   Storage_freeRunSummary(summary);
   Storage_freeRunConfig(config);
   Storage_freeRunMetadata(meta);
}

// --- Main Entry Point ---

void runTUI(const char* base_dir) {
   // 1. Resolve Run Path
   char* run_path = Storage_findLatestRun(base_dir);
   if (!run_path) {
       fprintf(stderr, "ERROR: Could not resolve 'latest-run' in '%s'\n", base_dir);
       if (access(base_dir, F_OK) != 0) {
           fprintf(stderr, "       Directory '%s' does not exist.\n", base_dir);
       }
       return;
   }
   
   // 2. Initialize Logging
   char log_path[1024];
   snprintf(log_path, sizeof(log_path), "%s/debug.log", run_path);
   Log_init(log_path, LOG_LEVEL_INFO);
   
   LOG_INFO("--- TUI Session Started ---");
   LOG_INFO("Run Path: %s", run_path);
   
   // 3. Load Initial Metadata for Header
   RunMetadata* meta = Storage_readMetadata(run_path);
   RunSummary* summary = Storage_readSummary(run_path);
   
   char header_text[256];
   if (meta && meta->run_name) {
       snprintf(header_text, sizeof(header_text), "%s", meta->run_name);
   } else if (summary && summary->status && strcmp(summary->status, "FINISHED") == 0) {
       snprintf(header_text, sizeof(header_text), "Experiment Snapshot");
   } else {
       snprintf(header_text, sizeof(header_text), "Running Experiment");
   }

   // 4. Initialize Terminal & ScreenManager
   Terminal_init(true);
   ScreenManager* sm = ScreenManager_new(header_text, 1.0);

   Storage_freeRunMetadata(meta);
   Storage_freeRunSummary(summary);

   const char* keys[] = {"h", "q", NULL};
   const char* labels[] = {"Help", "Quit", NULL};
   FunctionBar* fb = FunctionBar_new(keys, labels);
   ScreenManager_setFunctionBar(sm, fb);

   // 5. Construct Layout
   // Sidebar Left (Run Info) - Fixed 35 width
   Panel* runPanel = RunPanel_new(0, 0, 0, 0);
   ScreenManager_addPanel(sm, runPanel, SIDEBAR_DEFAULT_WIDTH);

   // Main Content (Metrics) - Auto width (0)
   Panel* metricsPanel = MetricsPanel_new(0, 0, 0, 0);
   ScreenManager_addPanel(sm, metricsPanel, 0);
   
   // Sidebar Right (System Info) - Fixed 35 width
   Panel* systemPanel = SystemPanel_new(0, 0, 0, 0);
   ScreenManager_addPanel(sm, systemPanel, SIDEBAR_DEFAULT_WIDTH);

   AppContext ctx;
   ctx.run_path = run_path;
   ctx.runPanel = runPanel;
   ctx.metricsPanel = metricsPanel;
   ctx.systemPanel = systemPanel;
   ctx.funcBar = fb;
   ctx.sm = sm; 

   // 6. Start Event Loop
   ScreenManager_setRefreshCallback(sm, on_refresh, &ctx);
   
   // Initial data load
   on_refresh(&ctx);
   
   ScreenManager_run(sm);

   // 7. Cleanup
   ScreenManager_delete(sm);
   Terminal_done();
   
   LOG_INFO("TUI Session Ended");
   Log_close();
   
   free(run_path);
}