# slots.py <vtaddr> <n>: each retail vftable slot: index, target, tracker status, self (rec.json)
import os,sys,struct,json
E=open(os.environ['FABLE_EXE'],'rb').read(); rec=json.load(open(os.environ['A']+'/trk/rec.json'))
pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def rd(va):
    for vsz,v,rs,rp in SEC:
        if v+0x400000<=va<v+0x400000+rs: return struct.unpack_from('<I',E,rp+va-v-0x400000)[0]
vt=int(sys.argv[1],16)
for i in range(int(sys.argv[2])):
    x=rd(vt+4*i); r=rec.get('%08x'%x,{}); print(i,'%08x'%x,r.get('status'),r.get('self_leaf'))
