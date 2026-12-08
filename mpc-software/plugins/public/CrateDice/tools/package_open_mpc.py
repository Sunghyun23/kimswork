#!/usr/bin/env python3
"""Make catalog transport zips from the clean public SDK ZIP, preserving personal Content."""
import argparse,json,subprocess,zipfile
from pathlib import Path
p=Path(__file__).resolve().parents[1]
a=argparse.ArgumentParser();a.add_argument('--catalog-tools',required=True,type=Path,help='tools directory in a current open-mpc/mpc-vst-plugins checkout');args=a.parse_args()
tools=args.catalog_tools.resolve();manifest=json.loads((p/'plugin.json').read_text());version=manifest['version'];source=p/'dist'/f'crate-dice-{version}-mpc.zip';out=p/'build/open-mpc-dist'
if not source.is_file():raise SystemExit('Package the clean SDK release ZIP first.')
for script in ('sdk_release.py','catalog_check.py'):
 if not (tools/script).is_file():raise SystemExit('Missing upstream tool: '+script)
subprocess.run(['python3',str(tools/'sdk_release.py'),str(source),'--version',version,'--id','crate-dice','--repo','Sunghyun23/kimswork','--license','MIT','--out',str(out),'--','--asset-name','crate-dice','--user-data','Content'],check=True)
for arch in ('armv7','aarch64'):
 path=out/f'crate-dice-{version}-mpc-{arch}.zip'
 with zipfile.ZipFile(path) as z:
  meta=json.loads(z.read(next(n for n in z.namelist() if n.endswith('/mpc-plugin.json'))))
  if meta.get('user_data')!=['Content']:raise SystemExit('Catalog package must preserve all personal Content.')
  if any(n.lower().endswith(('.wav','.aif','.aiff','.m4a','.mp3','.flac','.gdbank','.cdkit','.mid','.xpj','.xpm','.xpl')) for n in z.namelist()):raise SystemExit('Refusing sample or personal kit payload in public package.')
 subprocess.run(['python3',str(tools/'catalog_check.py'),str(path),'--catalog','--require-portable','--expect-id','crate-dice','--expect-repo','Sunghyun23/kimswork'],check=True)
print(out)
