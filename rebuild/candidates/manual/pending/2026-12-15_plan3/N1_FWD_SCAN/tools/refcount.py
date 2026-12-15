# refcount.py IN OUT : append call / jmp / ptr reference counts (whole image) for column 1 addresses of IN
import sys,struct,collections
sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/adv'); import rdis
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
T={int(r[0],16) for r in rows}; c=collections.defaultdict(lambda:[0,0,0]); ps=collections.defaultdict(list)
a0,vs,ro,rs=[s for s in rdis.secs if s[0]==0x401000][0]; tb=rdis.d[ro:ro+rs]
for i in range(len(tb)-5):
    o=tb[i]
    if o in(0xE8,0xE9):
        t=(a0+i+5+struct.unpack_from('<i',tb,i+1)[0])&0xffffffff
        if t in T: c[t][0 if o==0xE8 else 1]+=1
for va,vsz,rof,rsz in rdis.secs:
    b=rdis.d[rof:rof+rsz]
    for i in range(0,len(b)-3):
        v=struct.unpack_from('<I',b,i)[0]
        if v in T: c[v][2]+=1; ps[v].append(va+i)
with open(sys.argv[2],'w') as f:
    for r in rows:
        a=int(r[0],16); f.write('\t'.join(r+[str(x) for x in c[a]]+[','.join('%08x'%p for p in ps[a][:3])])+'\n')
