#!/usr/bin/env python3
"""Generate native-size ION artwork and documented SDK TUI; never crop concept art."""
import json,sys,math
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
P=Path(__file__).resolve().parents[1];SDK=P.parents[2]/'third_party/mpc-plugin-builder-sdk'
sys.path.insert(0,str(SDK/'tools'));import gen_ui as g
O=g.obj;out=P/'skins';out.mkdir(exist_ok=True);defs=[];serial=0
navy='#101923';ivory='#f3e5cf';amber='#edae54';line='#536271';muted='#b2bdc7'
def font(size,weight=500):
 f=ImageFont.truetype(str(P/'design/typography/SpaceGrotesk.ttf'),size);f.set_variation_by_axes([weight]);return f
def save(im,name):im.save(out/name);return name
def image(file,b,handle=None,frames=None):
 d=O(('version',2),('imageType','FilmStrip' if frames else 'Regular'),('colour','0'),('image',file))
 if frames:d.extend([('numFrames',frames),('handleName',handle),('animated',False)])
 return g.entry(file,'Image',d,b,'No','Show','Always')
def plate(w,h,selected=False):
 name=f'plate-{w}-{h}-{int(selected)}.png'
 if (out/name).exists():return name
 im=Image.new('RGBA',(w,h));d=ImageDraw.Draw(im);d.rounded_rectangle((1,1,w-2,h-2),9,fill='#403323' if selected else '#15212c',outline=amber if selected else line,width=2 if selected else 1);return save(im,name)
def panel(b,selected=False):
 x,y,w,h=map(int,b.split());return image(plate(w,h,selected),b)
def gold(w,h):
 name=f'gold-{w}-{h}.png';im=Image.new('RGBA',(w,h));d=ImageDraw.Draw(im);d.rounded_rectangle((1,1,w-2,h-2),9,fill=amber,outline='#ffcc79',width=2);return save(im,name)
def padPlate(p,selected=False):
 w,h=113,98;name=f'pad-{p}-{int(selected)}.png';im=Image.open(out/plate(w,h,selected)).convert('RGBA');d=ImageDraw.Draw(im)
 color=amber if selected else (['#7d9cac','#8c89ad','#6cabbf','#6cabbf'][p//4]);d.rounded_rectangle((1,1,w-2,h-2),9,outline=color,width=2);return save(im,name)
def text(s,b,size=20,color=ivory):
 global serial
 serial+=1;_,_,w,h=map(int,b.split());im=Image.new('RGBA',(w,h));d=ImageDraw.Draw(im);f=font(size,600 if size>25 else 500)
 while f.getlength(s)>w-8 and size>12:size-=1;f=font(size)
 d.text((w/2,h/2),s,font=f,fill=color,anchor='mm');return image(save(im,f'text-{serial}.png'),b)
def label(index,b,size=20):return g.entry('value','Label',g.label_data('Value','fff3e5cf',size,'horizontallyCentred verticallyCentred'),b,'No','Show','Always',remap=[('Data',H(index))])
def H(i):return 'Parameter '+str(i)
def define(name,children,actions=None):defs.append(O(('key',name),('value',g.component_definition(actions or [],children,'00000000',ignore_mouse=not bool(actions)))))
def inst(name,b):return g.entry(name,name,O(('version',1),('handleName','Data')),b,'Children','Show','Always',remap=[('Data',H(0))])
def button(caption,index,b,accent=False):
 global serial
 serial+=1;name='Action'+str(serial);_,_,w,h=map(int,b.split());local='Local/2/ionPress'+str(serial)
 hit=O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/'+local))
 children=[g.entry('press','Button',g.button_data(plate(w,h,True),gold(w,h) if accent else plate(w,h),1,1),'0 0 '+str(w)+' '+str(h),'No','Show','Always',remap=[('Data',local)]),text(caption,f'0 0 {w} {h}',22,'#101923' if accent else ivory)]
 if 'ROLL' in caption:children[1]=text(caption,f'42 0 {w-48} {h}',22,'#101923' if accent else ivory);children.append(image('dice-dark.png' if accent else 'dice.png',f'12 {(h-28)//2} 28 28'))
 children.append(g.entry('hit','Slider',hit,f'0 0 {w} {h}','No','Show','Always'))
 define(name,children,[g.action('Mouse Down','Toggle Switch',H(index),''),g.action('Mouse Down','Toggle Switch',local,'')]);return inst(name,b)
def radio(caption,index,value,count,b):
 global serial
 serial+=1;name='Radio'+str(serial);_,_,w,h=map(int,b.split());children=[g.entry('state','Button',g.button_data(plate(w,h,True),plate(w,h),value,count),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',H(index))]),text(caption,f'0 0 {w} {h}',20),g.entry('hit','Button',g.button_data('hit.png','hit.png',value,count),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',H(index))])];define(name,children);return inst(name,b)
