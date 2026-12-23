"""chg.py KDIR : inkit's differing copies, sorted: does the row's HEAD object hold the same copy (as at HEAD), another one (changed) or none (new)?"""
import sys,os,re,subprocess
K=sys.argv[1]; C='w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
for l in open(K+'/pre8.log'):
    m=re.match(r'DIFFERS (\w+) copy of (\w+) (\S+) .* (\?\S+)$',l)
    if not m: continue
    a,h,u,w=m.groups(); H=K+'/h/%s.obj'%a; nm=subprocess.run(['llvm-nm','--defined-only',H],capture_output=True,text=True).stdout
    full=next((x.split()[-1] for x in subprocess.run(['llvm-nm','--defined-only',K+'/n/%s.obj'%a],capture_output=True,text=True).stdout.split('\n') if x and x.split()[-1].startswith(w)),w)
    if full not in nm.split(): st='NEW'
    else: st='AS_HEAD' if 'IDENTICAL' in subprocess.run(['python3',C,full,K+'/n/%s.obj'%a,H,'--norm-anon'],capture_output=True,text=True).stdout else 'CHANGED'
    d=re.sub(r'\s+',' ',subprocess.run(['python3',C,full,K+'/n/%s.obj'%a,K+'/n/%s.obj'%h,'--norm-anon'],capture_output=True,text=True).stdout)[:0]
    print(st,a,h,u,re.search(r'size \S+ \S+',l)[0] if 'size' in l else '',w[:70],d)
