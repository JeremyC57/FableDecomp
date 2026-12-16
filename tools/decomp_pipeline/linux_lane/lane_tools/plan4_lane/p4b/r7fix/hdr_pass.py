# hdr_pass.py OUTDIR : run respell_batch's --headers includer reading (header_includers, preprocess only) on the worktree's changed headers
import os, sys, subprocess
sys.path.insert(0, os.path.join(os.getcwd(), 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'))
import respell_batch as RB
W = sys.argv[1]; os.makedirs(W, exist_ok=True)
hdrs = [l[3:] for l in subprocess.run(['git','status','--porcelain','--','rebuild/include'],capture_output=True,text=True).stdout.splitlines() if l[:2].strip()=='M']
print('headers', hdrs)
d = RB.header_includers(W, hdrs)
open(os.path.join(W,'differ.txt'),'w').write('\n'.join(sorted(d))+'\n')
