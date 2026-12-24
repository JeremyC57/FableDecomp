"""addself.py KEEPFOLDER KIT ADDR SYMBOL [callers,...] : a row that takes a new own name in a calls kit: rows.txt, groups.txt (OWN), the KIT self line; the callee line of the kit gets the new spelling"""
import os,sys
d,kit,a,n=sys.argv[1:5]; K=os.environ['KEEP']+'/'+d+'/'
r=open(K+'rows.txt').read().split()
if a not in r:
    r.append(a); open(K+'rows.txt','w').write('\n'.join(r)+'\n'); open(K+'groups.txt','a').write('%s OWN\n'%a)
L=open(K+kit+'.tsv').read().rstrip('\n').split('\n'); o=[]
for l in L:
    q=l.split('\t')
    if q[0]==a and q[2]=='binder': q[5]=n; l='\t'.join(q)
    if q[0]==a and q[2]=='self': continue
    o.append(l)
o.append('%s\tED1\tself\tself\thand_port\t%s\t%s\t'%(a,n,a)); open(K+kit+'.tsv','w').write('\n'.join(o)+'\n'); print([l for l in o if l.startswith(a)])
