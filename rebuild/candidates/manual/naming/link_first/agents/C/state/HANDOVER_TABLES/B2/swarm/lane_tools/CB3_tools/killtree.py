# killtree.py PID TEXT: stops PID and its children (mine only: the command line of PID must hold lanes/CB3 and TEXT)
import subprocess,sys,os,signal
p=int(sys.argv[1]); P={}
for l in subprocess.run(['ps','-eo','pid,ppid,args'],capture_output=True,text=True).stdout.split('\n')[1:]:
    q=l.split(None,2)
    if len(q)==3: P[int(q[0])]=(int(q[1]),q[2])
assert 'lanes/CB3' in P[p][1] and sys.argv[2] in P[p][1],P[p]
T=[p]
for x in T: T+=[k for k,v in P.items() if v[0]==x]
for x in T:
    try: os.kill(x,signal.SIGTERM); print('stopped',x,P[x][1][:90])
    except ProcessLookupError: pass
