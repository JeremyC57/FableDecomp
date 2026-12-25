"""mkopen.py KIT FOLDER LATER [EXTRA.tsv]: kitfiles/OPEN_CALLERS.tsv: every landed row outside the kit (and outside the kits of base.lst that name the home right) that binds a renamed home by another name than the new one"""
import sys,os,json,re
L=os.environ['L']; K,F,LAT=sys.argv[1:4]; A=set(open(L+'/v12/%s/all.lst'%F).read().split())|set(l.split('\t')[0] for l in open(L+'/k/%s/model.tsv'%K).read().split('\n')[1:])
new={}; done={}
for l in open(L+'/k/%s/HAND.tsv'%K).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3] and q[1]!=q[2]: new[q[0]]=(q[1],q[2])
for k in open(L+'/k/%s/base.lst'%K).read().split():
    for l in open(L+'/k/%s/HAND.tsv'%k).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3: done[(q[0],q[3])]=q[2]
        if len(q)>1: done.setdefault(('old',q[0],q[1]),q[2])
import subprocess
o=[]
for h in sorted(new):
    r=subprocess.run([sys.executable,L+'/t/binders.py',h],capture_output=True,text=True).stdout
    for l in r.split('\n')[1:]:
        q=l.split()
        if len(q)<2 or q[0] in A: continue
        c,n=q[0],' '.join(q[1:]); n2=done.get((c,h)) or done.get(('old',c,n)) or n
        if n2!=new[h][1]: o.append((c,h,n2,new[h][1],LAT)); print('RETIRED' if n2==new[h][0] else 'open',c,h,n2)
d=L+'/k/%s/kitfiles'%K; os.makedirs(d,exist_ok=True); open(d+'/OPEN_CALLERS.tsv','w').write('caller\thome\tname_bound_now\tnew_name_of_home\tlater_kit\n'+''.join('\t'.join(x)+'\n' for x in o)); print(len(o))
