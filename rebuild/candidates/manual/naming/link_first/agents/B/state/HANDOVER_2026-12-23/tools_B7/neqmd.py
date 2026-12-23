# neqmd.py KDIR : [Copies] bullets for the README from neq.txt (differing copies per row: home (bytes), called or not)
import sys,collections
K='LANEROOT/p9_b7/'+sys.argv[1]+'/'; D=collections.OrderedDict(); NEW=[]
for l in open(K+'neq.txt'):
    q=l.split()
    if len(q)<9 or q[1]!='home': continue
    r,h,b,re,st=q[0],q[2],q[4],q[6],q[7]
    if st!='=HEAD': NEW.append(l[:200]); continue
    D.setdefault(r,([],[]))[0 if re=='reach=y' else 1].append('0x%s (%s)'%(h.upper(),b))
for r,(u,n) in D.items(): print('- 0x%s%s%s'%(r.upper(),': called '+', '.join(u) if u else '',('; ' if u else ': ')+'not called '+', '.join(n) if n else ''))
print('NEW',NEW,file=sys.stderr)
