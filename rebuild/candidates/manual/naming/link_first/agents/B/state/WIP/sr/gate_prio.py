# gate_prio.py : every 10 s, give the running full gate (the land_check.sh tree of whoever holds gate.lock) nice 3; touches nothing else, never lowers or stops a process. Ends after 5 hours.
import os,time
def procs():
    P={}
    for d in os.listdir('/proc'):
        if d.isdigit():
            try:
                s=open(f'/proc/{d}/stat').read(); r=s[s.rindex(')')+2:].split(); P[int(d)]=(int(r[1]),int(r[16]),open(f'/proc/{d}/cmdline').read().replace('\0',' '))
            except (OSError,ValueError): pass
    return P
end=time.time()+5*3600; seen=''
while time.time()<end:
    P=procs(); kids={}
    for p,(pp,_,_c) in P.items(): kids.setdefault(pp,[]).append(p)
    roots=[p for p,(pp,_,c) in P.items() if 'coordinator/kit/land_check.sh' in c and '/gate' in c+P.get(pp,(0,0,''))[2] and c.startswith(('bash','/bin/bash','nice','flock')) and '-c ' not in c]
    todo=list(roots); n=0
    while todo:
        p=todo.pop(); todo+=kids.get(p,[])
        if P.get(p,(0,0,''))[1]>3:
            try: os.setpriority(os.PRIO_PROCESS,p,3); n+=1
            except OSError: pass
    k=','.join(map(str,sorted(roots)))
    if k!=seen: print(time.strftime('%H:%M:%S'),'gate processes',k or '-','raised',n,flush=True); seen=k
    time.sleep(10)
