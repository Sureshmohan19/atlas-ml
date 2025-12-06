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

#ifndef ATLAS_SYSTEMPANEL_H
#define ATLAS_SYSTEMPANEL_H

#include "Panel.h"

// Lifecycle: Creates the side panel showing real-time system stats (CPU/RAM)
Panel* SystemPanel_new(int x, int y, int w, int h);

#endif // ATLAS_SYSTEMPANEL_H