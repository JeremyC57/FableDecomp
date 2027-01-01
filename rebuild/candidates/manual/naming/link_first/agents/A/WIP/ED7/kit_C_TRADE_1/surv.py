import os,glob,sys
K=os.environ['L']+'/kit_C_TRADE_1/'; L=[]; 
for f in glob.glob(K+'variants_[01].tsv'): L+=[l.rstrip('\n') for l in open(f,encoding='latin1')]
from collections import Counter; print(len(L),Counter(l.split('\t')[2] for l in L)); W=sys.argv[1] if len(sys.argv)>1 else 'PASS'
for l in sorted(L,key=lambda l:int(l.split('\t')[0])):
    if '\t%s\t'%W in l: print(l[:260])
