import sys,re,struct
S='SCRATCH'; L=S+'/lanes/CB3/'; sys.path.insert(0,L+'in/C_NEWROWS_1/control'); import fill_bytes as F
for r in open(L+'ne1/rows0.txt').read().split():
    t=open(L+'ne1/src/%s.cpp'%r).read(); lf=re.search(r'^// Leaf: *(\S+)',t,re.M)[1]; d,sec,sy=F.read(L+'ne1/obj/n/%s.obj'%r); h=sec[[x[2] for x in sy.values() if x[0]==lf and x[2]>0][0]-1]; n=h[3]
    m=re.search(r'^// Retail:.*',t,re.M)
    if not m: print(r,n,'NO RETAIL LINE'); continue
    b=re.findall(r'(\d+) bytes',m[0]); 
    if r.upper() not in m[0].upper(): print(r,'ADDRESS?',m[0][:150])
    if b and int(b[0])!=n: print(r,n,m[0][:170])
    for w in ('donor','landed as','stand-in','unchanged','Unchanged','GetSomething','Virtual','Unproven','landed'):
        for l in t.split('\n'):
            if l.startswith('//') and w in l: print('   ',r,w,'|',l[:200])
