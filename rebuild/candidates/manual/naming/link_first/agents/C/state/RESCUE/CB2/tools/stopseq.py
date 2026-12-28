# stopseq.py COPYNAME KIT : stops my own sequence (bash .../lanes/CB2/tmp/run/COPYNAME KIT ...) and all its descendants, by id; says what is left
import subprocess,sys,os,signal,time
def tree():
    P=[l.split(None,2) for l in subprocess.run(['ps','-eo','pid=,ppid=,args='],capture_output=True,text=True).stdout.splitlines()]; P=[p for p in P if len(p)==3]
    o=[p[0] for p in P if p[2].startswith('bash ') and 'lanes/CB2/tmp/run/%s %s'%(sys.argv[1],sys.argv[2]) in p[2]]
    for x in o: o+=[p[0] for p in P if p[1]==x and p[0] not in o]
    return o
a=tree(); print('stop',a)
for p in a:
    try: os.kill(int(p),signal.SIGTERM)
    except ProcessLookupError: pass
time.sleep(2); print('left',tree())