def lock(index,b):return g.entry('lock','Button',g.button_data('locked.png','unlocked.png',1,1),b,'No','Show','Always',remap=[('Data',H(index))])
# Separate original equal-sized rotary artwork, true native-size frame strips.
strip=Image.new('RGBA',(64,64*127))
for frame in range(127):
 im=Image.new('RGBA',(64,64));d=ImageDraw.Draw(im);d.arc((3,3,61,61),135,405,fill=line,width=3)
 d.arc((3,3,61,61),135,135+270*frame/126,fill=amber,width=3)
 d.ellipse((9,9,55,55),fill='#1e2b35',outline='#73818c',width=1)
 a=math.radians(135+270*frame/126);d.line((32+math.cos(a)*10,32+math.sin(a)*10,32+math.cos(a)*21,32+math.sin(a)*21),fill=ivory,width=3);strip.alpha_composite(im,(0,frame*64))
save(strip,'knob.png');save(Image.new('RGBA',(2,2)),'hit.png')
for locked in (False,True):
 im=Image.new('RGBA',(36,36));d=ImageDraw.Draw(im);ink=amber if locked else muted
 d.rounded_rectangle((1,1,34,34),5,outline=ink,width=1);d.rounded_rectangle((10,17,26,29),2,fill=ink)
 if locked:d.arc((12,6,24,23),180,360,fill=ink,width=2);d.line((12,12,12,20),fill=ink,width=2);d.line((24,12,24,20),fill=ink,width=2)
 else:d.arc((17,4,30,21),180,350,fill=ink,width=2);d.line((17,10,17,20),fill=ink,width=2)
 save(im,'locked.png' if locked else 'unlocked.png')
im=Image.new('RGBA',(28,28));d=ImageDraw.Draw(im);d.rounded_rectangle((1,1,26,26),4,outline=amber,width=2)
for x,y in [(8,8),(20,8),(14,14),(8,20),(20,20)]:d.ellipse((x-2,y-2,x+2,y+2),fill=amber)
save(im,'dice.png')
ink=Image.new('RGBA',(28,28));ink.alpha_composite(im);px=ink.load()
for yy in range(28):
 for xx in range(28):
  if px[xx,yy][3]:px[xx,yy]=(16,25,35,px[xx,yy][3])
