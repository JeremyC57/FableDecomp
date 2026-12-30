# run.py: the unchanged strongdef_check.py on the trial objects of C_NCURE_6, in an own tree T of links to TREE with the kit's texts laid in (after lanes/ahead/6b/run.py, whose folder is gone)
import os,re,sys,glob,shutil,subprocess,time
S='SCRATCH'; R='/home/user/FableDecomp'; A=S+'/lanes/CB3/nc6/six8'; T=A+'/T'; K='C_NCURE_6'; t0=time.time()
I=S+'/lanes/CB3/in/'+K; O=S+'/lanes/CB3/nv/vtp/'+K; X=A+'/out'; rd=lambda f:open(f,errors='replace').read()
shutil.rmtree(T,ignore_errors=True); shutil.rmtree(X,ignore_errors=True); os.makedirs(T); os.makedirs(X+'/own_head'); os.makedirs(X+'/kit')
for x in os.listdir(R):
    if x not in('.git','pp_cache','stubinc_equiv'): os.symlink(R+'/'+x,T+'/'+x)
gd=subprocess.run(['git','-C',R,'rev-parse','--absolute-git-dir'],capture_output=True,text=True).stdout.strip(); open(T+'/.git','w').write('gitdir: '+gd+'\n'); os.chdir(T)
ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
def lay(src,p):
    d=T
    for q in os.path.dirname(p).split('/'):
        d+='/'+q
        if os.path.islink(d):
            s=os.path.realpath(d); os.unlink(d); os.mkdir(d)
            for x in os.listdir(s): os.symlink(s+'/'+x,d+'/'+x)
        elif not os.path.isdir(d): os.mkdir(d)
    d=T+'/'+p
    if os.path.lexists(d): os.unlink(d)
    shutil.copyfile(src,d); files.append(p)
files=[]; hs=set()
for f in sorted(os.listdir(I+'/hdr')): lay(I+'/hdr/'+f,'rebuild/include/engine/'+f)
for l in rd('rebuild/oracles/self_symbols.tsv').split('\n'): hs.add(l.split('\t')[0])
CH={q[0] for q in (l.split('\t') for l in rd(I+'/HAND.tsv').split('\n')) if len(q)>3 and q[0]==q[3]}
rows=rd(I+'/rows.txt').split(); ss=[]; th=[]; ns=[]
fl={q[0]:q[3] for q in (l.split('\t') for l in rd(I+'/CATALOG_EDITS.tsv').split('\n')) if len(q)>3 and q[1]=='CompilerFlags'}
for a in rows:
    t=rd(I+'/src/'+a+'.cpp'); m=re.search(r'^// Leaf:\s*(\S+)',t,re.M); n=m[1] if m else ''; lay(I+'/src/'+a+'.cpp','rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'))
    if a in hs or a in CH: ss.append((a,n))
    else: ns.append(a)
    c=re.search(r'^\s*#\s*include\s*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t,re.M)
    if c: th.append(a+'\t'+c[1])
    d=f'{X}/lv/{a[:2]}/{a[2:4]}/{a}'; os.makedirs(d); shutil.copy(O+'/n/'+a+'.obj',d); shutil.copy(O+'/h/'+a+'.obj',X+'/own_head/')
open(X+'/kit/SELF_SYMBOLS.tsv','w').write(''.join(f'{a}\t{n}\tRELOCATION_MATCH\t{n}\n' for a,n in ss)); open(X+'/kit/OPTION_S.tsv','w').write('thin\tparent\n'+''.join(x+'\n' for x in th))
open(X+'/kit/FILES.tsv','w').write('staged_path\tsha1\n'+''.join(p+'\t-\n' for p in files))
for f in ('HOME_CHANGE.tsv','DIFFCOPY_OK.txt'):
    if os.path.exists(I+'/'+f): shutil.copy(I+'/'+f,X+'/kit/')
print('==',K,len(rows),'objects,',len(files),'files laid in; no self line',ns,flush=True)
LT=T+'/tools/decomp_pipeline/linux_lane/lane_tools'
e=dict(os.environ,S=S,W=T,FABLE_ROOT=T,FABLE_REPO=T,GEN4_WT=T,LT=LT,CENSUS_CACHE=S+'/census/cache',ORPHAN_CACHE=S+'/lanes/CB3/d1/orphan_cache',PP_CACHE=A+'/pp_cache',LANDVERIFY_WORK=A+'/lv',PYTHONDONTWRITEBYTECODE='1',GATE_JOBS='1',ORPHAN_JOBS='1'); e.pop('FABLE_HDR_OVERLAY',None)
r=subprocess.run(['nice','-n','19','python3',LT+'/coordinator/kit/strongdef_check.py',X+'/kit',X]+rows,capture_output=True,text=True,errors='replace',env=e)
open(A+'/6b.log','w').write(r.stdout+r.stderr); sd=rd(X+'/STRONGDEF.txt') if os.path.exists(X+'/STRONGDEF.txt') else ''
print('6B',K,'rc',r.returncode,'CLASH lines',sum(l.startswith('CLASH\t') for l in sd.split('\n')) if sd else -1,'%ds'%(time.time()-t0)); print('\n'.join(l[:330] for l in (r.stdout+r.stderr).split('\n')[:12]))
