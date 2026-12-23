import sys,struct,bisect,pickle; sys.argv=sys.argv[:1]
from shared_auto import *
from copies import pe
V=[l.split('\t') for l in open(ME+'/SPLIT_VARIABLES.tsv').read().split('\n')[1:] if l]
D=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
import re as _r
h=struct.unpack_from('<I',D,0x3c)[0]; n=struct.unpack_from('<H',D,h+6)[0]; o=h+24+struct.unpack_from('<H',D,h+20)[0]
U={}
for i in range(n):
    nm=D[o+40*i:o+40*i+8].rstrip(b'\0'); vs,va,rs,rp=struct.unpack_from('<IIII',D,o+40*i+8)
    if nm!=b'.text': continue
    T=D[rp:rp+rs]; base=0x400000+va
    for v in V:
        b=struct.pack('<I',int(v[0],16)); p=T.find(b); s=[]
        while p>=0:
            x=base+p; k=bisect.bisect_right(starts,x)-1; f='%08x'%starts[k]
            if f not in s: s.append(f)
            p=T.find(b,p+1)
        U[v[0]]=s
pickle.dump(U,open(ME+'/work/varusers.pkl','wb'))
if __name__=='__main__':
    for v in V:
        if _r.search('g_tree|static_|Static_|Unproven|g_prog|CLOUD_MAX|CurrentInter|PActive|JACK|_MIN|_RANGE|POINT_CALL|B1@|S1@',v[2]):
            print(v[0],v[2][:150]); 
            for f in U[v[0]][:9]: print('    ',f,dem([selfn.get(f,'?')])[selfn.get(f,'?')][:100])
