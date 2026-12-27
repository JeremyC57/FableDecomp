"""may.py: open rows: own name, selection at HEAD, record in both PDBs (made/written), MAY list"""
import os,sys,re
sys.path.insert(0,os.environ['L']+'/v12/tb'); D=os.environ['L']+'/v12/tb/'
import slotn as N
L=os.environ['L']+'/'; exec(open(L+'v12/sm/sel.py').read().split('for l in open(M')[0])
may=open(N.Z.H+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read()
REC={}
for l in open(D+'rec2.txt'):
    q=l.split(' ',3)
    if len(q)>3: REC[(q[0],q[2])]=q[3]
for a in open(D+'rows.lst').read().split():
    n=N.leaf(a) or '?'; s=sels(L+'v12/kt/obj/T_TABLES/%s.h.obj'%a); m=re.match(r'\?\?([01])(\w+)@',n); r=''
    if m:
        c=m[2]
        for p in('Ego_r','FableWin'):
            t=REC.get((p,c),''); f=[x.strip() for x in t.split(';') if x.strip().startswith(('~' if m[1]=='1' else '')+c+'(')]
            if m[1]=='0':
                f=[x for x in f if ('(const '+c+' &)' in x)==('@@QAE@ABV0@@Z' in n)]
                if n.endswith('@@QAE@XZ'): f=[x for x in f if c+'()' in x]
            r+=' '+p+':'+','.join(x.rsplit(' ',1)[-1] for x in f)
    print(a,s.get(n),'MAY' if "'%s'"%a in may else '-',n[:120],r)
