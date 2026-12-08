"""Runtime artwork/hit-target contract, not a mock screenshot acceptance test."""
from pathlib import Path
import json
from PIL import Image
p=Path(__file__).resolve().parents[1];s=p/'skins'
doc=json.loads((s/'TUI.json').read_text())['pageData'];defs={x['key']:x['value'] for x in doc['componentDefinitions']['localComponentDefinitions']}
for name,definition in defs.items():
 for e in definition['componentsData']:
  x,y,w,h=map(int,e['bounds']['bounds'].split());assert w>0 and h>0,(name,e['name'])
  c=e['componentData'];d=c.get('data',{});kind=c['type']
  for key in ('image','filmStrip','onImage','offImage'):
   if key not in d:continue
   f=s/d[key];assert f.is_file(),f
   with Image.open(f) as im:
    iw,ih=im.size
    frames=d.get('numFrames',1) if key in ('image','filmStrip') else 1
    assert ih%frames==0,(f,frames)
    if f.name!='hit.png':assert (iw,ih//frames)==(w,h),(name,f.name,(iw,ih//frames),(w,h))
main=defs['CDMain']['componentsData'];locks=[x for x in main if x['componentData'].get('data',{}).get('onImage')=='lock-on.png'];assert len(locks)==16
for lock in locks:assert list(map(int,lock['bounds']['bounds'].split()))[2:]==[48,48]
for name in ('CDSide3','CDSide7','CDSide8','CDList1','CDList2','CDList4','CDForm5','CDForm6'):assert defs[name]['hideQLinkBounds'] is True
q=json.loads((s/'Q-Links.json').read_text());mapping=q['Screen Mode Q-Links']['map'][0]['Q-Links'];assert [mapping[f'Q-Link {i}'] for i in (13,9,5,1)]==[477,478,479,2303]
assert [mapping[f'Q-Link {i}'] for i in (14,10,6,2)]==[504,505,506,507]
meta=json.loads((p/'build/params.json').read_text())['params'];ids={x['name']:x['index'] for x in meta}
assert [mapping[f'Q-Link {i}'] for i in (15,11,7,3,16,12)]==[ids[n] for n in ('Compress','Distortion','Dust','Room','Clipper','Output')]
assert mapping['Q-Link 8']==-1 and mapping['Q-Link 4']==-1
assert defs['CDExportMenu']['hideQLinkBounds'] is True
knobs=[value for key,value in defs.items() if key.startswith('CDKnob')]
assert len(knobs)==30
assert all(('Q-Link' in json.dumps(value)) or ('Edit Bank' not in json.dumps(value) and 'IndexedEnabling/' in json.dumps(value)) for value in knobs), 'Pattern knobs must gate their own hit widget; main knobs select their mapped Q-Link bank'
print('Skin assets, 16 independent48px locks, overlays and Q-Link routing passed')

for definition in knobs:
 for entry in definition["componentsData"]:
  assert entry["handle remapping"]["map"] == [], 'Child knobs inherit Data; a self-remap isolates the host parameter'
  assert entry["componentData"]["data"]["handleName"] == "Data"

assert [t["tabName"] for t in doc["tabs"]]==["MAIN","GROOVE"]
assert len([e for e in main if e["componentData"].get("data",{}).get("image")=="pad-hit.png"])==16
assert len(q["Screen Mode Q-Links"]["map"])==2

sequence=defs["CDPattern"]["componentsData"]
assert len([e for e in sequence if e["componentData"].get("data",{}).get("onImage")=="lock-on.png"])==16
assert not any(name.startswith(("CDStepCell","CDLaneSelect","CDBreakStep")) for name in defs)
assert "CDLengthMenu" not in defs
selectors=[e for e in sequence if e['componentData']['name']=='select groove pad']
assert len(selectors)==16
assert sorted(e['componentData']['data']['buttonId'] for e in selectors)==list(range(16))
assert all(e['handle remapping']['map']==[{"key":"Data","value":"Parameter 65"}] for e in selectors)
assert len([n for n in defs if n.startswith('CDGrooveNav')])==3
expected=['Groove Rule','Pattern Division','Density','Selected Length','Pattern Swing','Pattern Accent','Pattern Humanize','Roll Amount','Preview BPM','Selected Pad','Selected Pattern On','Pattern Mode','Break Phrase','Break Gap Steps','Break Gaps','Break Placement']
route=q['Screen Mode Q-Links']['map'][1]['Q-Links']
assert [route[f'Q-Link {n}'] for n in [13,9,5,1,14,10,6,2,15,11,7,3,16,12,8,4]]==[65 if n=="Selected Pad" else ids[n] for n in expected]
assert not any(ids[n] in route.values() for n in ['Velocity','Nudge','Chance','Ratchet'])
print('16 pad overview selectors and generator-only Q-Link map passed')

dice={name:value for name,value in defs.items() if name.startswith('CDDice')}
assert len(dice)==68
commands=[]
for name,value in dice.items():
 assert value['componentsData'][-1]['componentData']['type']=='Slider'
 if name.endswith('Locked'):
  assert not value.get('actions'), 'Disabled Dice must consume the touch without a command'
 else:
  commands.append(json.dumps(value))
for index in range(2164,2196):
 assert sum(f'"Parameter {index}"' in command for command in commands)==1
for page_name in ('CDMain','CDPattern'):
 entries=[e for e in defs[page_name]['componentsData'] if e['componentData']['type'].startswith('CDDice')]
 assert len(entries)==32
 for e in entries:
  assert list(map(int,e['bounds']['bounds'].split()))[2:]==[40,40]
  assert len(e['bounds'].get('additionalInvalidatingHandles',[]))==(3 if page_name=='CDPattern' else 1)
print('32 individual Dice commands, disabled hit surfaces and page/lock visibility passed')

assert not any(e['componentData']['type']=='CDRoot' for e in sequence), 'Never reuse the full MAIN root as a conditional PATTERN overlay'
for view in range(1,10):
 modal='CDExportMenu' if view==9 else ('CDSide'+str(view) if view in (3,7,8) else ('CDForm'+str(view) if view in (5,6) else 'CDList'+str(view)))
 entries=[e for e in sequence if e['componentData']['type']==modal]
 assert len(entries)==1 and entries[0]['bounds']['additionalInvalidatingHandles']==[f'IndexedEnabling/{view}/10/Parameter 69']
print('PATTERN overlays use nine explicit view conditions; no nested MAIN root')

# Each type group has exactly three independent 60x40 touch selectors; Q-Links stay on amounts.
for bank,handle in [(0,'Pad Dist Type'),(2,'Master Dist Type')]:
 controls=[x for x in defs['CDMainBank'+str(bank)]['componentsData'] if x['bounds']['bounds'].split()[1]=='367']
 assert len(controls)==4
 for entry in controls[1:]:
  assert entry['bounds']['bounds'].split()[2:]==['60','40']
  assert ('Parameter '+str(ids[handle])) in json.dumps(defs[entry['componentData']['type']])
print('Pad/master SOFT/HARD/FOLD touch groups bind separate type handles; amount Q-Links unchanged')

patternKnobs=[v for v in knobs if not v.get('actions')]
assert len(patternKnobs)==16
for value in patternKnobs:
 hit=value['componentsData'][0]
 assert hit['bounds']['showWhenDataModelInvalid']=='Hide'
 assert len(hit['bounds']['additionalInvalidatingHandles'])==1
print('16 pattern touch knobs gate their own hit surface and never select a hidden Q-Link bank')

assert 'CDBreak' not in defs and 'CDBreakHold' not in defs
assert defs['CDBreakLane']['hideQLinkBounds'] is True
assert not any(name.startswith('CDBreakStep') for name in defs)
assert not any(name.startswith('CDRhythmPage') for name in defs)
print('Global BREAK choice page, independent Dice/lock; no step editing')

assert defs["CDEndFill"]["hideQLinkBounds"] is True
assert not any(name.startswith("CDRhythmPage") for name in defs)
print("END FILL touch page hides drum Q-Link guides and retains two bottom tabs")
