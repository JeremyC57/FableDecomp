# slotrtti.py KIT: for each row of in/KIT: the class table slot that rebuild/manifest/rtti-vtables.tsv gives for its address, read again from Fable.exe
import os,struct,sys,collections
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(k)]
def w(a):
    for s in S:
        if s[2]+0x400000<=a<s[2]+0x400000+min(s[1],s[3]): return struct.unpack_from('<I',d,a-0x400000-s[2]+s[4])[0]
T=collections.defaultdict(list)
for l in open(os.environ['W']+'/rebuild/manifest/rtti-vtables.tsv'):
    c=l.rstrip('\n').split('\t')
    if len(c)>3: T[c[3]].append(c[:3])
R=open(os.environ['L']+'/in/'+sys.argv[1]+'/rows.txt').read().split(); n=0
for r in R:
    x=T.get(r,[]); ok=bool(x) and all(w(int(v,16)+4*int(s))==int(r,16) for c,v,s in x); n+=ok
    if not ok: print('no slot or another function',r,x)
print(sys.argv[1],len(R),'rows',n,'stand in the slot of the table that the manifest names')
