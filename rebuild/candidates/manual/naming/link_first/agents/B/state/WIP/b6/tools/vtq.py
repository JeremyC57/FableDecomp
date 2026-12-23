"""vtq.py [--md] ADDR... : blocks for VT_QUESTION.md from w2/try/ADDR/ADDR.obj (env3): each class table of the object, where it is stored, slot by slot against the exe"""
import sys,os,struct
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
W=os.environ['W']; S={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
B={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t'); 
    if len(q)>1: B.setdefault(q[1].strip().lower().replace('0x',''),set()).add(q[0])
d=lambda a:struct.unpack('<I',bytes(pk_all.rd(a,4)))[0]
MD='--md' in sys.argv; eq=lambda n,h:n==S.get(h) or n in B.get(h,()) or n.replace('??_E','??_G',1)==S.get(h) or n.replace('??_E','??_G',1) in B.get(h,())
for a in [x for x in sys.argv[1:] if x!='--md']:
    p=f'/opt/fable_lane/p9_b6/w2/try/{a}/{a}.obj'; syms,secs,raw,rel=pk_all.coff(p); fs=pk_all.functions(syms,secs)
    tabs={s['name']:s for s in syms.values() if s['name'].startswith('??_7') and s['sec']>0}
    row=int(a,16); lf=None; lab=[l for l in open(f'/opt/fable_lane/p9_b6/w2/try/{a}/out')]
    self_=S.get(a)
    for t,s in tabs.items():
        st=[]; ra=None
        for f,(sec,b,e,c) in fs.items():
            for off,n,ty in rel(sec):
                if n==t and b<=off<e:
                    st.append((f,off-b))
                    if f==self_: v=pk_all.rd(row+off-b,4); bl=raw(sec)[off:off+4]; ra=struct.unpack('<I',bytes(v))[0]-struct.unpack('<I',bl)[0]
        nb=[x for x in B if t in B[x]]
        print(f'\n## {a} {t}\nretail address from the row: {ra and "%08x"%ra}; bindings {nb}\nstored by: '+'; '.join(f'{f[:90]} +0x{o:x}' for f,o in st))
        at=ra or (int(nb[0],16) if nb else None)
        rr=[(o-s['val'],n) for o,n,ty in rel(s['sec']) if o>=s['val']]
        if at:
            for o,n in rr:
                r=d(at+o); h='%08x'%r; nm=S.get(h) or '/'.join(sorted(B.get(h,())))[:160]; print(f'{o//4} {h} | {n[:110]} | {nm[:140]} | {"equal" if eq(n,h) else "no"}')
            print('next dword %08x'%d(at+4*len(rr)))
        else: print([n for o,n in rr])
