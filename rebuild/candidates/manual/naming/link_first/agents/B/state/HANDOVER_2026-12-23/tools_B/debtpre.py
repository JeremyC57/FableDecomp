"""debtpre.py KITFOLDER [NEWDIR HEADDIR] : gate step 5's "debt changed" before a build: copies whose bytes differ between HEAD's object and the new one and that
pk_all grades NEQ in the new one (such a copy must stay HEAD's or equal its home). Source your env first: W = your clone (only read), LT = its lane_tools, FABLE_EXE.
KITFOLDER needs HAND.tsv (owner old new target; the row's own line, owner = target, gives its name), thin/<addr>.cpp (which rows) and the objects:
new NEWDIR/<addr>.obj, HEAD's HEADDIR/<addr>.obj; default KITFOLDER/n and KITFOLDER/h. After a build: out/_work/obj/<addr>.new.obj and .head.obj are found by themselves.
Last line: "... of them differ from retail" must be 0; "no object" means the row was not checked."""
import sys,os,re,subprocess
KF=os.path.realpath(sys.argv[1]); ND,HD=[os.path.realpath(x) for x in sys.argv[2:4]] if len(sys.argv)>3 else (KF+'/n',KF+'/h'); k=os.path.basename(KF)
LT=os.environ['LT']; W=os.environ['W']; K=os.path.join(W,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'); LT=os.path.join(W,'tools/decomp_pipeline/linux_lane/lane_tools'); os.chdir(W)
def names(o): return {l.split()[-1] for l in subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout.split('\n') if re.search(r' [TtRrDdWwVv] ',l)}
N2O={}; LEAF={}
for l in open(KF+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3:
        N2O.setdefault(q[2],set()).add(q[1])
        if q[0]==q[3]: LEAF[q[0]]=q[2]
bad=n_=0
for f in sorted(os.listdir(KF+'/thin')):
    a=f[:8]; n,h=f'{ND}/{a}.obj',f'{HD}/{a}.obj'; o=f'{KF}/out/_work/obj/{a}'
    if not os.path.exists(n) and os.path.exists(o+'.new.obj'): n,h=o+'.new.obj',o+'.head.obj'
    if not (os.path.exists(n) and os.path.exists(h)): print(a,'no object'); bad+=1; continue
    H=names(h); C=[]
    for x in sorted(names(n)):
        if x==LEAF.get(a) or '@' not in x and '?' not in x: continue
        c=[y for y in [x]+sorted(N2O.get(x,())) if y in H]
        if not c: continue
        r=subprocess.run(['python3',K,x,h,n],capture_output=True,text=True).stdout.split('\n') if c[0]==x else ['bytes DIFF']
        if any(re.match(r'(size|bytes)\b.*DIFF',z) for z in r): C.append(x)
    n_+=len(C)
    if not C: continue
    t=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',n,a,'--leaf='+LEAF.get(a,''),'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.split('\n')
    for l in t:
        q=l.split('\t')
        if q[0] in('NEQ','NEQ_AMBIG') and q[-1] in C: print(a,'CHANGED',l[:260]); bad+=1
print(k,n_,'copies with other bytes than at HEAD,',bad,'of them differ from retail')
