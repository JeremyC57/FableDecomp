"""lm.py STAGE.. : the shipping check's own rule (ship.sh localmodels): classes with a body in a stage's row texts that HEAD's text of the file does not have, with the shared header that defines one; then those in 2+ files"""
import sys,re,os,glob,collections
W=os.environ['W']; H=W+'/rebuild/include/'
P=re.compile(r'(?:^|[^A-Za-z0-9_<,])(?:struct|class) +([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^:{;][^{;]*)?\{',re.M)
def lm(t): return set(m for l in t.split('\n') for m in P.findall(re.sub(r'//.*$','',l)))
for st in sys.argv[1:]:
    U=collections.defaultdict(list)
    for f in sorted(glob.glob(st+'/rebuild/src/compiled/*/*/*.cpp')):
        h=W+f[len(st):]; o=lm(open(h,encoding='latin1').read()) if os.path.exists(h) else set(); n=lm(open(f,encoding='latin1').read())-o
        if n:
            print(f[-12:-4],' '.join(c+('*' if glob.glob(H+'engine/'+c+'.h')+glob.glob(H+'engine/*_'+c+'.h') else '') for c in sorted(n)))
            for c in n: U[c].append(f[-12:-4])
    print(st,'in two or more files:',{c:len(v) for c,v in U.items() if len(v)>1})
