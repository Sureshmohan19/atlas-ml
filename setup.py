#!/usr/bin/env python
# -*- coding: utf-8 -*-

# +---------------------------------------------------------------------------+
# |  atlas - Terminal based ML experiment tracker                             |
# |                                                                           |
# |  A local ML tracker with a fast C based TUI.                              |  
# |  Everything runs in your terminal with zero network dependency.           |
# |                                                                           |
# |  Repository: https://github.com/Sureshmohan19/atlas-ml                    |
# +---------------------------------------------------------------------------+

import os
import sys
import subprocess
import glob
from shutil import rmtree
from setuptools import find_packages, setup, Command
from setuptools.command.build_py import build_py

# Force metadata version 2.1 for compatibility with older twine
os.environ['SETUPTOOLS_USE_DISTUTILS'] = 'stdlib'

# --- Configuration ---
PACKAGE_NAME = 'atlas_ml'        
REQUIRES_PYTHON = '>=3.10.0'
C_SOURCE_DIR = "tui"             

# --- Python Version Check ---
CURRENT_PYTHON = sys.version_info[:2]
REQUIRED_PYTHON_TUPLE = (3, 10)

if CURRENT_PYTHON < REQUIRED_PYTHON_TUPLE:
    sys.stderr.write("""
==========================
Unsupported Python version
==========================
This package requires at least Python {}.{}.
You are currently using Python {}.{}.
""".format(*(REQUIRED_PYTHON_TUPLE + CURRENT_PYTHON)))
    sys.exit(1)

# --- Load Metadata ---
here = os.path.abspath(os.path.dirname(__file__))
about = {}

# IMPORTANT: Adjusted path for 'src' layout
version_path = os.path.join(here, "src", PACKAGE_NAME, "version.py")

if not os.path.exists(version_path):
    print(f"CRITICAL ERROR: version.py not found at: {version_path}")
    sys.exit(1)

with open(version_path, "r", encoding="utf-8") as f:
    exec(f.read(), about)

# Verify metadata loaded correctly
if '__version__' not in about or '__title__' not in about:
    print("CRITICAL ERROR: version.py does not contain __version__ or __title__")
    sys.exit(1)

# Load README
try:
    with open(os.path.join(here, 'README.md'), encoding='utf-8') as f:
        long_description = f.read()
except FileNotFoundError:
    long_description = about['__description__']


# --- Custom Build Command (Compiles C) ---
class BuildTUI(build_py):
    """
    Custom build command that compiles the C source using settings from Makefile.
    """
    def run(self):
        print("-" * 60)
        print(f" atlas: Building C TUI v{about['__version__']}...")
        print("-" * 60)

        # Define Paths
        source_dir = os.path.join(here, C_SOURCE_DIR)
        output_dir = os.path.join(here, "src", PACKAGE_NAME)
        binary_name = "atlas_tui"
        binary_path = os.path.join(output_dir, binary_name)

        # Find C files
        c_files = glob.glob(os.path.join(source_dir, "*.c"))
        if not c_files:
            print(f"Error: No .c files found in {source_dir}")
            sys.exit(1)

        # Check for Dependencies (pkg-config)
        self._check_dependency("ncursesw")
        self._check_dependency("libcjson")

        # Construct GCC Command
        cmd = [
            "gcc",
            "-O2", "-Wall", "-Wextra",
            f"-I{source_dir}",
            "-D_POSIX_C_SOURCE=200809L",
            *c_files,
            "-o", binary_path,
            "-lncursesw", "-lcjson", "-lm", "-lpthread"
        ]

        print(f"Compiling: {' '.join(cmd)}")

        try:
            subprocess.check_call(cmd)
            print(f"Successfully compiled: {binary_path}")
            os.chmod(binary_path, 0o755)
        except subprocess.CalledProcessError:
            print("\n Compilation Failed.")
            sys.exit(1)

        super().run()

    def _check_dependency(self, pkg_name):
        try:
            subprocess.check_call(["pkg-config", "--exists", pkg_name])
        except (subprocess.CalledProcessError, FileNotFoundError):
            print(f" Warning: '{pkg_name}' not found via pkg-config.")


# --- Upload Command ---
class UploadCommand(Command):
    """Support setup.py publish."""
    description = 'Build and publish the package.'
    user_options = []

    @staticmethod
    def status(s):
        print('\033[1m{0}\033[0m'.format(s))

    def initialize_options(self): pass
    def finalize_options(self): pass

    def run(self):
        try:
            self.status('Removing previous builds…')
            rmtree(os.path.join(here, 'dist'))
        except OSError:
            pass

        self.status('Building Source and Wheel…')
        os.system('{0} setup.py sdist bdist_wheel'.format(sys.executable))

        self.status('Uploading the package to PyPI via Twine…')
        os.system('twine upload dist/*')

        sys.exit()


# --- Main Setup ---
setup(
    name=about['__title__'],
    version=about['__version__'],
    description=about['__description__'],
    long_description=long_description,
    long_description_content_type='text/markdown',
    author=about['__author__'],
    author_email=about['__author_email__'],
    url=about['__url__'],
    license=about['__license__'],
    
    python_requires=REQUIRES_PYTHON,
    
    # Correctly map src directory
    package_dir={"": "src"},
    packages=find_packages(where="src"),
    
    # Include the binary we just compiled
    package_data={
        PACKAGE_NAME: ["atlas_tui"]
    },
    
    install_requires=[
        "psutil>=5.8.0",
    ],
    
    entry_points={
        'console_scripts': [
            f'atlas={PACKAGE_NAME}.main:main',
        ],
    },
    
    cmdclass={
        'build_py': BuildTUI,
        'upload': UploadCommand,
    },
    
    classifiers=[
        'License :: OSI Approved :: MIT License',
        'Programming Language :: Python :: 3',
        'Programming Language :: Python :: 3.10',
        'Programming Language :: C',
        'Operating System :: POSIX :: Linux',
        'Topic :: Scientific/Engineering :: Artificial Intelligence',
    ],
)