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

#ifndef ATLAS_RUNPANEL_H
#define ATLAS_RUNPANEL_H

#include "Panel.h"
#include "Storage.h"

// Lifecycle: Creates the side panel showing run metadata and configuration
Panel* RunPanel_new(int x, int y, int w, int h);

// Data Management: Populates the panel with data parsed from storage files
void RunPanel_setData(Panel* this, RunConfig* config, RunMetadata* meta, RunSummary* summary);

#endif // ATLAS_RUNPANEL_H