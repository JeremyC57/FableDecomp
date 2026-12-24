"""expdrop.py KITDIR: take the lines of EXPECTED_DROP.tsv (address from to reason) out of EXPECTED_MOVES.tsv; each must be there exactly once"""
import sys,os
X=sys.argv[1]; D=[l.rstrip('\n').split('\t') for l in open(X+'/EXPECTED_DROP.tsv') if l.strip()]; M=open(X+'/EXPECTED_MOVES.tsv').read().split('\n')
for d in D:
    k='\t'.join(d[:3]); assert M.count(k)==1,k; assert len(d)>3 and d[3]; M.remove(k)
open(X+'/EXPECTED_MOVES.tsv','w').write('\n'.join(M)); os.replace(X+'/EXPECTED_DROP.tsv',X+'/logs/EXPECTED_DROP.tsv')
