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

#ifndef ATLAS_METRICSPANEL_H
#define ATLAS_METRICSPANEL_H

#include "Panel.h"

// Creates a new Metrics Grid Panel.
// This panel automatically arranges metric cards into a grid layout.
Panel* MetricsPanel_new(int x, int y, int w, int h);

// Adds a metric card to the grid.
// If the panel was recently cleared, this resets the internal state automatically.
void MetricsPanel_addMetric(Panel* panel, const char* name, float current_val, const float* values, int count);

// Updates layout when terminal resizes.
// Recalculates columns and row distribution.
void MetricsPanel_updateSize(Panel* panel, int w, int h);

#endif // ATLAS_METRICSPANEL_H