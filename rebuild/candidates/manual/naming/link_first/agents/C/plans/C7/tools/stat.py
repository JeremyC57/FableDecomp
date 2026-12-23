import sys; sys.path.insert(0,'.')
from base import *
R={r['row']:r for r in tsv(ME+'/data/results.tsv')}
print(collections.Counter(r['verdict'] for r in R.values()))
