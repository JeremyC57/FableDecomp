"""pkgain.py KIT: copies (used or not) that differ from their home in a trial object of the kit (kt/obj/KIT/ROW.n.obj) and did not at HEAD (ROW.h.obj): respell_batch stops such a row ("NEQ pick-any copy ... is new"). env W, FABLE_EXE. Expected 0"""
import os,sys,subprocess,glob,shutil
L=os.environ['L']; K=sys.argv[1]; D=L+'/v12/kt/obj/'+K; R={}
for v in 'hn':
    T=L+'/pm/pkg_%s_%s'%(K,v); shutil.rmtree(T,ignore_errors=True); os.makedirs(T); rows=[]
    for p in sorted(glob.glob(D+'/*.%s.obj'%v)):
        a=os.path.basename(p)[:8]
        if a.startswith('01'): continue
        os.symlink(p,T+'/%s.obj'%a); rows.append(a)
    open(T+'/lst','w').write('\n'.join(rows)+'\n')
    o=subprocess.run(['python3',L+'/t/usedcopies.py','--all',T,T+'/lst'],capture_output=True,text=True).stdout; open(T+'/out','w').write(o); R[v]={}
    for l in o.splitlines():
        q=l.split('\t')
        if len(q)>5 and 'DIFF' in q[5]: R[v][(q[0],q[1],)]=(q[4],q[-1],q[5][:120])
    shutil.rmtree(T) if False else None
g=[(k,x) for k,x in R['n'].items() if k not in R['h']]
for (r,h),x in sorted(g): print('GAIN',K,r,h,*x)
print('pkgain',K,'rows',len(rows),'differing copies now',len(R['n']),'HEAD',len(R['h']),'gained',len(g))
