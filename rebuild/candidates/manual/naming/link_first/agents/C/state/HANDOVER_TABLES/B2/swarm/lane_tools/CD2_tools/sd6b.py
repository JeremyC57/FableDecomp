"""sd6b.py KIT...: gate step 6b itself (kit/strongdef_check.py) on the trial objects qk/KIT/c/ROW.n.obj, with HEAD's objects of the rows and the copies outside the kit; prints the lines that matter, whole text in r/KIT.6b.txt"""
import os,re,sys,glob,subprocess,shutil,hashlib
S='SCRATCH/'; L=S+'lanes/CD2/'; W=S+'wt_cd2'; os.chdir(W); LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
HO='homeobj_'+subprocess.run(['git','rev-parse','--short=10','HEAD'],capture_output=True,text=True,check=True).stdout.strip(); os.makedirs(L+HO,exist_ok=True)
def head(a):
    src='rebuild/src/compiled/'+ent[a]['Source']; o=L+f'{HO}/{a}.obj'
    if not os.path.exists(o):
        fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
        subprocess.run(['timeout','90','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py',src,o]+fl,capture_output=True)
    return o
for K in sys.argv[1:]:
    X=L+f'tt/sd6b_{K}'; shutil.rmtree(X,ignore_errors=True); os.makedirs(X+'/own_head'); os.makedirs(X+'/kit'); D=L+f'in/{K}/'
    names=dict(l.strip().split('=',1) for l in open(D+'names.txt') if '=' in l) if os.path.exists(D+'names.txt') else {}
    HS={l.split('\t')[0] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')}; CH={q[0] for q in (l.rstrip('\n').split('\t') for l in open(D+'HAND.tsv')) if len(q)>3 and q[0]==q[3]}; ns=[]
    rows=[a for a in open(D+'rows.txt').read().split() if os.path.exists(D+f'src/{a}.cpp')]; ss=[]; th=[]; miss=[]; R=[]
    for a in rows:
        t=open(D+f'src/{a}.cpp').read(); m=re.search(r'^// Leaf:\s*(\S+)',t,re.M); n=names.get(a) or (m.group(1) if m else '')
        if n and '@' in n and a not in HS and a not in CH: ns.append(a)     # the kit builder writes a self line only for a name that is new; a row without a line at HEAD whose name stays gets none
        elif n and '@' in n: ss.append(f'{a}\t{n}\tRELOCATION_MATCH\t{n}')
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
    T=r.stdout+r.stderr; open(L+f'r/{K}.6b.txt','w').write(T)
    oc=X+'/OUTSIDE_COPIES.txt'
    if os.path.exists(oc): shutil.copy(oc,L+f'r/{K}.6bout.txt')
    print('==',K,len(R),'objects, rc',r.returncode,'missing',' '.join(miss)); print('\n'.join(l[:260] for l in T.splitlines() if re.search(r'CLASH|DIFFERENT|clash|OUTSIDE|Traceback|Error',l))[-6000:])
    F=[l for l in T.splitlines() if re.match(r'(0x[0-9A-Fa-f]{8}|CLASH|DIFF)',l)]; n=sum(int(x) for x in re.findall(r'(\d+) clashes',T))     # every line of the log that names a row, whatever the selection of the copy
    if ns: print('no self line now and none in the kit (name unchanged):',*ns)
    print('6B VERDICT',K,'PASS' if r.returncode==0 and not F and not n and not miss else 'STOP',f'rc {r.returncode}, {n} clashes, {len(F)} lines'); print('\n'.join(l[:400] for l in F))
    shutil.rmtree(X,ignore_errors=True)
print('SD6BDONE')
