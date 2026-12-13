import json,re
from pathlib import Path
P=Path(__file__).resolve().parents[1];t=json.loads((P/'skins/TUI.json').read_text())['pageData'];entries=t['componentDefinitions']['localComponentDefinitions'];names=[x['key']for x in entries]
assert len(names)==len(set(names)), 'Duplicate component definitions can vanish on hardware'
defs={x['key']:x['value']for x in entries};tabs=t['tabs'];q=json.loads((P/'skins/Q-Links.json').read_text())['Screen Mode Q-Links']['map']
assert [x['tabName']for x in tabs]==['MAIN','FM','ENVELOPE','MOD','FX','EXPORT'];assert len(q)==6
for tab in tabs:
 d=defs[tab['componentName']];seen=set();commands={}
 for e in d['componentsData']:
  c=e['componentData'];rect=list(map(int,e['bounds']['bounds'].split()));x,y,w,h=rect
  assert 0<=x and 0<=y and x+w<=1280 and y+h<=628,(c['name'],rect)
  if c['type']in defs:
   for a in defs[c['type']]['actions']:
    if a['handleName']in ['Parameter 60','Parameter 61','Parameter 62','Parameter 63']:commands[a['handleName']]=rect
  if c['type'].startswith('Knob'):
   assert c['type']not in seen;seen.add(c['type'])
 if tab['tabName']in ['MAIN','EXPORT']:continue
 assert commands=={'Parameter 63':[14,566,208,52],'Parameter 62':[234,566,144,52],'Parameter 60':[784,566,232,52],'Parameter 61':[1028,566,238,52]}
keys=[13,9,5,1,14,10,6,2,15,11,7,3,16,12,8,4]
assert [q[0]['Q-Links']['Q-Link '+str(k)]for k in keys]==list(range(3036,3052))
assert all('IndexedEnabling/'not in str(x) or x['bounds']['showWhenDataModelInvalid']=='Hide'for e in entries for x in e['value']['componentsData'])
print('PASS unique runtime components, six pages, control bounds, identical footer and MAIN Q-Link order')

assert 'IonSound' in defs and 'IonPattern' in defs
assert 'Parameter 3035' in str(defs['IonMain'])

import sys
sys.path.insert(0,str(P/'tools'))
from routing_diagram import routing
e,c,n=routing();graphs=json.loads((P/'build/routing-diagrams.json').read_text())
for i,d in enumerate(graphs):
 assert d['edges']==e[i] and d['carriers']==c[i]
 assert len(d['nodes'])==6
 for x,y in d['nodes'].values():assert 0<x<370 and 13<=y<=190
 assert all((mask>>6)==0 for mask in d['edges'])
assert all('RoutingGraph'+str(i)in defs for i in range(8))
print('PASS diagrams use exact DSP routing/carriers, all eight graphs, six operator nodes and bounds')

from PIL import Image
for name,definition in defs.items():
 if not name.startswith('RoutingNode'):continue
 for entry in definition['componentsData']:
  data=entry['componentData']['data'];rect=list(map(int,entry['bounds']['bounds'].split()))
  for key in ('onImage','offImage'):
   assert Image.open(P/'skins'/data[key]).size==tuple(rect[2:]),(name,data[key],rect)
print('PASS every routing node image matches native widget dimensions across all eight graphs')
