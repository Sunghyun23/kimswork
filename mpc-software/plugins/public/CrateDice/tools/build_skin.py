#!/usr/bin/env python3
"""Compile native-size original Crate Dice artwork and documented MPC TUI widgets."""
import sys,json,math,random,copy
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
P=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else Path(__file__).resolve().parents[1]
SDK=Path(sys.argv[2]).resolve() if len(sys.argv)>2 else P.parents[2]/'third_party/mpc-plugin-builder-sdk'
sys.path.insert(0,str(SDK/'tools'));import gen_ui as g
O=g.obj
out=P/'skins';out.mkdir(exist_ok=True)
for generated in out.glob('*.png'):
 if not generated.name.startswith('._'):generated.unlink(missing_ok=True)
meta=json.loads((P/'build/params.json').read_text())['params'];names={x['name']:x['index'] for x in meta}
# SDK getParamName is presentation text; permanent index65 remains pad selection.
H=lambda n:'Parameter '+str(names[n] if isinstance(n,str) else n)
fontFile=P/'design/typography/SpaceGrotesk.ttf'
if not fontFile.is_file():raise SystemExit('Missing pinned Space Grotesk build font')
def typeface(size,weight=500):
 font=ImageFont.truetype(str(fontFile),size);font.set_variation_by_axes([weight]);return font
rng=random.Random(19)
def save(im,name):im.save(out/name);return name
def plate(w,h,kind='dark'):
 name=f'{kind}-{w}-{h}.png';target=out/name
 if target.exists():return name
 palettes={'dark':((27,39,54),(13,22,33)),'amber':((94,238,242),(45,194,212)),'selected':((28,49,64),(13,29,42)),'plain':((12,21,33),(6,13,22))}
 top,bottom=palettes[kind];im=Image.new('RGBA',(w,h));px=im.load();grain=random.Random(w*7919+h*101+len(kind))
 for y in range(h):
  t=y/max(1,h-1)
  for x in range(w):
   # Quiet blue-black industrial surfaces; no vintage material noise.
   noise=grain.gauss(0,.32);light=.8*math.sin(x*.008+y*.004)
   vignette=-4*((x-w*.4)/max(w,1))**2
   px[x,y]=tuple(max(0,min(255,round(top[c]*(1-t)+bottom[c]*t+noise+light+vignette))) for c in range(3))+(255,)
 d=ImageDraw.Draw(im)
 if kind!='plain':
  d.rounded_rectangle((0,1,w-1,h-1),7,outline='#050b13',width=2)
  d.rounded_rectangle((1,1,w-2,h-3),6,outline='#74f0f5' if kind=='selected' else ('#a2ffff' if kind=='amber' else '#566b80'),width=2 if kind=='selected' else 1)
  d.line((8,3,w-9,3),fill='#adffff' if kind=='amber' else '#33485c')
 return save(im,name)
def textImage(text,w,h,size=23,color='#edf5ff'):
 name='text-'+str(len(list(out.glob('text-*.png'))))+'.png';scale=3
 weight=600 if size>=28 else 500;tracking=1.1 if text=='CRATE DICE' else .35
 def measured(font):return sum(font.getlength(c) for c in text)+max(0,len(text)-1)*tracking*scale
 font=typeface(size*scale,weight)
 while size>10 and measured(font)>(w-12)*scale:size-=1;font=typeface(size*scale,weight)
 im=Image.new('RGBA',(w*scale,h*scale));d=ImageDraw.Draw(im);x=(w*scale-measured(font))/2
 for char in text:d.text((x,h*scale/2),char,font=font,fill=color,anchor='lm');x+=font.getlength(char)+tracking*scale
 return save(im.resize((w,h),Image.Resampling.LANCZOS),name)
# Assets are sized at runtime resolution. No concept-image crops or fake waveforms.
save(Image.new('RGBA',(2,2),(0,0,0,0)),'hit.png')
for locked in (False,True):
 im=Image.open(out/plate(48,48,'amber' if locked else 'dark')).convert('RGBA');d=ImageDraw.Draw(im);ink='#082633' if locked else '#d7e4ef'
 if locked:d.arc((15,7,34,29),180,360,fill=ink,width=4);d.line((15,17,15,26),fill=ink,width=4);d.line((34,17,34,26),fill=ink,width=4)
 else:d.arc((21,5,40,26),180,355,fill=ink,width=4);d.line((21,15,21,26),fill=ink,width=4)
 d.rounded_rectangle((12,23,37,42),3,fill=ink);save(im,'lock-on.png' if locked else 'lock-off.png')
# Role tint and peak magnitude share the existing read-only waveform value.
roleColors=['#a9bfcc','#ff807e','#ffc46b','#ffd279','#ffd279','#8ee6ed','#8ee6ed','#8ee6ed','#c7a6ef','#c7a6ef','#a9d9fc','#a9d9fc','#80c5ff','#80c5ff','#ff807e','#a9bfcc']
wave=Image.new('RGBA',(6,16*512))
for role,ink in enumerate(roleColors):
 for i in range(1,32):
  d=ImageDraw.Draw(wave);half=i*7/31;frame=role*32+i;d.line((3,frame*16+8-half,3,frame*16+8+half),fill=ink,width=3)
save(wave,'wave-bars.png')
orbit=Image.new('RGBA',(400,54));od=ImageDraw.Draw(orbit)
od.arc((303,8,397,49),185,355,fill='#315a72',width=1);od.arc((320,2,397,43),0,185,fill='#6cdce4',width=1);od.line((306,47,383,7),fill='#3e7a91',width=1);od.ellipse((379,3,386,10),fill='#8ef3f5');save(orbit,'orbit.png')
caret=Image.new('RGBA',(20,40));ImageDraw.Draw(caret).line([(4,17),(10,23),(16,17)],fill='#d7e9f5',width=2);save(caret,'caret.png')
# Separate original charcoal control with an icy-cyan pointer, native resolution.
base=Image.new('RGBA',(72,72));pixels=base.load();materialRng=random.Random(41)
for yy in range(72):
 for xx in range(72):
  dx=xx-35.5;dy=yy-34.5;r=math.hypot(dx,dy)
  if r>33:continue
  if r>31.5:color=(6,12,20)
  elif r>28:
   light=.6+.27*(-dx-dy)/max(1,r)+.12*math.cos((r-28)*math.pi/3.5);color=tuple(round(c*light) for c in (88,110,131))
  else:
   angle=math.atan2(dy,dx);shine=.86+.20*math.cos(angle+2.1)+.13*math.cos(angle*2-.5);grain=materialRng.uniform(-2,2)+math.sin(r*4.4)*1.4;color=tuple(max(0,min(255,round(c*shine+grain))) for c in (35,48,62))
  pixels[xx,yy]=(*color,255)
