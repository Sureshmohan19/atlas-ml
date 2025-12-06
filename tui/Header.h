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

#ifndef ATLAS_HEADER_H
#define ATLAS_HEADER_H

// Opaque struct representing the top banner of the TUI
typedef struct Header_ Header;

// Creates a new Header instance.
Header* Header_new(const char* title);

// Frees memory associated with the Header.
void Header_delete(Header* this);

// Updates the title displayed on the right side of the header.
void Header_setTitle(Header* this, const char* title);

// Sets the status string (e.g., "RUNNING", "FINISHED").
void Header_setStatus(Header* this, const char* status);

// Sets the runtime duration in seconds.
void Header_setRuntime(Header* this, double runtime);

// Draws the header at the top of the screen (rows 0-3).
void Header_draw(const Header* this);

#endif // ATLAS_HEADER_H