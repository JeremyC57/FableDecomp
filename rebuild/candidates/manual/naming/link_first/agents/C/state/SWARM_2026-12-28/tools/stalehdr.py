# for each prepared kit: lines of HEAD's header that the kit's header diff takes away (removed lines), and diffs whose context no longer fits HEAD
import sys,os,subprocess,glob
S=sys.argv[1]; W=S+'/wt_coord'
for k in sorted(os.listdir(S+'/swarm/hdr')):
    d=S+'/swarm/hdr/'+k
    if not os.path.isdir(d): continue
    bad=[]
    for f in sorted(glob.glob(d+'/*.diff')):
        r=subprocess.run(['git','apply','--check',f],cwd=W,capture_output=True,text=True)
        if r.returncode: bad.append(os.path.basename(f)[:-5])
    if bad: print(k,len(bad),' '.join(bad))
