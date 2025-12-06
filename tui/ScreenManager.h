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

#ifndef ATLAS_SCREENMANAGER_H
#define ATLAS_SCREENMANAGER_H

#include <stdbool.h>
#include <stddef.h>

// Forward declarations
typedef struct Panel_ Panel;
typedef struct FunctionBar_ FunctionBar;
typedef struct ScreenManager_ ScreenManager;

// Event Handler Return Flags
typedef enum HandlerResult_ {
   HANDLED      = 0x01,  // Event was handled by a widget
   IGNORED      = 0x02,  // Event was ignored
   BREAK_LOOP   = 0x04,  // Request to exit main loop
   REFRESH      = 0x08,  // Trigger data reload
   REDRAW       = 0x10,  // Force screen redraw
   RESIZE       = 0x40,  // Trigger layout recalculation
} HandlerResult;

// --- Lifecycle ---
ScreenManager* ScreenManager_new(const char* header_text, double refresh_interval);
void ScreenManager_delete(ScreenManager* this);

// --- Layout & Panels ---
void ScreenManager_addPanel(ScreenManager* this, Panel* panel, int width);
Panel* ScreenManager_removePanel(ScreenManager* this, size_t index);
void ScreenManager_resize(ScreenManager* this);

// --- Focus Management ---
bool ScreenManager_setFocus(ScreenManager* this, size_t index);
Panel* ScreenManager_getFocused(ScreenManager* this);
size_t ScreenManager_getPanelCount(const ScreenManager* this);
Panel* ScreenManager_getPanel(const ScreenManager* this, size_t index);

// --- Components (Header/Footer) ---
void ScreenManager_setFunctionBar(ScreenManager* this, FunctionBar* bar);
void ScreenManager_setHeaderText(ScreenManager* this, const char* text);
void ScreenManager_setHeaderStatus(ScreenManager* this, const char* status);
void ScreenManager_setHeaderRuntime(ScreenManager* this, double runtime);

// --- Event Loop & Execution ---
int ScreenManager_run(ScreenManager* this);
void ScreenManager_forceRedraw(ScreenManager* this);

// --- Data Refresh Callbacks ---
typedef void (*ScreenManager_OnRefresh)(void* userdata);
void ScreenManager_setRefreshCallback(ScreenManager* this, ScreenManager_OnRefresh callback, void* userdata);

// --- Placeholders (Reserved for Future) ---
void ScreenManager_setStartTime(ScreenManager* this, const char* time);
void ScreenManager_setEndTime(ScreenManager* this, const char* time);

#endif // ATLAS_SCREENMANAGER_H