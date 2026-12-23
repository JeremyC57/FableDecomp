"""usedbytes.py ADDR.. : usedchg.py, byte for byte: every differing copy that the new object (k10/f) holds is compared with the copy of the same name in HEAD's object (k10/g/<a>_h): bytes and relocations (offset, type, name).
NEW = HEAD's object has none, CHANGED = other bytes or relocations. Used copies count as STOP, unused as LOOK."""
import sys,re
B='LANEROOT/p9_b4/'; sys.path.insert(0,B+'w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
NZ=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
def neq(p):
    r={}
    for l in open(p):
        if re.match(r'\s*NEQ\s',l) and 'EQ_AMBIG' not in l: q=l.split(); r[q[-1]]=(q[1] if re.fullmatch('[0-9a-f]{8}',q[1]) else q[2],'leaf=y' in l or 'reach=y' in l)
    return r
def body(o,n,cache={}):
    if o not in cache: cache[o]=coff(o)
    secs,syms=cache[o]; c=[x for x in syms.values() if x['sec']>0 and NZ(x['name'])==NZ(n)]
    c=c or [x for x in syms.values() if x['sec']>0 and x['name'].startswith(n)]   # one.py cuts long names
    if not c: return None
    s=secs[c[0]['sec']-1]; d=s.get('data'); d=d if d is not None else s.get('raw'); return bytes(d),tuple((a,t,NZ(syms[i]['name'])) for a,i,t in s['rel'])
st=lk=n=0
for a in sys.argv[1:]:
    fo=B+'k10/f/%s/'%a; go=B+'k10/g/%s_h/'%a
    try: N=neq(fo+'out')
    except OSError as e: print(a,'NOT READ',e); st+=1; continue
    n+=1
    for c,(h,u) in sorted(N.items()):
        x=body(fo+a+'.obj',c); y=body(go+a+'.obj',c); assert x,(a,c)
        if y==x: continue
        st+=u; lk+=not u; print('STOP' if u else 'LOOK',a,'copy of',h,'NEW' if y is None else 'CHANGED','bytes %s'%('equal, relocations differ' if y and y[0]==x[0] else '%s v %d'%(len(y[0]) if y else '-',len(x[0]))),c[:130])
print('usedbytes: %d rows, %d STOP, %d LOOK'%(n,st,lk))
