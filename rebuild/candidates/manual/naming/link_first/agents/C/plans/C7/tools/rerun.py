"""rerun.py [verdict...]: drops the rows with these verdicts (default: all but PROVEN / nothing to do) from results.tsv so that run.py does them again"""
import sys; sys.path.insert(0,'.')
from base import *
p=ME+'/data/results.tsv'; L=open(p).read().split('\n'); V=sys.argv[1:]
K=[L[0]]+[l for l in L[1:] if l and ((l.split('\t')[1] not in V) if V else l.split('\t')[1] in('PROVEN','nothing to do'))]
open(p,'w').write('\n'.join(K)+'\n'); print(len(L)-1-len(K),'dropped')
