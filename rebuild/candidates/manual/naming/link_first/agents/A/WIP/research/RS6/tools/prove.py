"""prove.py [--c] [--gdel] [--break]: compiles every edited row (work/new) with the lane's cl and checks it -> work/prove<sfx>.jsonl (resumes)
 own = the row's own function against Fable.exe at the row's address, address fields left out; snap = every function of the object against the
 object of the snapshot, names mapped; names = the wrong names are gone from the undefined names and the landed names are there"""
import sys,os,json,time,struct
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *; import clproof as C; nh=C.nh
EXE=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',EXE,0x3c)[0]; SEC=[struct.unpack_from('<IIII',EXE,pe+24+struct.unpack_from('<H',EXE,pe+20)[0]+40*i+8) for i in range(struct.unpack_from('<H',EXE,pe+6)[0])]
def rd(va,n):
    for vs,v,rs,rp in SEC:
        if v+0x400000<=va<v+0x400000+rs: return EXE[rp+va-0x400000-v:rp+va-0x400000-v+n]
    return b''
def own(fn,va,brk=False):
    """None = equal to retail; else what differs"""
    d,rel,_=fn; r=bytearray(rd(va,len(d)))
    for o,ty,n in rel:
        if ty in(6,20,7): r[o:o+4]=b'\0'*4
    d=bytearray(d)
    if brk and d: d[0]^=1
    while len(d)>1 and d[-1]==0xcc: d.pop()
    if not d: return 'empty'
    k=next((i for i in range(len(d)) if d[i]!=r[i]),None)
    return None if k is None else 'byte %x of %x'%(k,len(d))
if __name__=='__main__':
    CC='--c' in sys.argv; SFX='_c' if CC else ''; G='--gdel' in sys.argv; brk='--break' in sys.argv
    os.environ['FABLE_ROOT']=W; os.environ['WINEPREFIX']=S+'/wine/prefix2'; os.environ['LANDVERIFY_WORK']=ME+'/work/lv'
    if G: J=[(p[0],p[1],json.loads(p[2])) for p in (l.rstrip('\n').split('\t') for l in open(ME+'/work/gdel.tsv')) if in_c(p[0])==CC]
    else:
        db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); T={o['x']:x['target'] for o,x in zip(db,sd)}; slf0=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False)); J=[]
        for l in open(ME+'/work/res%s.jsonl'%SFX):
            r=json.loads(l); 
            if r['ok']: J.append((r['u'],ME+'/work/new%s/%s.cpp'%(SFX,r['u']),{x:(r['self'] if r['self'] and x==slf0.get(r['u']) else T[x]) for x in r['ok']}))
    out=ME+'/work/prove%s%s.jsonl'%('_gdel' if G else '',SFX); done={json.loads(l)['u'] for l in open(out)} if os.path.exists(out) and not brk else set()
    J=[j for j in J if j[0] not in done]
    if '-n' in sys.argv: J=J[:int(sys.argv[sys.argv.index('-n')+1])]
    os.chdir(W); sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
    rows={r[0]:r for r in tsv(LK+'/lp4/rows.tsv')}; D=ME+'/work/cl'; os.makedirs(D,exist_ok=True); slf=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False))
    fo=open('/dev/null' if brk else out,'a'); c=collections.Counter(); t0=time.time()
    for a,f,mp in J:
        R=dict(u=a,map=mp); s=D+'/%s.cpp'%a; o=D+'/%s.obj'%a
        try: open(s,'w',encoding='utf-8').write(V.vc71(open(f,encoding='utf-8').read()))
        except Exception as z: R['cl']=repr(z)[:80]; fo.write(json.dumps(R)+'\n'); continue
        if os.path.exists(o): os.unlink(o)
        V.use_toolset(rows[a][2]); r=V.cl(['/nologo','/c']+rows[a][3].split()+['/Fo'+V.wpath(o),V.wpath(s)],V.env())
        if not os.path.exists(o): R['cl']='; '.join(x for x in r.stdout.splitlines() if 'error' in x)[:200] or 'no object'; c['no object']+=1
        else:
            R['cl']='ok'; fb,ub=C.funcs(o); me=slf.get(a,''); me2=nh(mp.get(me,me))
            R['own']='own name missing' if me2 not in fb else own(fb[me2],int(a,16),brk) or 'equal'
            bad,new,gone=C.compare(LK+'/lp4/obj/%s.obj'%a,o,mp); R['snap']=[x for x in bad if x[:5] in('BYTES','RELOC','gone:') or x.startswith('gone')][:6]; R['new']=[x[4:] for x in bad if x.startswith('new:')][:8]; R['sel']=[x for x in bad if x.startswith('SEL')][:3]; R['newu']=new[:8]
            wrong=[x for x in mp if nh(x) in ub or (nh(x) in fb and x!=me and not nh(x).startswith(('??1','??0')))]; miss=[g for x,g in mp.items() if nh(g) not in ub and nh(g) not in fb]
            R['names']='ok' if not wrong and not miss else 'old still there %s, new missing %s'%(wrong[:2],miss[:2])
            c[(R['own']=='equal',not R['snap'],R['names']=='ok')]+=1
            os.unlink(o)
        os.unlink(s); fo.write(json.dumps(R)+'\n'); fo.flush()
    print(len(J),int(time.time()-t0),'s; (own equal to retail, all functions as before, names right):',c)
