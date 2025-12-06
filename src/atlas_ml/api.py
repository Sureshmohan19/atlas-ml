# +---------------------------------------------------------------------------+
# |  atlas - Terminal based ML experiment tracker                             |
# |                                                                           |
# |  A local ML tracker with a fast C based TUI.                              |  
# |  Everything runs in your terminal with zero network dependency.           |
# |                                                                           |
# |  Repository: https://github.com/Sureshmohan19/atlas-ml                    |
# +---------------------------------------------------------------------------+

import os
import time
import uuid
from .writer import RunWriter
from .sys_info import get_system_info
from .monitor import SystemMonitor

# Global State (Hidden from user)
_CURRENT_RUN = None

class ActiveRun:
    def __init__(self, config=None, name=None):
        self.id = str(uuid.uuid4())[:8]
        self.name = name or f"run-{self.id}"
        self.step = 0
        self.start_time = time.time()
        
        # Setup Directory
        self.root_dir = "atlas_runs" 
        self.run_dir = os.path.join(self.root_dir, self.name)
        os.makedirs(self.run_dir, exist_ok=True)
        
        # Update Symlink (Points 'latest-run' to this folder)
        symlink = os.path.join(self.root_dir, "latest-run")
        if os.path.lexists(symlink):
            os.remove(symlink)
        try:
            os.symlink(self.name, symlink)
        except OSError:
            # Fallback if symlinks aren't supported or permission denied
            pass

        # Initialize Components
        self.writer = RunWriter(self.run_dir)
        self.monitor = SystemMonitor(self.writer)

        # Write Static Files
        self.writer.write_config(config or {})
        
        meta = get_system_info()
        meta["id"] = self.id
        meta["name"] = self.name
        self.writer.write_metadata(meta)

        # Start Monitor
        self.monitor.start(lambda: self.step)
        
        print(f" atlas: Run {self.name} initialized")

    def log(self, metrics):
        self.step += 1
        now = time.time()
        
        entry = {
            "_step": self.step,
            "_timestamp": now,
            "_runtime": now - self.start_time,
            **metrics
        }
        
        self.writer.log_metrics(entry)
        
        # Update summary with latest values + status
        summary_update = metrics.copy()
        summary_update.update({
            "status": "RUNNING",
            "_step": self.step,
            "_runtime": now - self.start_time
        })
        self.writer.update_summary(summary_update)

    def finish(self):
        self.monitor.stop()
        
        self.writer.update_summary({
            "status": "FINISHED",
            "_runtime": time.time() - self.start_time
        })
        print(f" atlas: Run {self.name} finished")

# --- Public API Functions ---

def init(config=None, name=None, project=None):
    """
    Starts a new experiment run.
    
    Args:
        config (dict): Hyperparameters to log.
        name (str): Optional name for the run.
        project (str): Optional project grouping (unused in v1).
    """
    global _CURRENT_RUN
    if _CURRENT_RUN:
        print(" atlas: Warning - Run already active. Finishing previous run.")
        finish()
    _CURRENT_RUN = ActiveRun(config=config, name=name)

def log(metrics):
    """
    Logs a dictionary of metrics to the current run.
    """
    if _CURRENT_RUN:
        _CURRENT_RUN.log(metrics)

def finish():
    """
    Stops the background monitors and marks the run as finished.
    """
    global _CURRENT_RUN
    if _CURRENT_RUN:
        _CURRENT_RUN.finish()
        _CURRENT_RUN = None