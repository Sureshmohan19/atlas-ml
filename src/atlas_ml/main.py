# +---------------------------------------------------------------------------+
# |  atlas - Terminal based ML experiment tracker                             |
# |                                                                           |
# |  A local ML tracker with a fast C based TUI.                              |  
# |  Everything runs in your terminal with zero network dependency.           |
# |                                                                           |
# |  Repository: https://github.com/Sureshmohan19/atlas-ml                     |
# +---------------------------------------------------------------------------+

import os
import sys

def main():
    """
    Entry point for atlas.
    Locates the compiled C binary and replaces the current Python process with it.
    """
    # Find the directory where this script (main.py) lives
    package_dir = os.path.dirname(os.path.abspath(__file__))
    
    # Define the binary name. 
    binary_name = "atlas_tui"
    binary_path = os.path.join(package_dir, binary_name)

    # Verify the binary exists
    if not os.path.exists(binary_path):
        print(f"\n[!] Critical Error: atlas binary not found at '{binary_path}'", file=sys.stderr)
        print("    The installation appears corrupt. Please try reinstalling.", file=sys.stderr)
        sys.exit(1)

    # Pass arguments to the C binary
    # sys.argv[0] is the python script name, so we construct the new command
    # starting with the binary path, followed by user arguments.
    cmd = [binary_path] + sys.argv[1:]
    
    try:
        # Replace the Python process with the C process
        # This preserves TUI signals (SIGINT, resize) correctly.
        os.execv(binary_path, cmd)
    except OSError as e:
        print(f"\n[!] Error executing atlas binary: {e}", file=sys.stderr)
        sys.exit(1)

if __name__ == '__main__':
    main()