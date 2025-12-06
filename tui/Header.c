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

#include "Header.h"
#include "Terminal.h"

#include <stdlib.h>
#include <string.h>
#include <ncurses.h>

struct Header_ {
    char* title;    // Usually the Run Name/ID
    char* status;   // e.g. "RUNNING"
    double runtime; // Elapsed time in seconds
};

Header* Header_new(const char* title) {
    Header* this = calloc(1, sizeof(Header));
    if (!this) return NULL;
    this->title = title ? strdup(title) : NULL;
    this->status = NULL;
    this->runtime = 0.0;
    return this;
}

void Header_delete(Header* this) {
    if (!this) return;
    free(this->title);
    free(this->status);
    free(this);
}

void Header_setTitle(Header* this, const char* title) {
    if (!this) return;
    free(this->title);
    this->title = title ? strdup(title) : NULL;
}

void Header_setStatus(Header* this, const char* status) {
    if (!this) return;
    free(this->status);
    this->status = status ? strdup(status) : NULL;
}

void Header_setRuntime(Header* this, double runtime) {
    if (!this) return;
    this->runtime = runtime;
}

void Header_draw(const Header* this) {
    if (!this) return;
    
    // Define color schemes for different parts of the header
    int border_color = Terminal_colors[GRAPH_LINE];
    int title_color = A_BOLD | Terminal_colors[GRAPH_LINE];
    int subtitle_color = Terminal_colors[TEXT_DIM];
    
    // --- 1. Top Border ---
    // Draws: ┌──────────────────────┐
    attron(border_color);
    mvaddch(0, 0, ACS_ULCORNER);
    mvhline(0, 1, ACS_HLINE, COLS - 2);
    mvaddch(0, COLS - 1, ACS_URCORNER);
    attroff(border_color);
    
    // --- 2. Content Line 1 (Brand & Title) ---
    // Draws sides: │ ...                    │
    attron(border_color);
    mvaddch(1, 0, ACS_VLINE);
    mvaddch(1, COLS - 1, ACS_VLINE);
    attroff(border_color);
    
    // Clear the line content area
    mvhline(1, 1, ' ', COLS - 2);
    
    // Left: Project Name and Version
    attron(title_color);
    mvprintw(1, 2, "atlas-ml v1.0.0");
    attroff(title_color);

    // Right: Run Title (e.g. "run-a1b2c3")
    if (this->title) {
        attron(Terminal_colors[TEXT_NORMAL]);
        mvprintw(1, COLS - strlen(this->title) - 3, "%s", this->title);
        attroff(Terminal_colors[TEXT_NORMAL]);
    }
    
    // --- 3. Content Line 2 (Subtitle & Stats) ---
    // Draws sides: │ ...                    │
    attron(border_color);
    mvaddch(2, 0, ACS_VLINE);
    mvaddch(2, COLS - 1, ACS_VLINE);
    attroff(border_color);
    
    // Clear the line content area
    mvhline(2, 1, ' ', COLS - 2);
    
    // Left: Tagline
    attron(subtitle_color);
    mvprintw(2, 2, "Terminal based ML experiment tracker");
    attroff(subtitle_color);
    
    // Right: Status and Runtime (e.g. "status: RUNNING | runtime: 120s")
    if (this->status || this->runtime > 0) {
        char info[128];
        if (this->status && this->runtime > 0) {
            snprintf(info, sizeof(info), "status: %s | runtime: %.0fs", 
                     this->status, this->runtime);
        } else if (this->status) {
            snprintf(info, sizeof(info), "status: %s", this->status);
        } else {
            snprintf(info, sizeof(info), "runtime: %.0fs", this->runtime);
        }
        
        attron(Terminal_colors[TEXT_DIM]);
        mvprintw(2, COLS - strlen(info) - 3, "%s", info);
        attroff(Terminal_colors[TEXT_DIM]);
    }
    
    // --- 4. Bottom Border ---
    // Draws: └──────────────────────┘
    attron(border_color);
    mvaddch(3, 0, ACS_LLCORNER);
    mvhline(3, 1, ACS_HLINE, COLS - 2);
    mvaddch(3, COLS - 1, ACS_LRCORNER);
    attroff(border_color);
}