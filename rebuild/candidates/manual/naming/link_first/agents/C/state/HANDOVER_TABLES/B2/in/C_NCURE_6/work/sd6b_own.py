"""sd6b.py KIT...: gate step 6b itself (kit/strongdef_check.py) on the trial objects qk/KIT/c/ROW.n.obj, with HEAD's objects of the rows and the copies outside the kit; prints the lines that matter, whole text in r/KIT.6b.txt"""
import os,re,sys,glob,subprocess,shutil,hashlib
S='SCRATCH/'; L=S+'lanes/CB3/'; W=S+'wt_cb3_t'; os.chdir(W); LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
os.makedirs(L+'homeobj3',exist_ok=True)
def head(a):
    src='rebuild/src/compiled/'+ent[a]['Source']; o=L+f'homeobj3/{a}.obj'
    if not os.path.exists(o):
        fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
        subprocess.run(['timeout','90','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py',src,o]+fl,capture_output=True)
    return o
for K in sys.argv[1:]:
    RENAMED={q[0] for q in (l.split('\t') for l in open(L+f'in/{K}/HAND.tsv')) if len(q)>3 and q[0]==q[3].strip()}   # the kit's SELF_SYMBOLS.tsv holds only the rows whose own name changes
    X=L+f'tt/sd6bo_{K}'; shutil.rmtree(X,ignore_errors=True); os.makedirs(X+'/own_head'); os.makedirs(X+'/kit'); D=L+f'in/{K}/'
    names=dict(l.strip().split('=',1) for l in open(D+'names.txt') if '=' in l) if os.path.exists(D+'names.txt') else {}
    rows=[a for a in open(D+'rows.txt').read().split() if os.path.exists(D+f'src/{a}.cpp')]; ss=[]; th=[]; miss=[]; R=[]
    for a in rows:
        t=open(D+f'src/{a}.cpp').read(); m=re.search(r'^// Leaf:\s*(\S+)',t,re.M); n=names.get(a) or (m.group(1) if m else '')
        if n and '@' in n and a in RENAMED: ss.append(f'{a}\t{n}\tRELOCATION_MATCH\t{n}')
        c=re.search(r'^\s*#\s*include\s*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t,re.M)
        if c: th.append(f'{a}\t{c.group(1)}')
        o=L+f'qk/{K}/c/{a}.n.obj'
        if not os.path.exists(o): miss.append(a); continue
        d=f'{X}/lv/{a[:2]}/{a[2:4]}/{a}'; os.makedirs(d); shutil.copy(o,d+f'/{a}.obj'); h=head(a); R.append(a)
        if os.path.exists(h): shutil.copy(h,X+f'/own_head/{a}.obj')
        else: print(K,a,'HEAD does not compile')
    open(X+'/kit/SELF_SYMBOLS.tsv','w').write('\n'.join(ss)+'\n'); open(X+'/kit/OPTION_S.tsv','w').write('thin\tparent\n'+'\n'.join(th)+'\n')
    open(X+'/kit/FILES.tsv','w').write('staged_path\tsha1\n'+''.join('rebuild/src/compiled/%s\t-\n'%ent[a]['Source'].replace('\\','/') for a in rows if a in ent))
    for f in ('HOME_CHANGE.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv','T3_ADD.tsv'):
        if os.path.exists(D+f): shutil.copy(D+f,X+'/kit/')
    e=dict(os.environ,CENSUS_CACHE=S+'census/cache',PYTHONDONTWRITEBYTECODE='1',GATE_JOBS='1')
    r=subprocess.run(['nice','-n','19','python3',LT+'/coordinator/kit/strongdef_check.py',X+'/kit',X]+R,capture_output=True,text=True,env=e)
    T=r.stdout+r.stderr; open(L+f'r/{K}.own6b.txt','w').write(T)
    for g in glob.glob(X+'/**/STRONGDEF.txt',recursive=True): shutil.copy(g,L+f'r/{K}.ownSTRONGDEF.txt')   # the tool's own full list, kept
    oc=X+'/OUTSIDE_COPIES.txt'
    if os.path.exists(oc): shutil.copy(oc,L+f'r/{K}.own6bout.txt')
    print('==',K,len(R),'objects, rc',r.returncode,'missing',' '.join(miss)); print('\n'.join(l[:260] for l in T.splitlines() if re.search(r'CLASH|DIFFERENT|clash|OUTSIDE|Traceback|Error',l))[-6000:])
    shutil.rmtree(X,ignore_errors=True)
print('SD6BDONE')
