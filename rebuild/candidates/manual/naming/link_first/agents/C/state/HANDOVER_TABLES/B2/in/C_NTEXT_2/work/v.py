"""v.py ROW: tries the variants of var/ROW.txt (blocks 'NAME\\n<<<\\nold\\n===\\nnew\\n>>>', several pairs a block ended by a line '###') on cure/ROW.cpp"""
import sys,subprocess,re
B='SCRATCH/lanes/CD2/nt2/'; r=sys.argv[1]; t0=open(B+f'cure/{r}.cpp').read()
for blk in open(B+f'var/{r}.txt').read().split('\n###\n'):
    if not blk.strip(): continue
    n=blk.strip().split('\n')[0]; t=t0; bad=0
    for a,b in re.findall(r'<<<\n(.*?)\n===\n(.*?)\n?>>>',blk,re.S):
        if a not in t: bad=1; print(n,'NO PLACE',a[:60])
        t=t.replace(a,b)
    if bad: continue
    open(B+f'src/{r}.cpp','w').write(t)
    x=subprocess.run(['bash','-c',f'. {B}env.sh; python3 all.py {r}'],capture_output=True,text=True).stdout
    fs=subprocess.run(['bash',B+'fs.sh',r],cwd=B,capture_output=True,text=True).stdout.strip(); print(n,fs,'|',x.strip()[:300].replace('\n',' '),flush=True)
open(B+f'src/{r}.cpp','w').write(t0)
