# volat.py KITINPUT TREE: code lines with `volatile` in sources and tests of a kit that HEAD's file does not have
import sys,glob,os,re,collections
I,T=sys.argv[1:3]
def L(p):
    t=re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),open(p,errors='replace').read(),flags=re.S);return collections.Counter(re.sub(r'\s+',' ',l).strip() for l in t.split('\n') if re.search(r'\bvolatile\b',l))
H={}
for k,g in(('src','/rebuild/src/compiled/*/*/*.cpp'),('tests','/rebuild/tests/**/*.cpp')):
    for f in glob.glob(T+g,recursive=True):
        m=re.search(r'(?<![0-9a-f])(00[0-9a-f]{6})(?=[_.])(?!.*(?<![0-9a-f])00[0-9a-f]{6}[_.])',os.path.basename(f))
        if m:H.setdefault((k,m[1]),[]).append(f)
n=0;C=collections.Counter()
for k in('src','tests'):
    for f in sorted(glob.glob(I+'/%s/*.cpp'%k)):
        a=os.path.basename(f)[:8];h=collections.Counter()
        for x in H.get((k,a),[]):h+=L(x)
        d=L(f)-h
        if d:C[k]+=1;print(k,a,'NEW',sum(d.values()),'(HEAD file %s)'%('yes' if H.get((k,a)) else 'none'),next(iter(d))[:150],sep='\t')
print('files with new volatile: src %d tests %d'%(C['src'],C['tests']))
