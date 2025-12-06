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

#include "SystemPanel.h"
#include "Terminal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ncurses.h>

#define DEFAULT_OFFSET 22

// --- Rendering Logic ---

// Custom drawer that handles dynamic resizing and aligned Key-Value pairs
static void SystemPanel_drawItem(Panel* panel, int index, int y, int x, int w, bool selected) {
    PanelItem* item = Panel_getItem(panel, index);
    if (!item) return;
    char* text = item->text;
    char* separator = strchr(text, '\t');

    // 1. Dynamic Layout Calculation
    // If width is tight (< 32), shrink the key column to reserve space for values
    int val_x_offset = (w < 32) ? (w - 8) : DEFAULT_OFFSET;
    if (val_x_offset < 2) val_x_offset = 2; // Safety clamp

    // 2. Draw Background
    if (selected) attron(Terminal_colors[TEXT_SELECTED]);
    else attron(Terminal_colors[TEXT_NORMAL]);
    mvhline(y, x, ' ', w);

    // 3. Draw Text Content
    if (separator) {
        int key_len = separator - text;
        int max_key_len = val_x_offset - 1; 
        
        // --- Draw Key (Left) ---
        if (!selected) attron(Terminal_colors[TEXT_DIM]);
        
        if (key_len > max_key_len) {
            mvprintw(y, x, "%.*s..", (max_key_len > 2 ? max_key_len - 2 : 0), text);
        } else {
            mvprintw(y, x, "%.*s", key_len, text);
        }
        
        if (!selected) attroff(Terminal_colors[TEXT_DIM]);

        // --- Draw Value (Right) ---
        int abs_val_x = x + val_x_offset;
        int available_width = w - val_x_offset; 
        char* val = separator + 1;
        int val_len = strlen(val);

        if (!selected) attron(Terminal_colors[TEXT_BRIGHT]);
        attron(A_BOLD); 

        if (val_len > available_width) {
            mvprintw(y, abs_val_x, "%.*s..", (available_width > 2 ? available_width - 2 : 0), val);
        } else {
            mvprintw(y, abs_val_x, "%s", val);
        }

        attroff(A_BOLD);
        if (!selected) attroff(Terminal_colors[TEXT_BRIGHT]);

    } else {
        // Fallback for simple text lines
        if (!selected) attron(Terminal_colors[TEXT_DIM]);
        mvprintw(y, x, "%.*s", w, text);
        if (!selected) attroff(Terminal_colors[TEXT_DIM]);
    }

    // Cleanup attributes
    if (selected) attroff(Terminal_colors[TEXT_SELECTED]);
    else attroff(Terminal_colors[TEXT_NORMAL]);
}

// --- Lifecycle ---

Panel* SystemPanel_new(int x, int y, int w, int h) {
    Panel* p = Panel_new(x, y, w, h, "System Metrics");
    if (!p) return NULL;

    Panel_setDrawItem(p, SystemPanel_drawItem);
    
    return p;
}