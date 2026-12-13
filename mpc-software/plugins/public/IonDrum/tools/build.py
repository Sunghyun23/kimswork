#!/usr/bin/env python3
"""Build independent local ION DRUM; do not install or publish."""
import os,subprocess,sys
from pathlib import Path
P=Path(__file__).resolve().parents[1];root=P.parents[3]
env=dict(os.environ,ZIG_GLOBAL_CACHE_DIR=str(P/'build/zig-global-cache'),ZIG_LOCAL_CACHE_DIR=str(P/'build/zig-local-cache'))
subprocess.run([sys.executable,str(root/'mpc-software/scripts/build_plugin.py'),'IonDrum','--target','all'],env=env,check=True)
subprocess.run([sys.executable,str(P/'tools/render_preview.py')],check=True)
