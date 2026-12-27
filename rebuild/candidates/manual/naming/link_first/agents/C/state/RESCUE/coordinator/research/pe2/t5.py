import os,struct
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
for t in (0x012B3938,0x012B3978,0x012B39B8,0x012B39F8,0x012B3A38): print(hex(t),[hex(x) for x in struct.unpack('<17I',rd(t,68))][:18])
