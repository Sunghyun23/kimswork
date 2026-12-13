#!/usr/bin/env python3
"""Offline layout preview from the exact runtime TUI. Not a hardware screenshot."""
import json,math
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
P=Path(__file__).resolve().parents[1];S=P/'skins';tui=json.loads((S/'TUI.json').read_text())['pageData'];defs={x['key']:x['value']for x in tui['componentDefinitions']['localComponentDefinitions']};meta=json.loads((P/'build/params.json').read_text())['params']
values={f'Parameter {m["index"]}':m['default']for m in meta};display={f'Parameter {m["index"]}':m['display']for m in meta}
def handle(h,m):return m.get(h,h)
def draw(entry,canvas,ox=0,oy=0,mapping=None):
 mapping=dict(mapping or {});d=entry['componentData'];b=entry['bounds'];x,y,w,h=map(int,b['bounds'].split());x+=ox;y+=oy
 for inv in b.get('additionalInvalidatingHandles',[]):
  if inv.startswith('IndexedEnabling/'):
   _,index,count,hh=inv.split('/',3)
   if round(values.get(handle(hh,mapping),0)*(int(count)-1))!=int(index):return
 mapping.update({a['key']:handle(a['value'],mapping)for a in entry['handle remapping']['map']});data=d['data'];typ=d['type'];target=handle(data.get('handleName','Data'),mapping);v=values.get(target,0)
 if typ in defs:
  for child in defs[typ]['componentsData']:draw(child,canvas,x,y,mapping)
 elif typ in ('Image','Button','Knob'):
  if typ=='Image':filename=data['image']
  elif typ=='Knob':filename=data['filmStrip']
  else:
   n=data['numButtonsInGroup'];on=(v>=.5)if n==1 else round(v*(n-1))==data['buttonId'];filename=data['onImage']if on else data['offImage']
  im=Image.open(S/filename).convert('RGBA')
  if typ=='Knob' or data.get('imageType')=='FilmStrip':
   n=data['numFrames'];fh=im.height//n;f=round(max(0,min(1,v))*(n-1));im=im.crop((0,f*fh,im.width,(f+1)*fh))
  canvas.alpha_composite(im,(x,y))
 elif typ=='Label':
  st=data['textStyle'];font=ImageFont.truetype(str(P/'design/typography/SpaceGrotesk.ttf'),round(st['font']['height']));s=data.get('text',display.get(target,''));ImageDraw.Draw(canvas).text((x+w/2,y+h/2),s,font=font,fill='#f3e5cf',anchor='mm')
for tab in tui['tabs']:
 image=Image.new('RGBA',(1280,800),'#101923');d=ImageDraw.Draw(image);f=ImageFont.truetype(str(P/'design/typography/SpaceGrotesk.ttf'),22)
 d.rectangle((0,0,1279,85),fill='#181818');d.text((22,20),'PLUGIN',font=f,fill='#999999');d.text((22,49),'ION DRUM',font=f,fill='white');d.text((850,20),'PRESET',font=f,fill='#999999');d.text((850,49),'Deep Metal',font=f,fill='white')
 for entry in defs[tab['componentName']]['componentsData']:draw(entry,image,0,86)
 d=ImageDraw.Draw(image);d.rectangle((0,714,1280,800),fill='#070b10')
 for n,title in enumerate(['MAIN','FM','ENVELOPE','MOD','FX','EXPORT']):
  x=106+n*213;d.text((x,756),title,font=f,fill='#edae54'if title==tab['tabName']else'#f3e5cf',anchor='mm')
  if title==tab['tabName']:d.rounded_rectangle((x-100,719,x+100,723),2,fill='#edae54')
 image.convert('RGB').save(P/'build'/('preview-'+tab['tabName'].lower()+'.png'))
print('Rendered all six TUI pages; synthetic host header, not device captures.')
