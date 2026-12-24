"""slot0.py KIT : each ??_GClass row of the kit: every place of its address in Fable.exe, class by RTTI of the table whose slot 0 it is, direct calls."""
import os,sys,struct,re
S=os.environ['S']; K=S+'/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C/kits/'+sys.argv[1]
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8)+(struct.unpack_from('<I',d,o+40*k+36)[0],) for k in range(n)]
def off(v):
    for vs,va,rs,rp,c in SEC:
        if va+0x400000<=v<va+0x400000+rs: return rp+v-va-0x400000
def rd(v): x=off(v); return struct.unpack_from('<I',d,x)[0] if x is not None else 0
def cls(t):
    c=rd(t-4)
    if off(c) is None: return None
    td=rd(c+12); x=off(td)
    if x is None or d[x+8:x+12] not in(b'.?AV',b'.?AU'): return None
    return d[x+8:d.index(b'\0',x+8)].decode()[4:-2]
calls={}
for vs,va,rs,rp,c in SEC:
    if c&0x20000000:
        b=d[rp:rp+rs]
        for m in re.finditer(rb'[\xe8\xe9]',b):
            i=m.start()
            if i+5<=len(b): calls.setdefault((va+0x400000+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff,[]).append(hex(va+0x400000+i))
ok=bad=0
for l in open(K+'/SELF_SYMBOLS.tsv'):
    p=l.rstrip('\n').split('\t'); m=re.match(r'\?\?_G(.+?)@@[UM]AEPAXI@Z',p[1]) if len(p)>1 else None
    if not m: continue
    a=int(p[0],16); w=[]
    for vs,va,rs,rp,c in SEC:
        b=d[rp:rp+rs]; i=b.find(struct.pack('<I',a))
        while i>=0: w.append(va+0x400000+i); i=b.find(struct.pack('<I',a),i+1)
    t=[(hex(x),cls(x)) for x in w]; good=any(c==m[1] for _,c in t) and all(c==m[1] for _,c in t)
    ok+=good; bad+=not good
    if not good or a in calls: print(p[0],m[1],t,'calls',calls.get(a))
print('right',ok,'to look at',bad)
