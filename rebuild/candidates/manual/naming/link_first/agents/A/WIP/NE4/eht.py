"""eht.py KIT HAND FUNCLETS : after a failed build, leafeq --eh for every unwind funclet row with the kit's _work/obj objects, as the builder does it"""
import sys,os,re,glob,subprocess,shutil
K,H,F=sys.argv[1:4]; R='tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/'; O=os.environ['KITS']+'/'+K+'/_work/obj'; X=os.environ['L']+'/eht'; os.makedirs(X,exist_ok=True)
for f in os.listdir(O+'/funclet_kit'): shutil.copy(O+'/funclet_kit/'+f,X)
hand={}
for l in open(H): q=l.rstrip('\n').split('\t'); hand.setdefault(q[0],[]).append(q[1:])
sys.path[:0]=[R[:-4]+'../naming_batch',R,R[:-4]]; lv={}; SF=os.path.dirname(H)+'/LEAFEQ_SITE.tsv'; site=os.path.exists(SF); names={l.split('\t')[0] for l in open(SF)} if site else set()
if site:
    shutil.copy(SF,X); hd='rebuild/oracles/reloc_bindings.tsv'; nt=X+'/new.tsv'; A={q[2]:q[0] for q in ([k]+v for k,z in hand.items() for v in z) if q[3]==q[0]}
    open(nt,'w').write(open(hd,errors='replace').read()+''.join('%s\t%s\n'%(s,a) for s,a in A.items()))
for l in open(X+'/LEAFEQ.tsv'): q=l.split('\t'); lv.setdefault(q[0],(q[1],q[2].strip()))
L=[l for l in open(X+'/LEAFEQ.tsv') if len(l.rstrip('\n').split('\t'))<5 or l.split('\t')[0] not in hand or [l.rstrip('\n').split('\t')[3],l.rstrip('\n').split('\t')[4]] in [h[:2] for h in hand[l.split('\t')[0]]]]; open(X+'/LEAFEQ.tsv','w').writelines(L)
ok=0
for l in open(F):
    f,p=l.split()[:2]
    if not os.path.exists(O+'/%s.new.obj'%f): print(f,'no object'); continue
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%f)[0]).read(); off=re.search(r'\+(0x[0-9a-fA-F]+) of the parent',t)[1]
    sm=open(X+'/m.tsv','w'); sm.write('old\tnew\n'+''.join('%s\t%s\n'%(h[0],h[1]) for h in hand.get(f,[]) if h[:2]!=list(lv.get(p,()))))
    lm=O+'/%s.map'%f
    if os.path.exists(lm): sm.writelines(x for x in open(lm) if x.startswith('$'))
    sm.close(); a,b=lv.get(p,(None,None)) if p in lv else (hand[p][0][0],hand[p][0][1])
    r=subprocess.run(['python3',R+'leafeq.py','--eh','--funclet',off,'--parent',X,p]+(['--site',f,os.environ['FABLE_EXE'],hd,nt] if f in names else [])+[O+'/%s.head.obj'%f,O+'/%s.new.obj'%f,a,b,X+'/m.tsv'],capture_output=True,text=True)
    if r.returncode: print(f,p,(r.stdout+r.stderr).strip().split('\n')[-3:])
    else: ok+=1
print(ok,'ok')
