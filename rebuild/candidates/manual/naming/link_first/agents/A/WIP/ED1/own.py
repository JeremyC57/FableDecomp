"""own.py OBJ:ADDR... : find in OBJ every function equal to retail at ADDR with the longest body; prints it (for rows without a full leaf name)"""
import subprocess,os,sys
for q in sys.argv[1:]:
    o,a=q.rsplit(':',1); r=[]
    for l in subprocess.run(['llvm-nm','--defined-only',o],capture_output=True,text=True).stdout.splitlines():
        w=l.split()
        if len(w)==3 and w[1]=='T':
            x=subprocess.run([sys.executable,os.environ['KEEP']+'/dcmp.py',o,w[2],a],capture_output=True,text=True).stdout.split('\n')[0]
            if x.endswith('EQUAL'): r.append((int(x.split(' bytes')[0].split()[-1]),x))
    print(a,max(r)[1] if r else 'NOTHING EQUAL')
