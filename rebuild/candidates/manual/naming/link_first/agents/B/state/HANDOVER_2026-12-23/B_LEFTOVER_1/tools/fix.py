import shutil,os
K=os.environ['S']+'/p9_b4/k_lo/'
for f in ('DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv','HOME_CHANGE.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
# the evidence of the 15 unused copies outside the kit: emulator log, link order at the build's base
import subprocess
P=[':'.join(l.split('\t')[:2]) for l in open(K+'DIFFCOPY_REF.tsv').read().split('\n')[1:] if l]; os.makedirs(OUT+'/logs',exist_ok=True)
C=['python3','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py']+P; r=subprocess.run(C,capture_output=True,text=True,cwd=os.environ['S']+'/p9_b4/w2')
assert r.returncode==0 and 'in the wrong order now: 0' in r.stdout,(r.stdout+r.stderr)[-600:]
open(OUT+'/logs/ORDER_LINK.txt','w').write('Each home stands before the object with its differing copy in rebuild/oracles/link_order.txt, so link.exe takes the home (the first pick-any copy).\n\n$ '+' '.join(C)+'\n'+r.stdout+'exit 0\n')
subprocess.run(['python3','ev/log.py'],check=True,cwd=K)
# landed include rows outside the kit: one unit for the link check
p=OUT+'/OPTION_S.tsv'; s=open(p).read().rstrip('\n'); have={l.split('\t')[0] for l in s.split('\n')}
for l in open(os.environ['S']+'/p9_b4/k_lo/OPT_OUT.tsv').read().split('\n'):
    if l and l.split('\t')[0] not in have: s+='\n'+l
open(p,'w').write(s+'\n')
