"""Validate original generated project fixtures, not third-party project payloads."""
from pathlib import Path
import subprocess,tempfile,xml.etree.ElementTree as E

def midi(path):
 b=path.read_bytes();assert b[:4]==b'MThd' and int.from_bytes(b[8:10],'big')==1 and int.from_bytes(b[12:14],'big')==960
 p=14;tracks=[]
 while p<len(b):
  assert b[p:p+4]==b'MTrk';size=int.from_bytes(b[p+4:p+8],'big');d=b[p+8:p+8+size];p+=8+size;i=0;tick=0;notes=[];end=None;tempo=None
  def vlq():
   nonlocal i
   value=0
   while True:
    c=d[i];i+=1;value=value*128+(c&127)
    if c<128:return value
  while i<len(d):
   tick+=vlq();status=d[i];i+=1
   if status==255:
    kind=d[i];i+=1;n=vlq();payload=d[i:i+n];i+=n
    if kind==47:end=tick
    if kind==81:tempo=int.from_bytes(payload,'big')
   else:
    assert status in (128,144);note,velocity=d[i:i+2];i+=2;notes.append((tick,status,note,velocity))
  tracks.append((notes,end,tempo))
 assert len(tracks)==2
 return tracks

if __name__=='__main__':
 import os,json,gzip
 exe=Path(__file__).resolve().parents[1]/'build/project_test'
 with tempfile.TemporaryDirectory(prefix='crate-project-files-') as t:
  root=Path(t)/'fixtures';subprocess.run([str(exe)],check=True,env=dict(os.environ,CRATE_PROJECT_FIXTURE=str(root)))
  for folder,bars,bpm in [('export',3,132),('1',1,64),('2',2,64),('3',3,64),('4',4,64),('12',12,64)]:
   project=root/folder/'QA & Beat.xpj';raw=gzip.decompress(project.read_bytes());header,body=raw.split(b'Linux\n',1);assert header.startswith(b'ACVS\n');doc=json.loads(body)['data'];assert doc['masterTempo']==bpm
   assert len(doc['samples'])==2 and len(doc['sequences'])==1
   data=project.parent/'QA & Beat_[ProjectData]'
   for sample in doc['samples']:assert (data/sample['path']).is_file() and '/' not in sample['path']
   track=doc['tracks'][0];assert track['program']['type']==0 and len(track['program']['drum']['instruments'])==128
   seq=doc['sequences'][0]['value'];assert seq['lengthBars']==bars and seq['lengthPulses']==bars*3840 and seq['bpm']==bpm
   clip=seq['trackClipMaps'][0][0];assert clip['key']==track['name'];events=clip['value']['eventList']['events']
   if folder=='export':assert [(e['time'],e['note']['note'],round(e['note']['velocity']*127)) for e in events]==[(0,36,102),(1181,37,51),(11510,36,114)]
   else:assert len(events)==1 and events[0]['note']['note']==51
   assert all(0<=e['time']<bars*3840 and e['note']['length']>=1 for e in events)
   E.parse(data/'QA & Beat.xpm')
   for inst in track['program']['drum']['instruments']:
    for layer in inst['layersv']:
     if layer['active']:assert (data/layer['sampleFile']).is_file()
   def check_private(v):
    if isinstance(v,dict):
     if 'effects' in v:assert not v['effects']
     for x in v.values():check_private(x)
    if isinstance(v,list):
     for x in v:check_private(x)
    if isinstance(v,str):assert not any(x in v for x in ['/Users/','/nvme/','MPC:AIR'])
   check_private(doc)
 print('Native project gzip/JSON, complete dependencies, exact timing/velocity/pad mapping, no stock FX and all bar lengths passed')
