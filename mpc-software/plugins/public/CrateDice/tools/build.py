#!/usr/bin/env python3
"""Build through the pinned SDK from APFS staging; never edit SDK or owner content."""
import argparse, json, shutil, subprocess, tempfile
from pathlib import Path
P=Path(__file__).resolve().parents[1]
SDK=P.parents[2]/'third_party/mpc-plugin-builder-sdk'
a=argparse.ArgumentParser();a.add_argument('--target',choices=['native','all'],default='native');args=a.parse_args()
expected=json.loads((P.parents[2]/'third_party/sdk.lock.json').read_text())['commit']
actual=subprocess.check_output(['git','rev-parse','HEAD'],cwd=SDK,text=True).strip()
if actual!=expected:raise SystemExit('SDK commit mismatch')
# exFAT AppleDouble files end with .cpp too; the unchanged SDK compiles that glob.
# A clean source staging copy prevents them from entering the compilation.
with tempfile.TemporaryDirectory(prefix='crate-dice-build-') as directory:
    stage=Path(directory)/'CrateDice'
    shutil.copytree(P,stage,ignore=shutil.ignore_patterns('._*','build','__pycache__'))
    command=['python3',str(SDK/'tools/build.py'),str(stage),'--target',args.target]
    if args.target=='native':command+=['--toolchain','gcc']
    subprocess.run(command,check=True)
    shutil.copytree(stage/'build',P/'build',dirs_exist_ok=True)
    print('Crate Dice build copied to',P/'build')
