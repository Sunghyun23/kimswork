#!/usr/bin/env python3
"""Offline layout composition from generated runtime TUI/assets, not a device capture."""
from pathlib import Path
import json,re,sys
from PIL import Image,ImageDraw,ImageFont
P=Path(__file__).resolve().parents[1];S=P/'skins';doc=json.loads((S/'TUI.json').read_text())['pageData'];defs={x['key']:x['value'] for x in doc['componentDefinitions']['localComponentDefinitions']};paramFile=Path(sys.argv[sys.argv.index('--params')+1]) if '--params' in sys.argv else P/'build/params.json';meta=json.loads(paramFile.read_text())['params'];canvas=Image.new('RGBA',(1280,628),'#171411')
def value(h):
 if h.startswith('Parameter '):return meta[int(h.split()[1])]['default']
 return 0

def visible(h):
 match=re.fullmatch(r'IndexedEnabling/(\d+)/(\d+)/(.*)',h)
 if match:return round(value(match[3])*(int(match[2])-1))==int(match[1])
 if h.startswith('NonZero/'):return value(h[8:])!=0
 return True

def render(entries,ox=0,oy=0,binding='Parameter 0'):
 for entry in entries:
  bounds=entry['bounds']
  if not all(visible(h) for h in bounds.get('additionalInvalidatingHandles',[])):continue
  x,y,w,h=map(int,bounds['bounds'].split());x+=ox;y+=oy;component=entry['componentData'];kind=component['type'];data=component.get('data',{});remap={r['key']:r['value'] for r in entry.get('handle remapping',{}).get('map',[])};handle=remap.get('Data',binding);handle=binding if handle=='Data' else handle;suffix='';modifier=re.match(r'WithSuffix\[(.*?)\]/(.*)',handle)
  if modifier:suffix=modifier[1];handle=modifier[2]
  norm=value(handle)
  if kind in defs:render(defs[kind]['componentsData'],x,y,handle)
  elif kind=='Image':
   image=Image.open(S/data['image']).convert('RGBA')
   if data.get('imageType')=='FilmStrip':
    n=data['numFrames'];hh=image.height//n;frame=round(value(data['handleName'])*(n-1));image=image.crop((0,frame*hh,image.width,(frame+1)*hh))
   canvas.alpha_composite(image,(x,y))
  elif kind=='Button':
   steps=max(2,data['numButtonsInGroup']);active=round(norm*(steps-1))==data['buttonId'];canvas.alpha_composite(Image.open(S/data['onImage' if active else 'offImage']).convert('RGBA'),(x,y))
  elif kind=='Knob':
   image=Image.open(S/data['filmStrip']).convert('RGBA');hh=image.height//data['numFrames'];frame=round(norm*(data['numFrames']-1));canvas.alpha_composite(image.crop((0,frame*hh,image.width,(frame+1)*hh)),(x,y))
  elif kind=='Label':
   style=data['textStyle'];text=data.get('text','')
   if data['type']=='Value' and handle.startswith('Parameter '):text=meta[int(handle.split()[1])]['display']+suffix
   font=ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf',max(10,int(style['font']['height']*.85)));d=ImageDraw.Draw(canvas);left='left' in style['justification'];d.text((x if left else x+w/2,y+h/2),text,font=font,fill='#'+style['colour'][-6:],anchor='lm' if left else 'mm')
pattern='--pattern' in sys.argv;render(defs['CDPattern' if pattern else 'CDRoot']['componentsData']);target=P/'build/qa';target.mkdir(exist_ok=True);canvas.convert('RGB').save(target/('pattern-runtime-composition.png' if pattern else 'main-runtime-composition.png'));print(target/('pattern-runtime-composition.png' if pattern else 'main-runtime-composition.png'))
