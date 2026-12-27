"""slotn.py: slots.py's tables with the names of the landed rows (census line 1): only slots whose home has no row, no virtual name or another class's name"""
import os,sys,re,io,contextlib
sys.path.insert(0,os.environ['L']+'/v12/tb')
import slots as Z
CC=os.environ['CENSUS_CACHE']; C=Z.lib.cat(); own={}
for e in os.scandir(CC):
    a=e.name[:8]; m=e.stat().st_mtime
    if a in C and (a not in own or own[a][0]<m): own[a]=(m,e.path)
def leaf(a):
    if a not in own: return None
    q=open(own[a][1],errors='replace').readline().rstrip('\n').split('\t'); return q[-1]
if __name__=='__main__':
    D=Z.D; tot=0; allb=set()
    for l in open(D+'who.txt'):
        m=re.match(r'([0-9a-f]{8}) (\S+)',l)
        if not m: continue
        t=int(m[1],16); c=m[2].split('|')[-1]; k=c[4:].split('@@')[0]; b=Z.bases(t); s=Z.slots(t); bt=None
        for x in b[1:]:
            if x[2]==0 and Z.cls.get(x[0],{}).get(0): bt=Z.slots(Z.cls[x[0]][0]); break
        r=[]; nd=0
        for i,v in enumerate(s):
            if v==0xbfea08: continue
            if bt and i<len(bt) and bt[i]==v: continue
            nd+=1; a='%08x'%v; n=leaf(a)
            good=n and (n.startswith(('??_G'+k+'@@','??_E'+k+'@@')) or re.match(r'\?+\w+@'+re.escape(k)+r'@@[UME]',n))
            if not good: r.append((i,a,n,'norow' if a not in C else '')); 
        print('%s %s  own slots %d, homes to look at %d%s'%(m[1],k,nd,len(r),'' if len(r)<60 else ' (many)'))
        for x in r[:14]: print('     %3d %s %s %s'%(x[0],x[1],(x[2] or '-')[:140],x[3]))
        allb|={x[1] for x in r}
    print('homes',len(allb))
