#!/usr/bin/env python3
import subprocess,sys,json,os,shutil
from pathlib import Path
P=Path(__file__).resolve().parents[1];SDK=P.parents[2]/'third_party/mpc-plugin-builder-sdk';B=P/'build';B.mkdir(exist_ok=True)
exe=B/'engine-test';cmd=['clang++','-std=c++17','-O2','-g','-fsanitize=undefined','-fno-sanitize-recover=all','-I'+str(SDK/'framework'),str(P/'tests/engine_test.cpp'),'-o',str(exe)]
subprocess.run(cmd,check=True)
notify=B/'notify-test';subprocess.run(cmd[:-3]+[str(P/'tests/notify_test.cpp'),'-o',str(notify)],check=True)
export=B/'export-test';subprocess.run(cmd[:-3]+[str(P/'tests/export_test.cpp'),'-o',str(export)],check=True)
pattern=B/'pattern-test';subprocess.run(cmd[:-3]+[str(P/'tests/pattern_test.cpp'),'-o',str(pattern)],check=True)
material=B/'material-test';subprocess.run(cmd[:-3]+[str(P/'tests/material_test.cpp'),'-o',str(material)],check=True)
folder=B/'export-test-data';shutil.rmtree(folder,ignore_errors=True)
logs={}
for name,cmd in [('material',[str(material)]),('pattern',[str(pattern)]),('engine',[str(exe)]),('notify',[str(notify)]),('ui',[sys.executable,str(P/'tests/ui_test.py')]),('export',[str(export),str(folder)]),('export_xml',[sys.executable,str(P/'tests/export_xml_test.py')]),('host128',[str(SDK/'.sdk-tools/host_sim'),str(B/'native/ion-drum.dylib'),'test','--seconds','3','--notes','24,26,31,33','--wav',str(B/'audition.wav')]),('skin',[sys.executable,str(SDK/'tools/validate.py'),str(P)])]:
 r=subprocess.run(cmd,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=dict(os.environ,ION_DRUM_TEST_MODE="1"));(B/(name+'.log')).write_text(r.stdout);print(name+': '+r.stdout[-1000:]);logs[name]={'exit':r.returncode,'log':str(Path('build')/(name+'.log'))}
 if r.returncode:raise SystemExit(r.returncode)
(P/'validation.json').write_text(json.dumps({'version':'0.3.4','status':'local development; not device tested','checks':logs,'hardware':{'tested':False,'cpu':'not measured on MPC','touch_qlink':'pending'}},indent=2)+'\n')
