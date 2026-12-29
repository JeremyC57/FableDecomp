"""prio.py : main, 2026-12-29. Builds, pre-checks and gates of the two lanes come before preparation: every 5 s their process trees get nice 5 (preparation stays at 19). Changes the priority only, starts and stops nothing.
Ends when the file research/prio.stop exists."""
import os,re,time
S='/tmp/claude-0/s/912842151751/scratchpad'; ROOT=re.compile(r'(CB1/pm/b3|CB1/t/gatet|CB2/bk|CB2/gate|CB2/tools/pre6|CB2/tmp/run/(build2|go|pre6only)\S*|swarm/main/gatefull_4w)\S*\.sh')
def scan():
    P={}
    for d in os.listdir('/proc'):
        if d.isdigit():
            try: st=open('/proc/%s/stat'%d).read().rsplit(')',1)[1].split(); P[int(d)]=(int(st[1]),int(st[16]),open('/proc/%s/cmdline'%d,'rb').read().replace(b'\0',b' ').decode('latin-1'))
            except (OSError,IndexError): pass
    return P
first=True
while not os.path.exists(S+'/research/prio.stop'):
    P=scan(); kids={}
    for p,(pp,_,_) in P.items(): kids.setdefault(pp,[]).append(p)
    todo=[p for p,(_,_,c) in P.items() if re.match(r'(/bin/)?bash (-c )?',c) and ROOT.search(c.split(' ')[1] if len(c.split(' '))>1 else '')]; seen=set(); n=0
    while todo:
        p=todo.pop()
        if p in seen: continue
        seen.add(p); todo+=kids.get(p,[])
        if p in P and P[p][1]>5:
            try: os.setpriority(os.PRIO_PROCESS,p,5); n+=1
            except OSError: pass
    if first: print('trees',len(seen),'raised',n,flush=True); first=False
    time.sleep(5)
