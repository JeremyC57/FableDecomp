import sys,os; X=sys.argv[1]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from sdef import *
P={a.strip():i for i,a in enumerate(open(W+'rebuild/oracles/link_order.txt'))}; old=set()
for f in('strong_lp5.tsv','strong_lp5_after.tsv'):
    for l in open(K7+'used/'+f): q=l.rstrip('\n').split('\t'); old.add((q[0],q[1],q[4]))
R1=set(open(X+'/rows1').read().split()); seen=set()
for l in open(X+'/defs.tsv'):
    a,s,f=l.rstrip('\n').split('\t')
    if a in R1 or (a,f) in seen: continue
    seen.add((a,f))
    for h in homes(a,f):
        if h not in P: print('\t'.join((a,h,'home not in link_order.txt','','','',f[:150],''))); continue
        o=Ob(X+'/on/%s.obj'%a); st,why=compare(o,ah(f) if ah(f) in o.fn else f,h); k=('before' if P[a]<P[h] else 'behind') if a in P else 'row not in link_order.txt'
        new='' if any((a,h,z) in old for z in(st,)) else 'NEW'
        print('\t'.join((a,h,k,st,s,new,f[:150],why[:120])))
