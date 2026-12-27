"""headlost.py KIT.. : lines that commits since 24 Dec put into the kit's rows (and headers of inc/) and that the kit's draft (r/KIT/e, inc) does not have although HEAD still has them.
A draft written before such a commit would take the landed change back. Reads wt_cb2_g's git only."""
import subprocess,sys,os,glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; os.chdir(S+'wt_cb2_g')
g=lambda *a: subprocess.run(['git',*a],capture_output=True,text=True,errors='replace').stdout
for K in sys.argv[1:]:
    R=L+'r/%s/'%K; n=0
    J=[(a,(glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)) or [''])[0],R+'e/%s.cpp'%a) for a in open(R+'in.txt').read().split()]
    J+=[(h[len(R+'inc/'):],'rebuild/include/'+h[len(R+'inc/'):],h) for h in glob.glob(R+'inc/*/*.h')]
    for a,f,d in J:
        if not f or not os.path.exists(f) or not os.path.exists(d): continue
        cs=[c for c in g('log','--format=%h %s','--since=2026-12-24','--no-renames','--',f).split('\n') if c and 'NE3_ROW_FAULTS_2' not in c]
        if not cs: continue
        H={x.strip() for x in open(f,errors='replace')}; D={x.strip() for x in open(d,errors='replace')}
        for c in cs:
            p=g('show','--format=',c.split()[0],'--',f); add=[x[1:].strip() for x in p.split('\n') if x.startswith('+') and not x.startswith('+++')]; rem=[x[1:].strip() for x in p.split('\n') if x.startswith('-') and not x.startswith('---')]
            lost=[x for x in add if len(x)>3 and x in H and x not in D]; back=[x for x in rem if len(x)>3 and x not in H and x in D]
            if back or (lost and a.endswith('.h')): n+=1; print(K,a,c[:90],'| lost %d back %d'%(len(lost),len(back)),'|',(back or lost)[0][:110])
    print(K,'files',len(J),'to look at',n)
