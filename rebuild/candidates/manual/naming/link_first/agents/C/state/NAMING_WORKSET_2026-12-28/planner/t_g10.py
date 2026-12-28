import gen8,gen10,random,difflib
from pick import *
def crun(J,keep=False,say=None,FL={}):
    R={}
    for a,x in J.items():
        fl=flags(a) if FL.get(a) is None else tuple(FL[a])
        k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
        if k in CA:R[a]=CA[k]
    return R
gen10.run=crun
H,CD,new=gen10.main();random.seed(int(os.environ.get('SD','1')))
for f in random.sample(sorted(CD),6):
    print('#####',Q.fa(f));o,x=CD[f][0];print('  --',o[:200])
    for l in list(difflib.unified_diff(current(f)[0].split('\n'),x.split('\n'),n=0,lineterm=''))[2:26]:print('     ',l[:180])
for k in random.sample(sorted(new),6):print(k,new[k][0]);print(new[k][1])
