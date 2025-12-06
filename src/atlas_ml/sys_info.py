# +---------------------------------------------------------------------------+
# |  atlas - Terminal based ML experiment tracker                             |
# |                                                                           |
# |  A local ML tracker with a fast C based TUI.                              |  
# |  Everything runs in your terminal with zero network dependency.           |
# |                                                                           |
# |  Repository: https://github.com/Sureshmohan19/atlas-ml                     |
# +---------------------------------------------------------------------------+

import platform
import socket
import sys
import psutil
import getpass

def get_system_info():
    """Captures static environment metadata for the experiment run."""
    return {
        "user": getpass.getuser(),
        "host": socket.gethostname(),
        "os": platform.platform(),
        "python": platform.python_version(),
        "cpu_count": psutil.cpu_count(),
        "gpu_count": 0,      # Placeholder: To be updated with ctypes logic
        "gpu_name": "N/A",   # Placeholder
        "disk_total": f"{psutil.disk_usage('/').total / (1024**3):.1f}GB",
        "ram_total": f"{psutil.virtual_memory().total / (1024**3):.1f}GB",
        "command": " ".join(sys.argv)
    }