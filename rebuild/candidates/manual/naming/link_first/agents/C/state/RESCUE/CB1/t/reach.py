"""reach.py OBJ OWN SYM... : is SYM (a copy in OBJ) reached from the row's own function OWN, from any class table or from data in OBJ? Prints every caller chain upwards; graph = relocations of OBJ, section by section"""
import sys,struct
d=open(sys.argv[1],'rb').read(); own=sys.argv[2]
n,so,ns=struct.unpack_from('<H',d,2)[0],*struct.unpack_from('<II',d,8); st=so+18*ns
def nm(b): return d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin-1') if b[:4]==b'\0\0\0\0' else b.rstrip(b'\0').decode('latin-1')
sy={};own_=[];sec={};i=0
while i<ns:
    e=d[so+18*i:so+18*i+18]; v,s,t,c,a=struct.unpack('<IhHBB',e[8:]); sy[i]=nm(e[:8])
    if s>0 and not sy[i].startswith('.'): sec.setdefault(s,[]).append(sy[i])
    if c==105 and a: sy[i]=sy[i]; weak=struct.unpack_from('<I',d,so+18*(i+1))[0]; sec.setdefault(('w',sy[i]),[]).append(weak)
    i+=1+a
G={}
for k in range(n):
    h=d[20+40*k:60+40*k]; name=h[:8].rstrip(b'\0').decode(); pr,nr=struct.unpack_from('<I',h,24)[0],struct.unpack_from('<H',h,32)[0]
    if name.startswith(('.debug','.drectve')): continue
    fl=struct.unpack_from('<I',h,36)[0]
    for o in sec.get(k+1,[]) or ['section %s'%name]: G.setdefault(o,(not fl&0x20,set()))[1].update(sy[struct.unpack_from('<I',d,pr+10*q+4)[0]] for q in range(nr))
for w in [x for x in sec if isinstance(x,tuple)]: G.setdefault(w[1],(False,set()))[1].update(sy[x] for x in sec[w])
up={}
for a,(dat,t) in G.items():
    for b in t: up.setdefault(b,set()).add(a)
for s in sys.argv[3:]:
    seen={s:None}; q=[s]; hit=[]
    while q:
        x=q.pop(0)
        if x!=s and (x==own or (x in G and G[x][0])) or x==own: hit.append(x)
        for u in up.get(x,()):
            if u not in seen: seen[u]=x; q.append(u)
    print('REACHED' if hit else 'unused',s); 
    for x in seen:
        if x!=s: print('   ',x,'->',seen[x])
