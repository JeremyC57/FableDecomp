# every object: external functions it defines under another row's own symbol, compared with Fable.exe at that row's address
# use: python3 -I foreign_bodies.py OBJECT_FOLDER NAMES.tsv Fable.exe OUT.tsv PART/PARTS   (NAMES.tsv: naming_status.py; objects named ADDRESS.obj). A report, no gate.
import sys,struct,os,csv,collections
objd,names,exe,out,seg=sys.argv[1:6]; sh,ns=map(int,seg.split('/'))
x=open(exe,'rb').read(); pe=struct.unpack_from('<I',x,0x3c)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<IIII',x,o+40*j+8) for j in range(k)]
def off(a):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+vs: return a-0x400000-va+rp
self=collections.defaultdict(set)
for r in csv.DictReader(open(names),delimiter='\t'):
    if '00401000'<=r['address']<'01220000' and r['symbol']: self[r['symbol']].add(r['address'])
F=sorted(f for f in os.listdir(objd) if f.endswith('.obj'))
g=open(out,'w')
for f in F[sh::ns]:
    a0=f[:8]; d=open(objd+'/'+f,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; ps,nq=struct.unpack_from('<II',d,8); st=ps+18*nq
    H=20+struct.unpack_from('<H',d,16)[0]; syms=[]; i=0; sel={}
    while i<nq:
        e=ps+18*i; v,sec,ty,cl,na=struct.unpack_from('<IhHBB',d,e+8)
        if cl==3 and v==0 and na and sec>0 and sec not in sel: sel[sec]=d[e+18+14]
        if cl==2 and sec>0:
            r=d[e:e+8]
            if r[:4]==b'\0\0\0\0': q=st+struct.unpack_from('<I',r,4)[0]; s=d[q:d.index(b'\0',q)].decode('latin1')
            else: s=r.rstrip(b'\0').decode('latin1')
            syms.append((sec,v,s,i))
        i+=1+na
    todo=[(sec,v,s,i) for sec,v,s,i in syms if s in self and a0 not in self[s]]
    if not todo: continue
    refs=None
    for sec,v,s,ix in todo:
        h=H+40*(sec-1); sz,raw,rel=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]; ch=struct.unpack_from('<I',d,h+36)[0]
        if not ch&0x20: continue
        end=min([w for q,w,_,_ in syms if q==sec and w>v] or [sz]); b=d[raw+v:raw+end]; m=set()
        for j in range(nr):
            p=struct.unpack_from('<I',d,rel+10*j)[0]
            if v<=p<end: m.update(range(p-v,p-v+4))
        L=len(b.rstrip(b'\x90\xcc')); best=None
        for a in self[s]:
            p=off(int(a,16)); r=x[p:p+len(b)]; w=[z for z in range(L) if z not in m and b[z]!=r[z]]
            if best is None or len(w)<best[1]: best=(a,len(w),w[0] if w else -1)
        if best[1]:
            if refs is None:
                refs=collections.Counter()
                for t in range(n):
                    hh=H+40*t; rl=struct.unpack_from('<I',d,hh+24)[0]; nn=struct.unpack_from('<H',d,hh+32)[0]; nme=d[hh:hh+8]
                    if nme.startswith(b'.debug'): continue
                    for j in range(nn): refs[struct.unpack_from('<I',d,rl+10*j+4)[0]]+=1
            kind='strong' if not ch&0x1000 or sel.get(sec)==1 else 'pick-any'
            g.write('%s\t%s\t%s\t%s\t%d\t%d\t%d\t%d\n'%(a0,best[0],s,kind,L,best[1],best[2],refs[ix]))
print('objects',len(F[sh::ns]))