knob=Image.new('RGBA',(88,88*127))
for frame in range(127):
 im=base.copy();d=ImageDraw.Draw(im);a=math.radians(135+270*frame/126);d.line((35.5+math.cos(a)*9,34.5+math.sin(a)*9,35.5+math.cos(a)*24,34.5+math.sin(a)*24),fill='#15333e',width=5);d.line((35.5+math.cos(a)*10,34.5+math.sin(a)*10,35.5+math.cos(a)*23,34.5+math.sin(a)*23),fill='#76edf1',width=3);
 bezel=Image.new('RGBA',(88,88));bd=ImageDraw.Draw(bezel)
 bd.ellipse((8,9,80,81),fill='#050b13',outline='#52687c',width=1)
 for tick in range(11):
  angle=math.radians(135+270*tick/10);bd.line((44+math.cos(angle)*39,44+math.sin(angle)*39,44+math.cos(angle)*42,44+math.sin(angle)*42),fill='#7692a6',width=1)
 bezel.alpha_composite(im,(8,8));ImageDraw.Draw(bezel).arc((7,8,81,82),135,135+270*frame/126,fill='#72cbdc',width=2);knob.alpha_composite(bezel,(0,frame*88))
save(knob,'knob.png')
small=Image.new('RGBA',(48,48*127))
for frame in range(127):small.alpha_composite(knob.crop((0,frame*88,88,(frame+1)*88)).resize((48,48),Image.Resampling.LANCZOS),(0,frame*48))
save(small,'knob-small.png')
for state,ink in [('on','#08232e'),('off','#d5e5f1'),('muted','#526273')]:
 im=Image.new('RGBA',(32,32));d=ImageDraw.Draw(im);d.line([(16,1),(30,8),(30,24),(16,31),(2,24),(2,8),(16,1)],fill=ink,width=2);d.line([(2,8),(16,15),(30,8)],fill=ink,width=2);d.line([(16,15),(16,31)],fill=ink,width=2)
 for xx,yy in [(16,7),(7,16),(10,24),(23,15),(23,23)]:d.ellipse((xx-1,yy-1,xx+1,yy+1),fill=ink)
 save(im,'dice-'+state+'.png')
# Matching lightweight cool-white utility icons; never baked text into hit targets.
for symbol in ('library','load','save','export'):
 im=Image.new('RGBA',(32,32));d=ImageDraw.Draw(im);ink='#d5e5f1'
 if symbol in ('library','load'):
  d.line([(2,27),(2,8),(11,8),(15,12),(30,12),(30,27),(2,27)],fill=ink,width=2)
 elif symbol=='save':
  d.rectangle((3,3,29,29),outline=ink,width=2);d.rectangle((8,3,23,13),outline=ink,width=2);d.rectangle((8,20,24,29),outline=ink,width=2)
 else:
  d.line([(3,20),(3,29),(29,29),(29,20)],fill=ink,width=2);d.line([(16,23),(16,2),(9,10),(16,2),(23,10)],fill=ink,width=2)
 save(im,'footer-'+symbol+'.png')
# Role typography uses runtime film strips, preserving dynamic role selection.
roleNames=['UNASSIGNED','KICK','SNARE','CLAP','SNAP','CLOSED HAT','OPEN HAT','HAT','PERC','TOM','CRASH','RIDE','FX','TEXTURE','SUB','LOOP'][:16]
for pad in range(16):
 strip=Image.new('RGBA',(219,36*16))
 for role,name in enumerate(roleNames):
  if role==8 and pad in range(8,12):name+=' '+str(pad-7)
  if role==2 and pad==7:name+=' 2'
  if role==7 and pad==6:name+=' 2'
  text=str(pad+1)+' '+name;font=typeface(21,600);d=ImageDraw.Draw(strip)
  size=21
  while d.textbbox((0,0),text,font=font)[2]>105:size-=1;font=typeface(size,600)
  d.line((5,role*36+2,213,role*36+2),fill=roleColors[role],width=3);d.text((108,role*36+22),text,font=font,fill='#edf5ff',anchor='lm')
 save(strip,'role-'+str(pad)+'.png')

def img(file,b,handle=None,frames=None):
 data=O(('version',2),('imageType','FilmStrip' if frames else 'Regular'),('colour','0'),('image',file))
 if frames:data.extend([('numFrames',frames),('handleName',handle),('animated',False)])
 return g.entry(file,'Image',data,b,'No','Show','Always')
def label(text,b,size=21,handle=None,color='ffedf5ff',left=False):
 data=g.label_data('Value' if handle else 'Text',color,size,'left verticallyCentred' if left else 'horizontallyCentred verticallyCentred',None if handle else text)
 style=next(v for k,v in data if k=='textStyle');font=next(v for k,v in style if k=='font')
 for i,(key,value) in enumerate(font):
  if key=='name':font[i]=(key,'Nexa' if size>=24 else 'Roboto')
  elif key=='style':font[i]=(key,'SemiBold' if size>=24 else 'Regular')
 return g.entry(text or 'value','Label',data,b,'No','Show','Always',remap=[('Data',handle or 'Parameter 0')])
def heading(text,b,size=25):
 x,y,w,h=map(int,b.split());return img(textImage(text,w,h,size),b)
def panel(b,kind='dark'):
 x,y,w,h=map(int,b.split());return img(plate(w,h,kind),b)
def inst(name,b,handle='Parameter 0'):
 return g.entry(name,name,O(('version',1),('handleName','Data')),b,'Children','Show','Always',remap=[('Data',handle)])
def define(name,children,actions=None,bg='00000000',hide=False):
 definition=g.component_definition(actions or [],children,bg,ignore_mouse=not bool(actions))
 if hide:definition[0]=('version',4);definition.insert(-1,('hideQLinkBounds',True))
 defs.append(O(('key',name),('value',definition)))
def conditional(entry,handle):
 bounds=next(v for k,v in entry if k=='bounds');bounds[0]=('version',2)
 for i,(key,value) in enumerate(bounds):
  if key=='showWhenDataModelInvalid':bounds[i]=(key,'Hide')

 for index,(key,value) in enumerate(bounds):
  if key=='additionalInvalidatingHandles':bounds[index]=(key,value+[handle]);break
 else:bounds.append(('additionalInvalidatingHandles',[handle]))
 return entry
