import gen14 as G
from gen14 import *
import random
G.run=lambda *a,**k:{}
G.good=lambda a,r:False
H,CD=G.main();random.seed(4)
S=[f for f in CD if not B_.get(f)]
for f in random.sample(S,8):print('####',Q.fa(f),len(CD[f]));print('\n'.join(l[:220] for l in CD[f][0][1].split('\n')))
