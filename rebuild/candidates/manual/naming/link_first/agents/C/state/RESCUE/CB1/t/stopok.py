"""stopok.py KIT [DIFFCOPY_OK.txt]: the STOP lines of KIT.step56.log, each put to the gate's own harmless_copy.py `check` (main, 2026-12-27) with the row, home, symbol and
objects compiled now from the kit's present stage in the gate tree (TREE, default wt_cb4_t; it must be clean, and is clean again afterwards).
Prints a line LEFT OUT for each STOP line that the program passes, STILL STOP with the reason for every other; last line `stops N`. ready.sh counts N.
With a second argument the kit is read from a copy that has that file instead (a test of this program)."""
import os,re,shutil,subprocess,sys,tempfile
L=os.environ['L'];S=os.environ['S'];K=sys.argv[1];KD=os.environ['KITS']+'/'+K; T=os.environ.get('TREE') or S+'/wt_cb4_t'
ST=[l.rstrip('\n') for l in open(L+'/%s.step56.log'%K,errors='replace') if 'STOP' in l]
g=lambda *a:subprocess.run(('git','-C',T)+a,capture_output=True,text=True)
def end(left,why=''):
    for l in left: print('STILL STOP',l[:150],'|',why)
    print('stops',len(left)); sys.exit()
if not ST: end([])
if not os.path.exists(KD+'/DIFFCOPY_REF.tsv') or not os.path.exists(KD+'/DIFFCOPY_OK.txt'): end(ST,'no DIFFCOPY files')
for d in os.listdir('/proc'):   # never while a gate or a build works in that tree
    if d.isdigit() and int(d)!=os.getpid():
        try: c=open('/proc/%s/cmdline'%d,'rb').read().replace(b'\0',b' ').decode('utf-8','replace'); w=os.readlink('/proc/%s/cwd'%d)
        except OSError: continue
        if ('land_check.sh' in c or 'build_check' in c or 'precheck' in c) and (w+'/').startswith(os.path.realpath(T)+'/'): end(ST,'a gate runs in %s (process %s)'%(T,d))
if g('status','--porcelain').stdout.strip(): end(ST,'the tree %s is not clean'%T)
X=tempfile.mkdtemp(dir=L+'/v12'); left=[]
try:
    kit=X+'/kit'; os.mkdir(kit)
    for f in os.listdir(KD):
        if f.startswith(('DIFFCOPY','README')): shutil.copy(KD+'/'+f,kit)
    if len(sys.argv)>2: shutil.copy(sys.argv[2],kit+'/DIFFCOPY_OK.txt')
    if g('checkout','-q','--detach','origin/FullDecomp-C').returncode: end(ST,'checkout failed')
    shutil.copytree(KD+'/stage',T,dirs_exist_ok=True)
    LT=T+'/tools/decomp_pipeline/linux_lane/lane_tools'; E=dict(os.environ,W=T,FABLE_ROOT=T,FABLE_REPO=T,GEN4_WT=T); SS={}
    for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'): q=l.split('\t'); SS.setdefault(q[0],q[1])
    ps=open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
    for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
        if 'Address' in kv: C[kv['Address'].lower()]=kv
    def obj(a):
        o=X+'/%s.obj'%a; s=T+'/rebuild/src/compiled/'+C[a]['Source']
        if not os.path.exists(o): subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',s,o]+[f for f in C[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')],env=E,cwd=T,capture_output=True)
        return o,s
    new={}
    for l in open(KD+'/SELF_SYMBOLS.tsv',encoding='utf-8'): q=l.rstrip('\n').split('\t'); new[q[0].lower().replace('0x','')]=q[1]
    for l in ST:
        m=re.match(r'(\w{8}) STOP NEQ NEQ (\w{8}) \S+ pickany .* (\?\S+)$',l)
        if not m: left.append(l); print('STILL STOP',l[:150],'| no copy of a function'); continue
        a,h,s=m.groups(); o,f=obj(a); ho,_=obj(h); t=open(f,encoding='utf-8',errors='replace').read(); lf=new.get(a) or SS.get(a) or (re.search(r'^// Leaf:\s*(\S+)',t,re.M) or [0,'?'])[1]
        p=X+'/pk_%s.tsv'%a; r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf='+lf,'--tsv'],env=E,cwd=T,capture_output=True,text=True); open(p,'w').write(r.stdout)
        r=subprocess.run(['python3','-B',LT+'/coordinator/kit/harmless_copy.py','check',kit,a,h,s,o,p,ho],env=E,cwd=T,capture_output=True,text=True); w=(r.stdout+r.stderr).strip().split('\n')[-1]
        print('LEFT OUT' if r.returncode==0 else 'STILL STOP',w[:260])
        if r.returncode: left.append(l)
finally:
    g('reset','-q'); g('checkout','-q','--','.'); g('clean','-fdq','rebuild','ghidra_out'); shutil.rmtree(X)
print('stops',len(left))
