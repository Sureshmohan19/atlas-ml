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

#ifndef ATLAS_FUNCTIONBAR_H
#define ATLAS_FUNCTIONBAR_H

typedef struct FunctionBar_ FunctionBar;

FunctionBar* FunctionBar_new(const char* const* keys, const char* const* labels);

void FunctionBar_delete(FunctionBar* this);
void FunctionBar_setContext(FunctionBar* this, const char* fmt, ...);
void FunctionBar_draw(const FunctionBar* this, int width);

#endif