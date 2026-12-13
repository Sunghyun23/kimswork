"""Layout from the exact C++ DSP graph; no second set of routing constants."""
import json,re,math
from pathlib import Path
from PIL import Image,ImageDraw
P=Path(__file__).resolve().parents[1]
def routing():
 s=(P/'src/Routing.h').read_text()
 edges=json.loads('['+re.search(r'edges\[8\]\[6\]=\{(.*?)\};',s,re.S).group(1).replace('{','[').replace('}',']')+']')
 carriers=json.loads('['+re.search(r'carriers\[8\]=\{(.*?)\}',s,re.S).group(1)+']')
 names=re.findall(r'"([^"]+)"',re.search(r'algorithms\[8\]=\{(.*?)\}',s,re.S).group(1))
 return edges,carriers,names

def layout(edges):
 depth=[]
 for src in range(6):
  targets=[dst for dst in range(src)if edges[dst]&(1<<src)]
  depth.append(max((depth[dst]+1 for dst in targets),default=0))
 height=max(depth);positions={};width=46 if depth.count(0)>4 else 62
 for level in range(height+1):
  group=[n for n in range(6)if depth[n]==level]
  for j,n in enumerate(group):positions[n]=((j+1)*370/(len(group)+1),175-(level*155/max(1,height)))
 return positions,width

def draw_graph(edges,carriers,font):
 im=Image.new('RGBA',(370,226));d=ImageDraw.Draw(im);pos,width=layout(edges)
 def arrow(a,b,color):
  d.line([a,b],fill=color,width=2);angle=math.atan2(b[1]-a[1],b[0]-a[0]);pts=[b,(b[0]-6*math.cos(angle-.48),b[1]-6*math.sin(angle-.48)),(b[0]-6*math.cos(angle+.48),b[1]-6*math.sin(angle+.48))];d.polygon(pts,fill=color)
 for dst,mask in enumerate(edges):
  for src in range(6):
   if mask&(1<<src):arrow((pos[src][0],pos[src][1]+12),(pos[dst][0],pos[dst][1]-13),'#b2bdc7')
 for n,(x,y)in pos.items():
  right=x+width/2;d.arc((right-3,y-19,right+13,y+7),220,550,fill='#697b88',width=1)
  d.polygon([(right+2,y-13),(right+7,y-14),(right+5,y-8)],fill='#697b88')
 active=[n for n in range(6)if carriers&(1<<n)];xs=[pos[n][0]for n in active];d.line([(min(xs),198),(max(xs),198)],fill='#edae54',width=2)
 for n in active:arrow((pos[n][0],pos[n][1]+12),(pos[n][0],198),'#edae54')
 d.text(((min(xs)+max(xs))/2,215),'OUT',font=font(14),fill='#edae54',anchor='mm')
 return im,pos,width