save(ink,'dice-dark.png')
bg=Image.new('RGB',(1280,628),navy);d=ImageDraw.Draw(bg)
for r in (12,17,22):d.ellipse((36-r,29-r,36+r,29+r),outline='#886a3c',width=1)
pts=[(x,29-10*math.sin((x-14)*math.pi/22))for x in range(14,59)];d.line(pts,fill=amber,width=2);save(bg,'background.png')
roles=['KICK','SNARE','KICK 2','SNARE 2','CLOSED HAT','OPEN HAT','RIDE','CRASH','PERC','PERC','RIM','CLAP','METAL','BELL','TOM','FX']
macroNames=['Pitch','Tone','Shape','Feedback','Attack','Decay','Punch','Bend','Metal','Noise','Drive','Filter','Level','Pan','Send','Choke']
meta=json.loads((P/'build/params.json').read_text())['params']
def footer():return [button('UNLOCK ALL',63,'14 566 208 52'),button('UNDO',62,'234 566 144 52'),button('ROLL PAD',60,'784 566 232 52'),button('ROLL KIT',61,'1028 566 238 52',True)]
def header():return [image('background.png','0 0 1280 628'),text('ION DRUM','67 0 400 43',34),text('6-OP FM DRUM SYNTH','69 39 358 24',16,muted),button('<',64,'824 8 52 44'),panel('884 8 322 44'),label(3,'888 8 314 44',22),button('>',65,'1214 8 52 44')]
def knob(index,title,x,y,lockIndex=None):
 global serial
 serial+=1;name='Knob'+str(serial)+'Param'+str(index)
 define(name,[g.entry(title,'Knob',g.knob_filmstrip_data('knob.png',127,'Vertical'),'0 0 64 64','Yes','Show','Always',remap=[('Data',H(index))])],[g.action('Mouse Down','Q-Link',H(index),'')])
 arr=[inst(name,f'{x+13} {y+37} 64 64'),text(title,f'{x} {y+103} 90 26',18),label(index,f'{x} {y+130} 90 28',19)]
 if lockIndex is not None:arr.append(lock(lockIndex,f'{x+2} {y} 36 36'))
 return arr
# MAIN view switching changes only the editor and Q-Link proxies, never the sound.
PV,PC,PA,PL,PR,PU,PSR=3035,3036,3052,3003,3001,3002,3068
def main_view(entry,n):
 bounds=next(v for k,v in entry if k=='bounds');bounds[0]=('version',2)
 bounds[:]=[(k,'Hide'if k=='showWhenDataModelInvalid'else v)for k,v in bounds]
 bounds.append(('additionalInvalidatingHandles',[f'IndexedEnabling/{n}/2/Parameter {PV}']));return entry
main=header()+[panel('510 66 756 36'),label(1,'520 66 736 36',23)]
for row in range(4):
 for col in range(4):
  p=(3-row)*4+col;x=14+col*121;y=104+row*105;w=113;h=98
  name='Pad'+str(p);children=[g.entry('selection','Button',g.button_data(padPlate(p,True),padPlate(p),p,16),f'0 0 {w} {h}','No','Show','Always',remap=[('Data',H(1))]),text(f'{p+1:02}',f'5 20 {w-10} 42',30),text(roles[p],f'3 62 {w-6} 27',15),g.entry('hit','Slider',O(('version',2),('sliderType','ColourBar'),('direction','Horizontal'),('backgroundColour','00000000'),('outlineColour','00000000'),('valueColour','00000000'),('isBipolar',False),('handleName','ResetOnGestureEnd/Local/2/pad'+str(p))),f'0 0 {w} {h}','No','Show','Always')]
  define(name,children,[g.action('Mouse Down','Toggle Switch',H(66+p),'')]);main.append(inst(name,f'{x} {y} {w} {h}'));main.append(lock(82+p*176+28,f'{x+74} {y+4} 36 36'))
rects=['510 108 371 201','895 108 371 201','510 327 371 201','895 327 371 201']
for bank,(rect,title) in enumerate(zip(rects,['A / CHARACTER','B / ENVELOPE','C / TEXTURE','D / MIX'])):
 x,y,w,h=map(int,rect.split());main+=[panel(rect),text(title,f'{x+8} {y+4} {w-16} 30',23)]
 for j in range(4):f=bank*4+j;main+=knob(PC+f,macroNames[f],x+5+j*91,y+36,20+f if f<12 else None)
