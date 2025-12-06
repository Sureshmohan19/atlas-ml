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

#ifndef ATLAS_SPARKLINE_H
#define ATLAS_SPARKLINE_H

#include <stddef.h>

// Draws a high-resolution Braille sparkline chart on the ncurses window
void Sparkline_draw(const float* values, size_t count, int y, int x, int width, int height, int color);

#endif // ATLAS_SPARKLINE_H