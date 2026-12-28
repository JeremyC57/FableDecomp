import sys,random,os
import gen3,gen8,gen7,gen9
from pick import *
def crun(J,keep=False,say=None,FL={}):
    R={}
    for a,x in J.items():
        fl=flags(a) if FL.get(a) is None else tuple(FL[a])
        k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
        if k in CA:R[a]=CA[k]
    return R
gen9.run=crun;gen8.run=crun;gen7.run=crun
import difflib
random.seed(int(os.environ['SD']))
if os.environ['G']=='8':CD=gen8.round_(how(),9)
elif os.environ['G']=='9':H,CD=gen9.main()
else:H,CD=gen7.main()
for f in random.sample(sorted(CD),7):
    print('#####',Q.fa(f),len(CD[f]))
    for o,x in CD[f][:2]:
        print('  --',o[:200])
        for l in list(difflib.unified_diff(current(f)[0].split('\n'),x.split('\n'),n=0,lineterm=''))[2:16]:print('     ',l[:200])
