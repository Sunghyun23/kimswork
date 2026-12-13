import xml.etree.ElementTree as ET,json,struct
from pathlib import Path
P=Path(__file__).resolve().parents[1];root=P/'build/export-test-data'
for folder,count in [('QA & ION',4),('QA & ION 2',1)]:
 file=root/folder/'QA & ION.xpm';doc=ET.parse(file);program=doc.find('Program');assert program.attrib['type']=='Drum';assert program.findtext('ProgramName')=='QA & ION'
 instruments=program.find('Instruments');assert len(instruments)==128
 for pad,inst in enumerate(instruments):
  layers=list(inst.find('Layers'));assert len(layers)==4
  for n,layer in enumerate(layers):
   on=pad<16 and n<count;assert (layer.findtext('Active')=='True')==on
   if not on:continue
   assert int(layer.findtext('VelStart'))==(n*32 if count==4 else 0);assert int(layer.findtext('VelEnd'))==(n*32+31 if count==4 else 127)
   sample=root/folder/layer.findtext('SampleFile');data=sample.read_bytes();assert data[:4]==b'RIFF'and data[8:12]==b'WAVE';assert struct.unpack_from('<I',data,4)[0]+8==len(data)
   fmt,ch,sr,rate,align,bits=struct.unpack_from('<HHIIHH',data,20);assert(fmt,ch,sr,bits,align)==(1,1,44100,24,3);assert rate==sr*align
   frames=struct.unpack_from('<I',data,40)[0]//3;assert int(layer.findtext('SampleEnd'))==frames
 assert len(program.find('PadNoteMap'))==128
 assert instruments[4].findtext('MuteGroup')=='1'and instruments[5].findtext('MuteGroup')=='1'
print('PASS XPM XML, 128 instrument/map records, 16 active pads, velocity boundaries and PCM24 RIFF/sample lengths')
