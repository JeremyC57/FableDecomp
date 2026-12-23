import os,glob
from collections import Counter,defaultdict
S=os.environ['S'];W=os.environ['W'];L=os.environ['L']
c=[l.split()[0] for l in open(S+'/p7_inflight/GEN5.txt') if l.strip()]
LF=W+'/rebuild/candidates/manual/naming/link_first/'
grp={}
for f in sorted(glob.glob(LF+'LINK_BREAKING_OPEN.part*.tsv')):
  for l in open(f):
    p=l.rstrip('\n').split('\t'); grp[p[0]]=p[3]+'|'+p[4]
O={}
for l in open(L+'/trk/OPEN.tsv'):
  p=l.rstrip('\n').split('\t'); O[p[0]]=p
N={}
for l in open(L+'/trk/NAMES.tsv'):
  p=l.rstrip('\n').split('\t'); N.setdefault(p[0],p)
