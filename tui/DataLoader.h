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

#ifndef ATLAS_DATALOADER_H
#define ATLAS_DATALOADER_H

#include "Panel.h"

// Loads metrics and system data from a run directory and populates the corresponding panels
void DataLoader_loadMetrics(const char* run_path, Panel* metricsPanel, Panel* systemPanel);

#endif