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

#ifndef ATLAS_COMMANDLINE_H
#define ATLAS_COMMANDLINE_H

typedef enum {
   CMD_SUCCESS,
   CMD_ERROR,
   CMD_EXIT
} CommandStatus;

int CommandLine_run(int argc, char** argv);

#endif