main+=footer();define('IonSound',main)
pattern=header()+[panel('510 66 756 36'),text('GENERATIVE RHYTHM / 16 FM PADS','520 66 736 36',23)]
for row in range(4):
 for col in range(4):
  p=(3-row)*4+col;x=14+col*121;y=104+row*105
  pattern.extend([radio(f'{p+1:02} {roles[p]}',1,p,16,f'{x} {y} 113 98'),label(PA+p,f'{x+6} {y+56} 64 32',22),lock(PL+p,f'{x+74} {y+4} 36 36')])
patternNames=['Length','Style','Swing','Vel Var','Kick','Snare','Hat','Perc','Hat Division','Velocity','Accent','BPM','Preview','Follow Host','Pad','Master']
for bank,(rect,title)in enumerate(zip(rects,['A / TIMING','B / DENSITY','C / FEEL','D / PLAYBACK'])):
 x,y,w,h=map(int,rect.split());pattern.extend([panel(rect),text(title,f'{x+8} {y+4} {w-16} 30',23)])
 for j in range(4):f=bank*4+j;pattern+=knob(PC+f,patternNames[f],x+5+j*91,y+36)
pattern.extend([button('UNLOCK ALL',63,'14 566 208 52'),button('UNDO',PU,'234 566 144 52'),button('ROLL PAD',PSR,'784 566 232 52'),button('ROLL PATTERN',PR,'1028 566 238 52',True)])
define('IonPattern',pattern)
mainSwitch=[main_view(inst('IonSound','0 0 1280 628'),0),main_view(inst('IonPattern','0 0 1280 628'),1),radio('SOUND',PV,0,2,'406 566 164 52'),radio('PATTERN',PV,1,2,'582 566 182 52')]
define('IonMain',mainSwitch)
pages=[('MAIN','IonMain',rects,list(range(PC,PC+16)))]
layouts=[('FM',['A / FREQUENCY','B / OP ENVELOPE','C / OPERATOR','D / ALGORITHM'],[34,35,36,37,38,39,40,42,32,33,41,43,56,7,12,5]),('ENVELOPE',['A / AMP + PITCH','B / OP ENVELOPE','C / TIMBRE','D / MIX'],[8,9,10,11,38,39,40,42,5,6,7,12,16,17,18,19]),('MOD',['A / RESPONSE','B / PITCH','C / MATERIAL','D / TEXTURE'],[42,43,10,7,4,11,34,36,5,6,12,41,13,14,15,18]),('FX',['A / PAD TEXTURE','B / MIX','C / MASTER'],[14,15,13,18,16,17,19,0])]
for title,titles,indices in layouts:
 children=header()+[panel('14 70 370 44'),label(1,'20 70 358 44',23)]
 for o in range(6):children.append(radio('OP '+str(o+1),2,o,6,f'{414+o*142} 70 132 44'))
 if title=='FM':
  from routing_diagram import routing,draw_graph
  edges,carrierMasks,names=routing();manifest=[]
  children.extend([radio('CLASSIC',3069,0,3,'14 128 116 34'),radio('RUBBER',3069,1,3,'141 128 116 34'),radio('METAL',3069,2,3,'268 128 116 34'),label(56,'14 170 370 30',21)])
  for algo in range(8):
   im,positions,nodeWidth=draw_graph(edges[algo],carrierMasks[algo],font)
   diagram=[image(save(im,f'algorithm-{algo}.png'),'0 0 370 226')]
   for n,(cx,cy)in positions.items():
    width=int(nodeWidth);height=26;carrier=bool(carrierMasks[algo]&(1<<n));images=[]
    for enabled in (False,True):
     node=Image.new('RGBA',(width,height));draw=ImageDraw.Draw(node);ink=amber if carrier else ivory
     draw.rounded_rectangle((1,1,width-2,height-2),4,fill=('#403323'if carrier else'#263540')if enabled else'#182029',outline=ink if enabled else'#46515a',width=1)
     draw.text((width/2,height/2),'OP '+str(n+1),font=font(14),fill=ink if enabled else'#63717b',anchor='mm')
     images.append(save(node,f'route-node-{width}-{int(carrier)}-{n}-{int(enabled)}.png'))
    select=Image.new('RGBA',(width,height));ImageDraw.Draw(select).rounded_rectangle((1,1,width-2,height-2),4,outline='#67cadb',width=2);sel=save(select,f'route-select-{width}.png')
    blank=save(Image.new('RGBA',(width,height)),f'route-blank-{width}.png');name=f'RoutingNode{algo}_{n}'
    define(name,[g.entry('enabled','Button',g.button_data(images[1],images[0],1,1),f'0 0 {width} {height}','No','Show','Always',remap=[('Data',H(3086+n))]),g.entry('selected','Button',g.button_data(sel,blank,n,6),f'0 0 {width} {height}','No','Show','Always',remap=[('Data',H(2))]),g.entry('hit','Button',g.button_data(blank,blank,n,6),f'0 0 {width} {height}','No','Show','Always',remap=[('Data',H(2))])])
    diagram.append(inst(name,f'{round(cx-width/2)} {round(cy-height/2)} {width} {height}'))
   container='RoutingGraph'+str(algo);define(container,diagram)
   en=inst(container,'14 211 370 226');bounds=next(v for k,v in en if k=='bounds');bounds[0]=('version',2);bounds[:]=[(k,'Hide'if k=='showWhenDataModelInvalid'else v)for k,v in bounds];bounds.append(('additionalInvalidatingHandles',[f'IndexedEnabling/{algo}/8/Parameter 56']));children.append(en)
   manifest.append({'name':names[algo],'edges':edges[algo],'carriers':carrierMasks[algo],'nodes':positions,'node_width':nodeWidth})
  (P/'build/routing-diagrams.json').write_text(json.dumps(manifest,indent=2)+'\n')
  children.extend([text('Amber OUT / white MOD / loops FB','14 443 370 22',16,muted),text('Blue = selected / dark = disabled','14 466 370 22',16,muted),radio('LOCK ALGORITHM',57,1,1,'30 493 338 44')])
 else:children+=[text('SELECTED PAD','14 170 370 36',25),label(59,'14 212 370 44',25),text('Edit without changing other pads','14 280 370 35',19,muted),radio('LOCK PAD',58,1,1,'30 493 338 44')]
 qrect=[]
 for b in range((len(indices)+3)//4):
  x=414+(b%2)*431;y=128+(b//2)*214;rect=f'{x} {y} 421 201';qrect.append(rect);children+=[panel(rect),text(titles[b],f'{x+6} {y+4} 409 30',23)]
  for j,index in enumerate(indices[b*4:b*4+4]):
   lockIndex=44+index-32 if 32<=index<44 else (20+index-4 if 4<=index<16 else (57 if index==56 else None))
   children+=knob(index,meta[index]['name'],x+16+j*100,y+36,lockIndex)
 while len(qrect)<4:qrect.append('0 0 0 0')
 children+=footer();name='Ion'+title;define(name,children);pages.append((title,name,qrect,indices))
# Dedicated sixth native tab: no Q-Link leakage from musical editors into file operations.
E=2898
EV,EF,EL,EC,EP,ET,EW,ECH,EU,ED,EUSE,EPREV,ENEXT,EOPEN,ECLOSE,ENAME,EDONE,ESET,EBACK,ECLEAR,EBUSY,EPROGRESS,ESTATUS,EFOLDER,ENAMET,EPAGE,EROW,EROWEND,ERT,ERTEND,EKEY,EKEYEND,EMARK=range(26) if False else (0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,34,34,42,42,81,81)
def show_when(entry,n):
 bounds=next(v for k,v in entry if k=='bounds');bounds[0]=('version',2)
 bounds[:]=[(k,'Hide' if k=='showWhenDataModelInvalid'else v)for k,v in bounds]
 bounds.append(('additionalInvalidatingHandles',[f'IndexedEnabling/{n}/3/Parameter {E+EV}']));return entry
form=[text('EXPORT','16 64 300 42',29),text('Current sound → native MPC kit or WAV','342 66 900 38',23,muted),panel('14 111 1252 170')]
for j,(index,title)in enumerate([(EF,'FORMAT'),(EL,'VELOCITY LAYERS'),(EP,'NAME POSITION'),(ET,'LETTER')]):
 x=22+j*311;name=f'ExportKnob{j}';define(name,[g.entry(title,'Knob',g.knob_filmstrip_data('knob.png',127,'Vertical'),'0 0 64 64','Yes','Show','Always',remap=[('Data',H(E+index))])],[g.action('Mouse Down','Q-Link',H(E+index),'')]);form.extend([text(title,f'{x} 118 300 30',22),inst(name,f'{x+118} 154 64 64'),label(E+index,f'{x} 225 300 38',22)])
form.extend([panel('14 301 956 58'),text('NAME','24 310 104 40',21),label(E+ENAMET,'132 310 818 40',25),button('SET LETTER',E+ESET,'984 301 282 58'),panel('14 377 1252 64'),text('FOLDER','24 389 112 38',21),label(E+EFOLDER,'142 386 1114 44',22),text('XPM: synthesis + pad Drive / Filter; native Level / Pan / Choke. Send is excluded.','14 450 1252 30',19,muted),text('PAD WAV + FX: selected pad at full velocity, with internal Send / Pan / Master.','14 480 1252 30',19,muted),label(E+ESTATUS,'14 518 1126 35',20),label(E+EPROGRESS,'1144 518 122 35',20),button('OUTPUT FOLDER',E+ECH,'14 566 266 52'),button('EDIT NAME',E+ENAME,'292 566 216 52'),button('EXPORT',E+EW,'1034 566 232 52',True)])
define('IonExportForm',form)
browser=[text('OUTPUT FOLDER','16 64 570 42',28),button('UP',E+EU,'640 67 144 42'),button('STORAGE',E+ED,'796 67 220 42'),button('BACK',E+ECLOSE,'1028 67 238 42'),label(E+EPAGE,'14 114 1252 34',21)]
for n in range(8):
 y=156+n*44;name='ExportRow'+str(n)
 define(name,[g.entry('selected row','Button',g.button_data(plate(1252,40,True),plate(1252,40),1,1),'0 0 1252 40','No','Show','Always',remap=[('Data',H(E+EMARK+n))]),label(E+ERT+n,'20 0 1212 40',21),g.entry('hit','Button',g.button_data('hit.png','hit.png',1,1),'0 0 1252 40','No','Show','Always',remap=[('Data','Local/2/exportRow'+str(n))])],[g.action('Mouse Down','Toggle Switch',H(E+EROW+n),'')])
 browser.append(inst(name,f'14 {y} 1252 40'))
browser.extend([label(E+ESTATUS,'14 513 1252 30',19),button('< PAGE',E+EPREV,'14 566 192 52'),button('PAGE >',E+ENEXT,'218 566 192 52'),button('OPEN SELECTED',E+EOPEN,'422 566 282 52'),button('USE THIS FOLDER',E+EUSE,'920 566 346 52',True)])
define('IonExportBrowser',browser)
keyboard=[text('EDIT EXPORT NAME','14 64 770 42',29),button('BACK',E+EDONE,'1034 67 232 42'),panel('14 116 1252 56'),label(E+ENAMET,'30 121 1220 44',27)]
for n,c in enumerate('ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-'):
 x=14+(n%13)*96;y=190+(n//13)*66
 keyboard.append(button('SPACE'if c==' 'else c,E+EKEY+n,f'{x} {y} 90 56'))
keyboard.extend([text('POSITION','60 404 210 28',20),label(E+EP,'60 438 210 32',23),text('LETTER','334 404 210 28',20),label(E+ET,'334 438 210 32',23),text('Choose Position + Letter, then SET LETTER.','580 417 674 42',21,muted),button('BACKSPACE',E+EBACK,'14 566 242 52'),button('CLEAR',E+ECLEAR,'268 566 184 52'),button('SET LETTER',E+ESET,'464 566 260 52'),button('DONE',E+EDONE,'1034 566 232 52',True)])
define('IonExportName',keyboard)
exportUI=header()
for view,name in enumerate(['IonExportForm','IonExportBrowser','IonExportName']):exportUI.append(show_when(inst(name,'0 0 1280 628'),view))
define('IonEXPORT',exportUI)
pages.append(('EXPORT','IonEXPORT',[],[E+EF,E+EL,E+EP,E+ET,E+EC]))

tabs=[];maps=[];qlnums=[13,9,5,1,14,10,6,2,15,11,7,3,16,12,8,4]
for n,(title,name,rectangles,indices)in enumerate(pages):
 tabs.append(O(('version',3),('tabName',title),('fnKeyIndex',n),('fnKeySubIndex',0),('qlinkBoundsData',rectangles),('componentName',name),('initialSize','0 0 1280 628'),('scale',1.0)))
 q={k:-1 for k in range(1,17)}
 for key,index in zip(qlnums,indices):q[key]=index
 maps.append(O(('Tab',n+1),('SubTab',1),('Bank Direction','Column'),('Q-Links',O(*[(f'Q-Link {k}',v)for k,v in q.items()]))))
replacements=[]
for p in meta:
 # The dump contains labels/choices but not the source Param metadata; known UI discrete steps stay explicit.
 i=p['index'];values=None
 if i==1:values=[f'PAD {n+1:02} / {roles[n]}'for n in range(16)]
 elif i==2:values=[str(n+1)for n in range(6)]
 elif i==3:values=['DEEP METAL','ELASTIC','GLASS ROOM','INIT']
 elif i==E+EF:values=['XPM KIT + WAV','PAD WAV + FX','MIDI FOR XPM','MIDI FOR ION']
 elif i==E+EL:values=['1 LAYER','4 LAYERS']
 elif i==E+EP:values=[str(n+1)for n in range(25)]
 elif i==E+ET:values=['SPACE'if c==' 'else c for c in 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-']
 elif i==E+EC:values=[str(n+1)for n in range(4096)]
 elif i==32:values=['OFF','ON']
 elif i==33:values=['RATIO','FIXED']
 elif i==41:values=['SINE','SOFT','TRI','SAW']
 elif i==56:values=['THREE PAIRS','TWIN STACKS','SIX STACK','METAL PAIRS','FIVE TO ONE','SPLIT FAN','ADDITIVE','CROSS BODY']
 if values:replacements.append(O(('key',H(i)),('value',values)))
tui=O(('pageData',O(('version',1),('componentDefinitions',O(('version',2),('importFiles',[]),('localComponentDefinitions',defs))),('replacementStrings',replacements),('info',O(('version',1),('type','CompleteDescription'))),('tabs',tabs))))
ql=O(('version',4),('info',O(('version',1),('type','CompleteDescription'))),('Screen Mode Q-Links',O(('version',4),('map',maps))),('Program Mode Q-Links',next(v for k,v in maps[0]if k=='Q-Links')))
(out/'TUI.json').write_text(g.dump_json(tui)+'\n');(out/'Q-Links.json').write_text(g.dump_json(ql)+'\n')
refs=set()
def collect(v):
 if isinstance(v,str) and v.endswith('.png'):refs.add(v)
 elif isinstance(v,dict):
  for child in v.values():collect(child)
 elif isinstance(v,list):
  for child in v:collect(child)
collect(json.loads(g.dump_json(tui)))
for file in out.glob('*.png'):
 if file.name not in refs:file.unlink()
print('Generated six pages with native 64px knobs and 36px locks:',out)
