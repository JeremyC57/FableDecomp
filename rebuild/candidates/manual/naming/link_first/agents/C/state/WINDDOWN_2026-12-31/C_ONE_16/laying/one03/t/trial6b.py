"""trial6b.py KIT LST SRCDIR OBJDIR [OLDDIR]: gate step 6b itself (strongdef_check.py) on trial objects, before the build; a symbol a row defined strongly at HEAD and now emits pick-any (or not at all) counts too"""
import os,re,sys,glob,subprocess,shutil
L=os.environ['L']+'/'; S=os.environ['S']+'/'; K,LST,SRC,OBJ=sys.argv[1:5]; OLD=sys.argv[5] if len(sys.argv)>5 else L+'homeobj'
H=sorted(glob.glob(L+'v12/one03/kt/head_*'))[-1]; os.chdir(H); LT=H+'/tools/decomp_pipeline/linux_lane/lane_tools'
if not os.path.exists(LT): LT=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools'
os.environ['FABLE_ROOT']=H; os.makedirs(L+'homeobj',exist_ok=True)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
NEW={}   # rows that HEAD does not have: k/KIT/new6b.tsv (address, source path, own symbol); they have no HEAD object, their name counts as a new self
if os.path.exists(L+f'k/{K}/new6b.tsv'):
    for l in open(L+f'k/{K}/new6b.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)==3 and q[0] not in ent: NEW[q[0]]=q[2]; ent[q[0]]={'Source':q[1]}; print('new row',q[0])
def head(a):
    if a in NEW: return '/none'
    for d in (OLD,L+'homeobj'):
        if os.path.exists(f'{d}/{a}.obj'): return f'{d}/{a}.obj'
    o=L+f'homeobj/{a}.obj'; fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
    subprocess.run(['timeout','170','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'),o]+fl,capture_output=True); return o
X=L+'t6b_'+K; shutil.rmtree(X,ignore_errors=True); os.makedirs(X+'/own_head'); os.makedirs(X+'/kit'); os.makedirs(X+'/sd',exist_ok=True)
SDC=S+'swarm/sdcache/'+os.path.basename(H); os.makedirs(SDC,exist_ok=True)   # (29 Dec) objects of landed rows compiled from this very HEAD tree by an earlier run: same source, headers, flags
for o in os.listdir(SDC):
    if o.endswith('.obj'): os.link(SDC+'/'+o,X+'/sd/'+o)
SD0=set(os.listdir(X+'/sd')); print('sd cache',len(SD0),os.path.basename(H))
ss=[]; th=[]; R=[]
own={}
for l in open(L+f'k/{K}/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=q[2]
own.update(NEW)
for a in open(LST).read().split()+[x for x in NEW if x not in open(LST).read().split()]:
    if not os.path.exists(f'{OBJ}/{a}.obj'): print('no object',a); continue
    t=open(f'{SRC}/{a}.cpp').read() if os.path.exists(f'{SRC}/{a}.cpp') else ''; n=own.get(a)
    if n: ss.append(f'{a}\t{n}\tRELOCATION_MATCH\t{n}')
    c=re.search(r'^\s*#\s*include\s*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t,re.M)
    if c: th.append(f'{a}\t{c.group(1)}')
    d=f'{X}/lv/{a[:2]}/{a[2:4]}/{a}'; os.makedirs(d); shutil.copy(f'{OBJ}/{a}.obj',d+f'/{a}.obj'); h=head(a); R.append(a)
    if os.path.exists(h): shutil.copy(h,X+f'/own_head/{a}.obj')
    elif a not in NEW: print(a,'HEAD does not compile')
open(X+'/kit/SELF_SYMBOLS.tsv','w').write('\n'.join(ss)+'\n'); open(X+'/kit/OPTION_S.tsv','w').write('thin\tparent\n'+'\n'.join(th)+'\n')
open(X+'/kit/FILES.tsv','w').write('staged_path\tsha1\n'+''.join('rebuild/src/compiled/%s\t-\n'%ent[a]['Source'].replace('\\','/') for a in R))
for f in glob.glob(L+f'k/{K}/kitfiles/*'): shutil.copy(f,X+'/kit/')
e=dict(os.environ,PYTHONDONTWRITEBYTECODE='1',GATE_JOBS='1')
e['GIT_DIR']=subprocess.run(['git','-C',os.environ['W'],'rev-parse','--absolute-git-dir'],capture_output=True,text=True).stdout.strip()   # the head tree is a plain folder: strongdef_check.py reads HEAD's self lines with git show, and without them every name counted as new (27 Dec, 0046644c)
r=subprocess.run(['nice','-n','19','python3',LT+'/coordinator/kit/strongdef_check.py',X+'/kit',X]+R,capture_output=True,text=True,env=e); T=r.stdout+r.stderr
for o in os.listdir(X+'/sd'):
    if o.endswith('.obj') and o not in SD0 and os.path.getsize(X+'/sd/'+o)>0 and not os.path.exists(SDC+'/'+o): os.link(X+'/sd/'+o,SDC+'/'+o)
print('sd compiled',len(set(os.listdir(X+'/sd'))-SD0)); open(L+f'{K}.t6b.txt','w').write(T)
print('==',K,len(R),'objects, rc',r.returncode); print('\n'.join(l[:300] for l in T.splitlines() if re.search(r'CLASH|clash|OUTSIDE|Traceback|Error|selection-change',l))[-5000:]); print('T6BDONE')
