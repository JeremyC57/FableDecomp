"""clash.py KIT...: gate step 6b early, on the trial objects qk/KIT/c/ROW.n.obj: (1) a pick-any copy in a kit object of a symbol whose home (HEAD's self lines and Leaf lines, or the kit's) is strong and is not in the kit;
(2) a kit row whose own function is strong while an object outside the kit (r/copies census: --out LIST) holds it. Home objects are compiled once from wt_coord into L/homeobj"""
import hashlib,os,re,sys,glob,struct,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB1/clash/'; W=S+'wt_cb1'; LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
os.chdir(os.environ.get('CLW') or W); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/coordinator/kit',LT]; sys.dont_write_bytecode=True
src=open(LT+'/coordinator/kit/strongdef_check.py').read()
from objeq_rename import coff
COMDAT=0x1000; ns={'struct':struct,'coff':coff,'COMDAT':COMDAT}
exec(src[src.index('def selections'):src.index('selfof = {}')],ns); defs=ns['defs']
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
selfof={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>2 and q[1]: selfof.setdefault(q[1],set()).add(q[0].lower())
have=set().union(*selfof.values())
for a,kv in ent.items():
    if a in have: continue
    try: t=open('rebuild/src/compiled/'+kv['Source'],errors='replace').read(6000)
    except (OSError,KeyError): continue
    m=re.search(r'^// Leaf:\s*([?@_]\S+)',t,re.M)
    if m: selfof.setdefault(m.group(1),set()).add(a)
unit=lambda a:(lambda m:m.group(1) if m else a)(re.search(r'^\s*#\s*include\s*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(),re.M)) if a in ent else a
os.makedirs(L+'homeobj',exist_ok=True); memo={}
def hd(a):
    if a not in memo:
        o=L+'homeobj/%s.%s.obj'%(a,hashlib.sha1(open('rebuild/src/compiled/'+ent[a]['Source'],'rb').read()).hexdigest()[:8] if a in ent else 'x')
        if not os.path.exists(o) and a in ent:
            fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
            subprocess.run(['timeout','90','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o,'-Irebuild/include']+fl,capture_output=True,env=dict(os.environ,FABLE_ROOT=os.getcwd(),FABLE_REPO=os.getcwd()))
        memo[a]=defs(o) if os.path.exists(o) else None
    return memo[a]
for K in sys.argv[1:]:
    rows={os.path.basename(f)[:8] for f in glob.glob(L+f'in/{K}/src/*.cpp')}; new={}
    for a in rows:
        m=re.search(r'^// Leaf:\s*(\S+)',open(L+f'in/{K}/src/{a}.cpp').read(),re.M)
        if m: new[m.group(1)]=a
    for l in open(L+f'in/{K}/names.txt') if os.path.exists(L+f'in/{K}/names.txt') else []:
        if '=' in l: x=l.strip().split('=',1); new[x[1]]=x[0]
    out={}; n=0
    for a in sorted(rows):
        o=L+f'qk/{K}/c/{a}.n.obj'
        if not os.path.exists(o): print(K,a,'no object'); continue
        n+=1; h=o.replace('.n.obj','.h.obj'); H=defs(h) if os.path.exists(h) else {}
        for s,k in defs(o).items():
            if s in new and new[s] in rows: continue
            for x in selfof.get(s,()):
                if x==a or x in rows or unit(x) in rows: continue
                d=hd(unit(x)); 
                if d is None: out.setdefault((s,x,'home does not compile'),[]).append(a); continue
                y=d.get(s)
                if y is None or (k=='pickany' and y=='pickany'): continue
                out.setdefault((s,x,'%s copy v %s home%s'%(k,y,' (HEAD had it: %s)'%H[s] if s in H else '')),[]).append(a)
    print('==',K,n,'objects,',len(out),'pairs')
    for (s,x,w),r in sorted(out.items()): print('  ',x,s[:110],'|',w,'|',' '.join(r))
