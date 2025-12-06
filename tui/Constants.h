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

#ifndef CONSTANTS_H
#define CONSTANTS_H

// The fixed height of a single card in the grid
#define METRIC_CARD_HEIGHT 12       

// The absolute minimum width a card can shrink to before we force a new row.
#define METRIC_MIN_WIDTH 40    

// The preferred width for Run/System sidebars
#define SIDEBAR_DEFAULT_WIDTH 35

// The absolute minimum width we allow sidebars to shrink to
#define SIDEBAR_MIN_WIDTH 20

// The minimum width we want to preserve for the center (Metrics) panel
#define MAIN_PANEL_MIN_WIDTH 30

#endif // CONSTANTS_H