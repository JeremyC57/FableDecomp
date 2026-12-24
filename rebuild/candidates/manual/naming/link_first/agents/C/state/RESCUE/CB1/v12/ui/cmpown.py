"""cmpown.py ADDR...: the row's own function in obj/ADDR.obj against Fable.exe (masked relocations) and vtgate2 result"""
import os,sys,re,subprocess
W=os.environ['W']; D=os.environ['L']+'/v12/ui/'; LC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/'
S={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); S.setdefault(q[0],q[1])
for a in sys.argv[1:]:
    leaf=S.get(a) or re.search(r'// Leaf: (\S+)',open(D+'src/%s.cpp'%a,encoding='latin-1').read())[1]
    if '@' not in leaf or not leaf.endswith(('Z','@')): 
        n=[x.split()[-1] for x in subprocess.run(['objdump','-t',D+'obj/%s.obj'%a],capture_output=True,text=True).stdout.splitlines() if leaf in x]; leaf=n[0] if n else leaf
    r=subprocess.run(['python3','-I',LC+'pk_all/pk_all.py',D+'obj/%s.obj'%a,a,'--leaf='+leaf,'--tsv'],capture_output=True,text=True,cwd=LC); o=[l for l in r.stdout.splitlines() if leaf in l] or r.stdout.splitlines()[-2:] or [r.stderr[-300:]]
    v=subprocess.run(['python3','-I',LC+'coordinator/vtgate2.py',D+'obj/%s.obj'%a],capture_output=True,text=True).stdout.splitlines(); open(D+'obj/%s.vt'%a,'w').write('\n'.join(v))
    print(a,'|',o[0][:150],'|',v[-1] if v else '?',sum(' BAD' in x for x in v)); sys.stdout.flush()
