"""slotself.py KIT.. : every slot of every class table in the kit's objects (r/KIT/cmp/*.new.obj) against the name of the HOME of the function that Fable.exe has there.
vtgate2.py accepts a slot name when ANY landed row binds it to the address; the home itself may still have another name (main, 2026-12-26, slot 28 of 0x012A0B14).
Home name: r/KIT/new_names.tsv for kits that are not landed, else self_symbols.tsv, else the full `// Leaf:` of the row. Lines: OTHER (home has another name), NOROW (no row),
NONAME (row without a full name). Reads wt_coord (HEAD) only. env FABLE_EXE."""
import sys,os,re,struct,glob,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=os.environ.get('SLOT_TREE',S+'wt_coord')
os.environ['W']=W; a0=sys.argv; sys.argv=[a0[0]]
import io,contextlib
src=open(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py').read(); src=src[:src.index('\nbad=0\nfor o in sys.argv[1:]')]
g={'__name__':'vt'}; sys.path.insert(0,W+'/tools/decomp_pipeline'); exec(compile(src,'vtgate2','exec'),g); RI=g['RI']
SELF={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SELF[q[0].lower()]=q[1]
FILE={}
for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: FILE[m[1]]=f
def leaf(a):
    f=FILE.get(a)
    if not f: return None
    m=re.search(r'(?m)^// Leaf:\s*(\?\S+)',open(f,errors='replace').read()); return m[1] if m else ''
N=lambda s: g['AN'](s or '').replace('??_E','??_G',1)
for K in a0[1:]:
    if not os.path.exists(L+'r/%s/new_names.tsv'%K): print('SLOTSELF',K,'STOP no new_names.tsv: tools/newnames.py writes it'); continue   # main, 2026-12-27: a missing input never passes
    NEW={}
    for l in open(L+'r/%s/new_names.tsv'%K) if os.path.exists(L+'r/%s/new_names.tsv'%K) else ():
        q=l.rstrip('\n').split('\t')
        if len(q)>1: NEW[q[0]]=q[1]
    KB={}
    for f in (S+'codex_review/kits/%s/RENAME.tsv'%K,):
        for l in open(f,errors='replace') if os.path.exists(f) else ():
            q=l.rstrip('\n').split('\t'); m=re.search(r'0x([0-9A-Fa-f]{8})',q[-1])
            if len(q)>2 and q[1].startswith('??_7') and m: KB[q[1]]=int(m[1],16)
    out=collections.defaultdict(set); T=set(); ns=0
    for o in sorted(glob.glob(L+'r/%s/cmp/*.new.obj'%K)) or sorted(glob.glob(L+'r/%s/e/*.obj'%K)):
        r=os.path.basename(o)[:8]
        if r not in open(L+'r/%s/in.txt'%K).read(): continue
        secs,syms=RI.coff_read(o); by={v['name']:v for v in syms.values() if v['sec']>0}
        for vs,v in by.items():
            if not vs.startswith('??_7') or '@@6B' not in vs: continue
            si=vs.endswith('@@6B@'); mg=vs[4:-3] if si else vs[4:vs.rindex('@@6B')+2]; rv=g['retail_vft'](mg) if si else []
            if not rv:
                x=g['bound_table'](vs,mg)[0]; rv=[x] if x else []
            if len(rv)!=1 and vs in KB: rv=[KB[vs]]   # 2026-12-27: a table that HEAD does not bind yet: the address from the kit's RENAME.tsv (C_PSCTAB_1 0129f38c stayed unread)
            if len(rv)!=1: out[('TABLE?',vs,0,'%s'%rv,'')].add(r); continue
            sec=secs[v['sec']-1]; T.add(rv[0])
            for k in range((len(sec['data'])-v['value'])//4):
                j=sec['relocs'].get(v['value']+4*k); s=syms[j]['name'] if j is not None else None; a='%08x'%g['u32'](rv[0]+4*k)[0]; ns+=1
                h=NEW.get(a) or SELF.get(a); 
                if not h:
                    h=leaf(a); 
                    if h is None: out[('NOROW','%08x'%rv[0],k,a,s)].add(r); continue
                    if h=='': out[('NONAME','%08x'%rv[0],k,a,s)].add(r); continue
                if N(s)!=N(h): out[('OTHER','%08x'%rv[0],k,a,'%s  HOME %s'%(s,h))].add(r)
    c=collections.Counter(k[0] for k in out); ad=sorted({k[3] for k in out if k[0]=='OTHER'})
    print('SLOTSELF',K,'tables',len(T),'slots read',ns,'OTHER',c['OTHER'],'(functions %d)'%len(ad),'NOROW',len({k[3] for k in out if k[0]=='NOROW'}),'NONAME',len({k[3] for k in out if k[0]=='NONAME'}),'TABLE?',c['TABLE?'])
    seen=set()
    for k,v in sorted(out.items(),key=lambda x:(x[0][0],x[0][3],x[0][1])):
        print(k[0],k[1],'slot',k[2],k[3],k[4],'| rows',' '.join(sorted(v)[:4]),len(v))
