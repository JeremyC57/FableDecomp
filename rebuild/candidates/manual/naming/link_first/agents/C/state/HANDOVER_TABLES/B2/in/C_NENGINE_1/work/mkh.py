# mkh.py: ne1/HAND.tsv = own names that the kit changes
import re,os
X='SCRATCH/lanes/CB3/ne1/'
f=lambda p:(re.search(r'^// Leaf: *(\S+)',open(p,errors='replace').read(),re.M) or [0,'-'])[1]
o=['owner\told\tnew\ttarget']
for r in open(X+'rows0.txt').read().split():
    a,b=f(X+'head/%s.cpp'%r),f(X+'src/%s.cpp'%r)
    if b!='-':o.append('\t'.join((r,a,b,r)))
L=o[1:];R=open(X+'rows0.txt').read().split();o=o[:1]+['\t'.join([r]+l.split('\t')[1:]) for r in R for l in L]
open(X+'HAND.tsv','w').write('\n'.join(o)+'\n')