counter=0
# Known-working continuous reset surface: visual press ends when the finger lifts;
# command itself toggles on Mouse Down and the engine accepts both edges.
def button(text,key,b,kind='dark',enabled=None):
 global counter
 counter+=1;name='CDButton'+str(counter);local='Local/2/cdPress'+str(counter);x,y,w,h=map(int,b.split())
 children=[g.entry('press artwork','Button',g.button_data(plate(w,h,'amber'),plate(w,h,kind),1,1),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',local)]),img(textImage(text,w,h,22,'#08232e' if kind=='amber' else '#edf5ff'),f'0 0 {w} {h}')]
 surface=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/'+local))
 if text in ('LIBRARY','LOAD KIT','SAVE KIT','ROLL KIT','EXPORT XPM','EXPORT'):
  children[1]=img(textImage(text,w-56,h,23,'#08232e' if kind=='amber' else '#edf5ff'),f'48 0 {w-56} {h}');children.append(img(('dice-on.png' if kind=='amber' else 'dice-off.png') if text=='ROLL KIT' else 'footer-'+text.split()[0].lower()+'.png',f'14 {(h-32)//2} 32 32'))
 children.append(g.entry('press hit','Slider',surface,f'0 0 {w} {h}','No','Show','Always'))
 define(name,children,[g.action('Mouse Down','Toggle Switch',H(key),''),g.action('Mouse Down','Toggle Switch',local,'')])
 entry=inst(name,b)
 return conditional(entry,'NonZero/'+H(enabled)) if enabled else entry
def diceButton(key,lock,b):
 global counter
 counter+=1;name='CDDice'+str(counter);local='Local/2/dicePress'+str(counter);x,y,w,h=map(int,b.split())
 surface=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/'+local))
 active=[g.entry('dice press','Button',g.button_data(plate(w,h,'amber'),plate(w,h),1,1),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',local)]),img('dice-off.png',f'{(w-32)//2} {(h-32)//2} 32 32'),g.entry('dice hit','Slider',surface,f'0 0 {w} {h}','No','Show','Always')]
 define(name,active,[g.action('Mouse Down','Toggle Switch',H(key),''),g.action('Mouse Down','Toggle Switch',local,'')])
 disabled=name+'Locked';define(disabled,[panel(f'0 0 {w} {h}'),img('dice-muted.png',f'{(w-32)//2} {(h-32)//2} 32 32'),g.entry('disabled dice hit','Slider',surface,f'0 0 {w} {h}','No','Show','Always')])
 return [conditional(inst(name,b),'IndexedEnabling/0/2/'+H(lock)),conditional(inst(disabled,b),'IndexedEnabling/1/2/'+H(lock))]
def radio(text,index,count,key,b):
 x,y,w,h=map(int,b.split());name='Radio'+str(len(defs));define(name,[g.entry('radio','Button',g.button_data(plate(w,h,'selected'),plate(w,h),index,count),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',H(key))]),heading(text,f'0 0 {w} {h}',20),g.entry('radio hit','Button',g.button_data('hit.png','hit.png',index,count),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',H(key))])]);return inst(name,b)
def boundKnob(title,key,b,small=False,gate=None):
 global counter
 counter+=1;name='CDKnob'+str(counter);x,y,w,h=map(int,b.split())
 define(name,[g.entry(title,'Knob',g.knob_filmstrip_data('knob-small.png' if small else 'knob.png',127,'Vertical'),f'0 0 {w} {h}','Yes','Hide' if gate else 'Show','Always',invalidating=[gate] if gate else None)],[] if gate else [g.action('Mouse Down','Q-Link','Data','')])
 return inst(name,b,H(key))
def dynamicButton(prefix,key,handle,b):
 entry=button('',key,b);typ=next(v for k,v in next(v for k,v in entry if k=='componentData') if k=='type');definition=next(v for k,v in next(d for d in defs if next(v for k,v in d if k=='key')==typ) if k=='value');parts=next(v for k,v in definition if k=='componentsData');parts.insert(-1,heading(prefix,'8 0 82 40',17));parts.insert(-1,label('','94 0 194 40',17,handle,left=True));parts.insert(-1,img('caret.png','288 0 20 40'));return entry
def roleButton(b):
 entry=radio('',7,9,'View',b);typ=next(v for k,v in next(v for k,v in entry if k=='componentData') if k=='type');definition=next(v for k,v in next(d for d in defs if next(v for k,v in d if k=='key')==typ) if k=='value');parts=next(v for k,v in definition if k=='componentsData');parts.insert(-1,heading('ROLE:','8 0 82 40',17));parts.insert(-1,label('','94 0 194 40',20,H('Pad Role'),left=True));parts.insert(-1,img('caret.png','288 0 20 40'));return entry
defs=[]
main=[panel('0 0 1280 628','plain'),img('orbit.png','8 0 400 54'),heading('CRATE DICE','18 8 330 44',34),panel('420 8 440 44'),label('', '432 10 416 40',28,H('Kit Name')),panel('14 61 1252 43'),label('', '30 64 710 38',22,H('Sources'),left=True),button('+ FOLDER','Drives','1010 62 254 42'),panel('14 105 894 27'),heading('16 PADS','24 104 130 29',20),button('UNLOCK ALL','Unlock All','726 101 182 34')]
# +FOLDER from MAIN needs add-folder purpose, handled explicitly in the controller.
main.append(button('SOURCE FOLDERS','Library','758 62 240 42'))
for row in range(4):
 for col in range(4):
  pad=(3-row)*4+col; x=14+col*225;y=137+row*86;w=219;h=80
  main.append(g.entry('pad artwork','Button',g.button_data(plate(w,h,'selected'),plate(w,h),pad,16),f'{x} {y} {w} {h}','No','Show','Always',remap=[('Data','Parameter 65')]))
  main.append(img('role-'+str(pad)+'.png',f'{x} {y} 219 36',H('Role Frame '+str(pad+1)),16))
  for bin in range(16):main.append(img('wave-bars.png',f'{x+13+bin*12} {y+61} 6 16',H('Wave '+str(pad*16+bin)),512))
  main.append(label('',f'{x+108} {y+35} 105 23',17,H('Sample '+str(pad+1)),left=True))
  glow=Image.new('RGBA',(w,h));gd=ImageDraw.Draw(glow);gd.rounded_rectangle((2,2,w-3,h-3),6,outline='#9cffff',width=3);gd.rectangle((62,3,w-10,7),fill='#9cffff');save(glow,'pad-hit.png')
  main.append(conditional(img('pad-hit.png',f'{x} {y} {w} {h}'),'IndexedEnabling/1/2/'+H('Pad Activity '+str(pad+1))))
  main.append(conditional(heading('R',f'{x+69} {y+45} 20 16',14),'IndexedEnabling/1/2/'+H('Pad Repeat '+str(pad+1))))
  main.append(g.entry('select pad','Button',g.button_data('hit.png','hit.png',pad,16),f'{x} {y} {w} {h}','Yes','Show','Always',remap=[('Data','Parameter 65')]))
  main.append(g.entry('pad lock','Button',g.button_data('lock-on.png','lock-off.png',1,1),f'{x+8} {y+8} 48 48','No','Show','Always',remap=[('Data',H('Lock '+str(pad+1)))]))
  main.extend(diceButton('Roll Sample '+str(pad+1),'Lock '+str(pad+1),f'{x+62} {y+12} 40 40'))
main.extend([panel('928 110 338 425'),label('','940 119 314 35',24,'Parameter 376'),panel('941 163 314 42'),button('<','Sample Prev','941 163 46 42'),label('','991 163 213 42',18,H('Sample Name')),button('>','Sample Next','1209 163 46 42'),button('CHOOSE','Choose Sample','941 216 149 42'),button('PLAY','Audition','1098 216 68 42','amber'),radio('REPEAT',1,1,'Repeat','1174 216 81 42'),dynamicButton('SOURCE:', 'Pad Sources',H('Pad Source'),'941 272 314 40'),roleButton('941 323 314 40')])

for bank,items in enumerate([
 [('LEVEL','Level'),('TUNE','Tune'),('DECAY','Decay'),('PAD DIST','Pad Dist')],
 [('RATE','Rate'),('PAN','Pan'),('FILTER','Filter'),('ROOM SEND','Room Send')],
 [('COMPRESS','Compress'),('DISTORT','Distortion'),('DUST','Dust'),('ROOM','Room')],
 [('CLIPPER','Clipper'),('OUTPUT','Output')]]):
 children=[radio('NORMALIZE',1,1,'Normalized','941 367 '+('116' if bank in (0,2) else '314')+' 40')]
 if bank in (0,2):
  for mode,title in enumerate(['SOFT','HARD','FOLD']):children.append(radio(title,mode,3,'Pad Dist Type' if bank==0 else 'Master Dist Type',f'{1065+mode*64} 367 60 40'))
 for i,(title,key) in enumerate(items):
  x=941+i*79;children.extend([heading(title,f'{x} 409 77 24',14),boundKnob(title,key,f'{x+14} 436 48 48',True),panel(f'{x} 491 77 30'),heading('BROWSE',f'{x} 491 77 30',14) if key=='Sample / Item' else label('',f'{x} 491 77 30',16,H(key))])
 define('CDMainBank'+str(bank),children)
 main.append(conditional(inst('CDMainBank'+str(bank),'0 0 1280 628'),'IndexedEnabling/'+str(bank)+'/4/'+H('Main Bank')))
for bank,title in enumerate(['A SOUND','B PLAY / FX','C MASTER FX','D OUTPUT']):main.append(radio(title,bank,4,'Main Bank',f'{14+bank*225} 480 219 55'))
main.append(label('','18 539 1246 25',20,H('Status'),left=True))
for i,(title,key) in enumerate([('LIBRARY','Library'),('LOAD KIT','Load Kit'),('SAVE KIT','Save Kit'),('ROLL KIT','Roll Kit'),('EXPORT','Export Menu')]):
 b=f'{14+i*252} 566 242 55'
 if key=='Roll Kit':main.append(panel(b));main.append(img('dice-off.png','784 577 32 32'));main.append(heading('ROLL KIT','818 566 178 55',23));main.append(button(title,key,b,'amber','Can Roll'))
 else:main.append(button(title,key,b))
define('CDMain',main)
# Generic paged lists: folders, sources, samples, saved kits, pad role/source.
for view,title in [(1,'CHOOSE FOLDER'),(2,'SOURCE FOLDERS'),(4,'LOAD KIT')]:
 children=[panel('0 0 1280 628','plain'),heading(title,'246 12 868 45' if view==1 else '22 12 920 45',30),button('BACK','Back','1136 15 128 44')]
 if view==1:children.append(button('UP FOLDER','Up','26 15 200 44'))
 if view==2:children.extend([radio('C MAJOR',0,2,'Pad Notes','790 68 200 40'),radio('CHROMATIC',1,2,'Pad Notes','1000 68 194 40')])
 if view==3:children.extend([radio('MATCH ROLE',0,2,'Show All Samples','790 68 200 40'),radio('ALL WAVS',1,2,'Show All Samples','1000 68 194 40')])
 if view in (1,4):
  for n in range(3):children.append(label('',f'{26+n*402} 70 398 34',18,'Parameter '+str(378+n),left=True))
 else:children.append(label('',f'26 72 {740 if view in (2,3) else 1180} 34',21,H('Sources') if view==2 else H('Status'),left=True))
 for n in range(8):
  y=120+n*49;children.append(button('', 'Open Row '+str(n+1),f'26 {y} {952 if view==2 else 1168} 44'))
  children.append(label('',f'45 {y} {914 if view==2 else 1130} 44',22,H('Row '+str(n+1)),left=True))
  # Ensure caption-center touches reach the same command surface.
  children[-2:]=[children[-1],children[-2]]
  # Dynamic captions are placed inside the command's own definition, below its final hit.
  entry=children.pop();component=next(v for k,v in entry if k=='componentData');typ=next(v for k,v in component if k=='type');definition=next(v for k,v in next(d for d in defs if next(v for k,v in d if k=='key')==typ) if k=='value');parts=next(v for k,v in definition if k=='componentsData');parts.insert(-1,label('',f'18 0 {914 if view==2 else 1130} 44',22,H('Row '+str(n+1)),left=True));children.pop();children.append(conditional(entry,'RangedEnabling/'+str(n+1)+'/8/9/'+H('Row Count')))
  if view==2:children.append(conditional(button('REMOVE','Remove Row '+str(n+1),f'994 {y} 200 44'),'RangedEnabling/'+str(n+1)+'/8/9/'+H('Row Count')))
 children.extend([label('', '26 520 510 34',21,H('Position'),left=True),button('< PREV','Previous','720 518 220 42'),button('NEXT >','Next','950 518 244 42'),label('', '26 560 1168 25',20,H('Status'),left=True)])
 if view==1:children.extend([button('DRIVES','Drives','26 586 200 36'),button('USE THIS FOLDER','Use Folder','720 576 474 46','amber')])
 elif view==2:children.extend([button('+ ADD FOLDER','Drives','26 583 250 40'),button('RESCAN','Rescan','290 583 240 40'),heading('Tap a source to turn it ON / OFF','560 583 634 40',19)])
 else:children.append(button('OPEN SELECTED','Open Item','720 576 474 46','amber'))
 # Data-wheel focus and Enter both operate a real cursor parameter.
 focus=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','ff122334'),('outlineColour','ff7198b2'),('valueColour','ff7198b2'),('isBipolar',False),('handleName',H('Browser Item')))
 children.append(g.entry('cursor focus','Slider',focus,'550 520 152 34','Yes','Show','Always'))
 define('CDList'+str(view),children,hide=True)
# Save/export form: 39 independent command keys, allowing repeated letters.
keys='ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -_'
for view,title in [(5,'SAVE KIT'),(6,'EXPORT XPM')]:
 children=[panel('0 0 1280 628','plain'),heading(title,'24 10 760 48',32),button('BACK','Back','1136 15 128 44'),panel('28 78 1224 59'),label('', '42 80 1196 55',29,H('Kit Name'),left=True),heading('KIT NAME','28 143 200 30',20)]
 for i,char in enumerate(keys):
  x=28+(i%10)*122;y=181+(i//10)*63;children.append(button('SPACE' if char==' ' else char,'Key '+str(i),f'{x} {y} 112 54'))
 children.extend([button('BACKSPACE','Backspace','28 440 280 43'),button('CLEAR','Clear Name','320 440 220 43'),label('', '28 494 1220 30',20,H('Status'),left=True)])
 if view==5:
  children.extend([radio('REFERENCE WAVS',0,2,'With Samples','28 535 270 43'),radio('INCLUDE WAVS',1,2,'With Samples','310 535 270 43'),button('SAVE AS NEW','Save As','670 565 272 51'),button('SAVE KIT','Save','956 565 296 51','amber')])
 else:
  children.extend([button('OUTPUT FOLDER','Output Folder','28 535 300 43'),heading('WAVs: Decay / Normalize / Filter / Dist','340 535 880 38',21),button('EXPORT XPM + WAV','Export','720 571 532 45','amber')])
 define('CDForm'+str(view),children,hide=True)
# Native dropdown lists retain MAIN underneath a426px left sidebar.
for view,title in [(3,'CHOOSE SAMPLE'),(7,'PAD ROLE'),(8,'PAD SOURCE')]:
 children=[img(save(Image.new('RGBA',(854,628),(0,0,0,145)),'dim.png'),'426 0 854 628'),g.entry('outside dismiss','Button',g.button_data('hit.png','hit.png',1,1),'426 0 854 628','No','Show','Always',remap=[('Data',H('Back'))]),panel('0 0 426 628','plain'),heading(title,'12 12 344 43',27),button('X','Back','368 16 44 40')]
 if view==2:children.extend([radio('C MAJOR',0,2,'Pad Notes','790 68 200 40'),radio('CHROMATIC',1,2,'Pad Notes','1000 68 194 40')])
 if view==3:children.extend([radio('MATCH ROLE',0,2,'Show All Samples','14 70 193 40'),radio('ALL WAVS',1,2,'Show All Samples','219 70 193 40')])
 for n in range(8):
  entry=button('', 'Open Row '+str(n+1),f'14 {124+n*49} 398 44')
  component=next(v for k,v in entry if k=='componentData');typ=next(v for k,v in component if k=='type');definition=next(v for k,v in next(d for d in defs if next(v for k,v in d if k=='key')==typ) if k=='value');parts=next(v for k,v in definition if k=='componentsData')
  border=Image.new('RGBA',(398,44));ImageDraw.Draw(border).rounded_rectangle((1,1,396,42),5,outline='#74f0f5',width=2);file=save(border,'row-focus.png')
  parts.insert(-1,conditional(img(file,'0 0 398 44'),'IndexedEnabling/'+str(n)+'/8/'+H('Cursor Row')))
  parts.insert(-1,label('', '14 0 372 44',20,H('Row '+str(n+1)),left=True))
  children.append(conditional(entry,'RangedEnabling/'+str(n+1)+'/8/9/'+H('Row Count')))
 children.extend([label('', '14 519 398 30',20,H('Position')),button('< PREV','Previous','14 554 193 42'),button('NEXT >','Next','219 554 193 42'),label('', '14 600 398 24',17,H('Status'),left=True)])
 define('CDSide'+str(view),children,[g.action('Enter Pressed','Toggle Switch',H('Open Item'),'')],hide=True)
define('CDExportMenu',[panel('0 0 1280 628','plain'),heading('EXPORT','30 24 1220 50',32),button('BACK','Back','1100 24 150 48'),heading('Choose what to save','220 140 840 45',28),button('XPM SOUND KIT','Export XPM','250 220 780 64'),button('MIDI PATTERN','Export MIDI','250 308 780 64'),button('WAV PATTERN + FX','Export WAV','250 396 780 64','amber'),heading('WAV includes one full cycle and its tail','180 485 920 44',23),label('','30 555 1220 45',22,H('Status'))],hide=True)
root=[]
for view in (0,3,7,8):root.append(conditional(inst('CDMain','0 0 1280 628'),'IndexedEnabling/'+str(view)+'/10/'+H('View')))
for view in range(1,9):
 name='CDSide'+str(view) if view in (3,7,8) else ('CDForm'+str(view) if view in (5,6) else 'CDList'+str(view))
 root.append(conditional(inst(name,'0 0 1280 628'),'IndexedEnabling/'+str(view)+'/10/'+H('View')))
root.append(conditional(inst('CDExportMenu','0 0 1280 628'),'IndexedEnabling/9/10/'+H('View')))
define('CDRoot',root)
replacements=[O(('key','Parameter 65'),('value',[str(i) for i in range(1,17)])),O(('key',H('View')),('value',['Main','Folders','Sources','Samples','Load Kit','Save Kit','Export','Roles','Pad Source','Export Type'])),O(('key',H('Pad Role')),('value',['Unknown','Kick','Snare','Clap','Snap','Closed Hat','Open Hat','Hat','Perc','Tom','Crash','Ride','FX','Texture','Sub','Loop'][:16]))]
for n in range(1,17):replacements.append(O(('key',H('Lock '+str(n))),('value',['Off','On'])))
replacements.append(O(('key',H('With Samples')),('value',['Off','On'])))
replacements.append(O(('key',H('Show All Samples')),('value',['Off','On'])))
replacements.append(O(('key',H('Pad Notes')),('value',['C Major','Chromatic'])))
for key in ['Repeat Rate','Rate']:
 replacements.append(O(('key',H(key)),('value',['1/4','1/4T','1/4 DOT','1/8','1/8T','1/8 DOT','1/16','1/16T','1/16 DOT','1/32','1/32T','1/32 DOT','1/64','1/64T','1/64 DOT'])))
replacements.append(O(('key',H('Repeat')),('value',['Off','On'])))
tab=O(('version',3),('tabName','MAIN'),('fnKeyIndex',0),('fnKeySubIndex',0),('qlinkBoundsData',['941 409 314 113']*4),('componentName','CDRoot'),('initialSize','0 0 1280 628'),('scale',1.0))
# Soulfi-inspired step editor: four lanes, 16 native-size touch cells, independent phrase lengths.
logo=Image.new('RGBA',(56,44));d=ImageDraw.Draw(logo);d.ellipse((13,5,43,35),outline='#c5eaf3',width=2);d.ellipse((2,16,54,29),outline='#82d7e8',width=2);d.ellipse((44,6,50,12),fill='#74f0f5');save(logo,'seq-orbit.png')
patternUI=[panel('0 0 1280 628','plain'),img('seq-orbit.png','20 5 56 44'),heading('CRATE DICE / PATTERN','88 5 470 45',28),heading('VIEW BAR','618 8 120 36',18),label('','1120 8 142 36',16,H('Cycle Length'))]
# Show four cycle bars at a time, with local page arrows for 3/4-bar polymeters.
for group in range(3):
 gate='RangedEnabling/'+str(group*4)+'/'+str(group*4+3)+'/12/'+H('View Bar')
 for offset in range(4):
  i=group*4+offset;b=f'{748+offset*75} 6 66 40'
  entry=radio(str(i+1),i,12,'View Bar',b)
  entry=conditional(entry,'RangedEnabling/'+str(i+1)+'/1023/1024/'+H('Cycle Length'))
  patternUI.append(conditional(entry,gate))
 if group:patternUI.append(conditional(radio('<',group*4-1,12,'View Bar','676 6 56 40'),gate))
 if group<2:
  entry=conditional(radio('>',group*4+4,12,'View Bar','1060 6 56 40'),'RangedEnabling/'+str(group*4+5)+'/1023/1024/'+H('Cycle Length'))
  patternUI.append(conditional(entry,gate))
for i in range(6):
 name='CDRhythmPage'+str(i);key='Open End Fill' if i==5 else 'Rhythm Page '+str(i);local='Local/2/rhythmPage'+str(i);text='END FILL' if i==5 else 'BREAK' if i==4 else 'PADS '+str(i*4+1)+' - '+str(i*4+4);lit='Fill Editor' if i==5 else 'Rhythm Page Lit '+str(i)
 surface=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/'+local))
 define(name,[g.entry('selected page','Button',g.button_data(plate(198,44,'selected'),plate(198,44),1,1),'0 0 198 44','No','Show','Always',remap=[('Data',H(lit))]),heading(text,'0 0 198 44',20),g.entry('page touch','Slider',surface,'0 0 198 44','No','Show','Always')],[g.action('Mouse Down','Toggle Switch',H(key),'')]);patternUI.append(inst(name,f'{20+i*208} 57 198 44'))
regularStart=len(patternUI)

for i in range(16):patternUI.append(heading(str(i+1),f'{324+i*58} 105 54 25',17))
# Velocity height is data-driven, not a decorative equalizer glyph.
strip=Image.new('RGBA',(54,54*128))
for frame in range(128):
 cell=Image.open(out/plate(54,54)).convert('RGBA');d=ImageDraw.Draw(cell)
 if frame:
  height=max(3,round(40*frame/127));d.rounded_rectangle((10,47-height,44,47),3,fill='#51dbe8');d.rounded_rectangle((1,1,53,52),5,outline='#3c9eae',width=1)
 strip.alpha_composite(cell,(0,frame*54))
save(strip,'seq-velocity.png')
sel=Image.new('RGBA',(54,54));ImageDraw.Draw(sel).rounded_rectangle((1,1,53,52),5,outline='#f1bd67',width=3);save(sel,'seq-selection.png')
def dynamicCommand(key,handle,b,size=20):
 entry=button('',key,b);typ=next(v for k,v in next(v for k,v in entry if k=='componentData') if k=='type');definition=next(v for k,v in next(d for d in defs if next(v for k,v in d if k=='key')==typ) if k=='value');parts=next(v for k,v in definition if k=='componentsData');x,y,w,h=map(int,b.split());parts.insert(-1,label('',f'6 0 {w-12} {h}',size,handle,left=True));return entry
# Explicit local choices avoid the host's unrelated generic browser overlay.
for row in range(4):
 y=132+row*70;patternUI.append(panel(f'20 {y} 1240 66'))
 # Direct Selected Pad binding works without a note edit, and lights the row title.
 for page in range(4):
  name=f'CDLaneSelect{page}_{row}'
  define(name,[g.entry('selected lane','Button',g.button_data(plate(178,24,'selected'),plate(178,24),page*4+row,16),'0 0 178 24','No','Show','Always',remap=[('Data','Parameter 65')]),label('','6 0 166 24',18,H('Lane Title '+str(row)),left=True),g.entry('select lane hit','Button',g.button_data('hit.png','hit.png',page*4+row,16),'0 0 178 24','No','Show','Always',remap=[('Data','Parameter 65')])])
  patternUI.append(conditional(inst(name,f'24 {y} 178 24'),'IndexedEnabling/'+str(page)+'/4/'+H('Pad Page')))
 # Direct, touch-sized 1/2/4-bar choices; no native MenuOverlay dispatch.
 for column,length in enumerate([0,1,3,2]):
  patternUI.append(radio(str([1,2,4,3][length]),length,4,'Lane Length '+str(row),f'{24+column*44} {y+24} 42 42'))
 patternUI.append(g.entry('lane lock','Button',g.button_data('lock-on.png','lock-off.png',1,1),f'210 {y+9} 48 48','No','Show','Always',remap=[('Data',H('Lane Lock '+str(row)))]))
 for page in range(4):
  for entry in diceButton('Roll Lane '+str(page*4+row+1),'Pattern Pad Lock '+str(page*4+row+1),f'264 {y+13} 40 40'):
   patternUI.append(conditional(entry,'IndexedEnabling/'+str(page)+'/4/'+H('Pad Page')))
 for col in range(16):
  cell=row*16+col;x=324+col*58
  children=[img('seq-velocity.png','0 0 54 54',H('Cell Level '+str(cell)),128),conditional(img('seq-selection.png','0 0 54 54'),'IndexedEnabling/1/2/'+H('Pattern Cell '+str(cell)))]
  children.append(g.entry('step touch','Button',g.button_data('hit.png','hit.png',1,1),'0 0 54 54','No','Show','Always',remap=[('Data',H('Edit Cell '+str(cell)))]))
  name='CDStepCell'+str(cell);define(name,children);patternUI.append(inst(name,f'{x} {y+6} 54 54'))
for col in range(16):patternUI.append(conditional(panel(f'{324+col*58} 410 54 4','amber'),'IndexedEnabling/'+str(col+1)+'/17/'+H('Pattern Step')))
patternUI.append(label('','20 417 502 38',20,H('Edit Context'),left=True))
for i,title in enumerate(['A STEP','B GROOVE','C LANE','D MORE']):patternUI.append(radio(title,i,4,'Edit Bank',f'{548+i*178} 417 170 40'))
banks=[(['VELOCITY','NUDGE','CHANCE','RATCHET'],['Velocity','Nudge','Chance','Ratchet']),(['RULE','SWING','ACCENT','HUMANIZE'],['Pattern Rule Q 1','Pattern Swing','Pattern Accent','Pattern Humanize']),(['DIVISION','DENSITY','ROLL AMOUNT','LENGTH'],['Pattern Division','Density','Roll Amount','Selected Length']),(['PREVIEW BPM','MODE','ENABLED','SELECT PAD'],['Preview BPM','Pattern Mode','Selected Pattern On','Selected Pad'])]
for bank,(titles,keys) in enumerate(banks):
 children=[]
 for i,(title,key) in enumerate(zip(titles,keys)):
  x=20+i*312;children.extend([heading(title,f'{x+76} 468 218 26',18),boundKnob(title,65 if key=='Selected Pad' else key,f'{x+12} 487 48 48',True,'IndexedEnabling/'+str(bank)+'/4/'+H('Edit Bank')),label('',f'{x+76} 500 218 40',25,'Parameter 65' if key=='Selected Pad' else H(key))])
 if bank==2:
  lengthControls=children[-3:];define('CDLaneAux',children[:-3])
  anchor=[heading('KICK / SNARE: EDIT RULE IN B GROOVE','20 475 920 50',22)]
  define('CDLaneAnchor',anchor,hide=True)
  children=[conditional(inst('CDLaneAux','0 0 1280 628'),'IndexedEnabling/1/2/'+H('Auxiliary Lane')),conditional(inst('CDLaneAnchor','0 0 1280 628'),'IndexedEnabling/0/2/'+H('Auxiliary Lane'))]+lengthControls
 define('CDStepBank'+str(bank),children);patternUI.append(conditional(inst('CDStepBank'+str(bank),'0 0 1280 628'),'IndexedEnabling/'+str(bank)+'/4/'+H('Edit Bank')))
for index in range(regularStart,len(patternUI)):
 patternUI[index]=conditional(conditional(patternUI[index],'IndexedEnabling/0/2/'+H('Break Editor')),'IndexedEnabling/0/2/'+H('Fill Editor'))
breakRow=[heading('BREAK','24 132 178 24',20),radio('ENABLED',1,1,'Break Lane On','24 162 174 42'),g.entry('break lock','Button',g.button_data('lock-on.png','lock-off.png',1,1),'210 141 48 48','No','Show','Always',remap=[('Data',H('Break Lane Lock'))])]
breakRow.extend(diceButton('Roll Break','Break Lane Lock','264 145 40 40'))
for step in range(16):
 x=324+step*58;breakRow.append(heading(str(step+1),f'{x} 105 54 25',17))
 name='CDBreakStep'+str(step);pressed='Local/2/breakStep'+str(step)
 surface=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/'+pressed))
 define(name,[g.entry('mute step','Button',g.button_data(plate(54,54,'amber'),plate(54,54),1,1),'0 0 54 54','No','Show','Always',remap=[('Data',H('Break Cell '+str(step)))]),g.entry('step touch','Slider',surface,'0 0 54 54','No','Show','Always')],[g.action('Mouse Down','Toggle Switch',H('Break Tap '+str(step)),'')]);breakRow.append(inst(name,f'{x} 138 54 54'))
 breakRow.append(conditional(panel(f'{x} 198 54 4','amber'),'IndexedEnabling/'+str(step+1)+'/17/'+H('Pattern Step')))
breakRow.extend([label('','20 225 1240 36',21,H('Break Context'),left=True),heading('LIT STEPS SILENCE ALL DRUMS. TOUCH TO ADD OR REMOVE.','20 267 1240 36',22),heading('PHRASE LENGTH','20 322 1240 28',20)])
for column,index in enumerate([0,1,3,2]):breakRow.append(radio(str([1,2,4,3][index])+' BAR',index,4,'Break Phrase',f'{20+column*150} 358 142 44'))
for column,(title,key) in enumerate([('GAP SIZE / STEPS','Break Gap Steps'),('MAX GAPS / ONE PER BAR','Break Gaps'),('PLACEMENT','Break Placement')]):
 x=20+column*416;breakRow.append(heading(title,f'{x} 430 400 28',20))
 if column<2:
  for choice in range(4):breakRow.append(radio(str(choice+1),choice,4,key,f'{x+choice*98} 468 90 44'))
 else:
  for choice,title in enumerate(['PHRASE END','RANDOM']):breakRow.append(radio(title,choice,2,key,f'{x+choice*200} 468 192 44'))
# Touch sequencer: hide drum Q-Link guides; the engine guards their hidden edits.
define('CDBreakLane',breakRow,hide=True)
patternUI.append(conditional(inst('CDBreakLane','0 0 1280 628'),'IndexedEnabling/1/2/'+H('Break Editor')))
replacements.append(O(('key',H('Break Gap Steps')),('value',['1','2','3','4'])))
replacements.append(O(('key',H('Break Gaps')),('value',['1','2','3','4'])))
fillUI=[heading('END FILL','20 124 1240 42',30),heading('A SHORT VARIATION AT THE END OF THE COMPLETE PATTERN.','20 174 1240 36',22),label('','20 220 1240 32',21,H('Fill Context'),left=True),heading('LENGTH','20 278 390 30',22),heading('AMOUNT','440 278 390 30',22),heading('INSTRUMENTS','860 278 398 30',22)]
for i,title in enumerate(['OFF','LAST 1/2 BEAT','LAST 1 BEAT','LAST 2 BEATS']):fillUI.append(radio(title,i,4,'End Fill',f'20 {318+i*48} 390 42'))
for col,key,choices in [(1,'Fill Amount',['SPARSE','MEDIUM','BUSY']),(2,'Fill Instruments',['SNARE','HATS + PERC','MIXED'])]:
 for i,title in enumerate(choices):fillUI.append(radio(title,i,3,key,f'{20+col*420} {318+i*48} 390 42'))
fillUI.append(g.entry('fill lock','Button',g.button_data('lock-on.png','lock-off.png',1,1),'450 471 48 48','No','Show','Always',remap=[('Data',H('Fill Lock'))]))
fillUI.extend(diceButton('Roll End Fill','Fill Lock','510 475 40 40'))
fillUI.append(heading('ROLL FILL ONLY','564 477 270 36',20))
fillUI.append(heading('KICK + LOCKED DRUMS STAY. BREAK TAKES PRIORITY.','440 518 816 28',19))
define('CDEndFill',fillUI,hide=True)
patternUI.append(conditional(inst('CDEndFill','0 0 1280 628'),'IndexedEnabling/1/2/'+H('Fill Editor')))
patternUI.append(label('','20 548 1240 24',17,H('Status'),left=True))
for title,key,b,kind in [('PREVIEW','Pattern Preview','20 579 166 44','dark'),('FOLLOW HOST','Follow Host','198 579 194 44','dark'),('COPY','Copy Bar','404 579 100 44','dark'),('PASTE','Paste Bar','512 579 100 44','dark'),('CLEAR BAR','Clear Bar','624 579 120 44','dark'),('EXPORT','Export Menu','756 579 204 44','dark'),('ROLL PATTERN','Roll Pattern','972 579 286 44','amber')]:
 if key in ('Pattern Preview','Follow Host'):patternUI.append(radio(title,1,1,key,b))
 else:
  entry=button(title,key,b,kind)
  if key in ('Copy Bar','Paste Bar','Clear Bar'):entry=conditional(entry,'IndexedEnabling/0/2/'+H('Fill Editor'))
  patternUI.append(entry)
for view in range(1,10):
 modal='CDExportMenu' if view==9 else ('CDSide'+str(view) if view in (3,7,8) else ('CDForm'+str(view) if view in (5,6) else 'CDList'+str(view)))
 patternUI.append(conditional(inst(modal,'0 0 1280 628'),'IndexedEnabling/'+str(view)+'/10/'+H('View')))
define('CDPattern',patternUI)
patternTab=O(('version',3),('tabName','PATTERN'),('fnKeyIndex',1),('fnKeySubIndex',0),('qlinkBoundsData',['20 465 1240 80']*4),('componentName','CDPattern'),('initialSize','0 0 1280 628'),('scale',1.0))
for key in ['Kick Rule','Snare Rule','Hat Rule','Perc Rule','Pattern Rule Q 1']:replacements.append(O(('key',H(key)),('value',['Off','Sparse','Groove','Busy'])))
for key in ['Hat Division','Pattern Division']:replacements.append(O(('key',H(key)),('value',['1/4','1/4T','1/4 DOT','1/8','1/8T','1/8 DOT','1/16','1/16T','1/16 DOT','1/32','1/32T','1/32 DOT','1/64','1/64T','1/64 DOT'])))
for row in range(4):replacements.append(O(('key',H('Lane Length '+str(row))),('value',['1 BAR','2 BARS','4 BARS','3 BARS'])))
for key,values in [('Ratchet',['1x','2x','3x','4x','6x','8x']),('Selected Length',['1 BAR','2 BARS','4 BARS','3 BARS']),('Pattern Mode',['4 PART','16 PAD']),('Selected Pattern On',['Off','On']),('Follow Host',['Off','On']),('Pattern Preview',['Off','On']),('Velocity',[str(i) for i in range(1,128)]),('Nudge',[str(i)+' ms' for i in range(-50,51)]),('Chance',[str(i)+'%' for i in range(101)]),('Density',[str(i)+'%' for i in range(101)]),('Roll Amount',[str(i)+'%' for i in range(101)])]:replacements.append(O(('key',H(key)),('value',values)))
tui=O(('pageData',O(('version',1),('componentDefinitions',O(('version',2),('importFiles',[]),('localComponentDefinitions',defs))),('replacementStrings',replacements),('info',O(('version',1),('type','CompleteDescription'))),('tabs',[tab,patternTab]))))
q={i:-1 for i in range(1,17)}
for number,key in zip([13,9,5,1],['Level','Tune','Decay','Pad Dist']):q[number]=names[key]
for number,key in zip([14,10,6,2,15,11,7,3,16,12],['Rate','Pan','Filter','Room Send','Compress','Distortion','Dust','Room','Clipper','Output']):q[number]=names[key]
qlinks=O(('version',4),('info',O(('version',1),('type','CompleteDescription'))),('Screen Mode Q-Links',O(('version',4),('map',[O(('Tab',1),('SubTab',1),('Bank Direction','Column'),('Q-Links',O(*[(f'Q-Link {k}',v)for k,v in q.items()])))]))),('Program Mode Q-Links',O(*[(f'Q-Link {k}',v)for k,v in q.items()])))
patternQ={i:-1 for i in range(1,17)}
for number,key in zip([13,9,5,1,14,10,6,2,15,11,7,3,16,12,8,4],['Velocity','Nudge','Chance','Ratchet','Pattern Rule Q 1','Pattern Swing','Pattern Accent','Pattern Humanize','Pattern Division','Density','Roll Amount','Selected Length','Preview BPM','Pattern Mode','Selected Pattern On','Selected Pad']):patternQ[number]=65 if key=='Selected Pad' else names[key]
page=next(v for k,v in qlinks if k=='Screen Mode Q-Links');maps=next(v for k,v in page if k=='map');maps.append(O(('Tab',2),('SubTab',1),('Bank Direction','Column'),('Q-Links',O(*[(f'Q-Link {k}',v)for k,v in patternQ.items()]))))
(out/'TUI.json').write_text(g.dump_json(tui)+'\n');(out/'Q-Links.json').write_text(g.dump_json(qlinks)+'\n')
print('Crate Dice MAIN, paged browsers, forms and native-size assets:',out)
