"""trial.py macros.tsv : puts '#define MACRO' where RS4's finished file put its own define (after the head comment when that was line 1). The tree must be at HEAD for these rows."""
import sys,os,glob
os.chdir(os.environ['W'])
for l in open(sys.argv[1]):
    a,m,what=l.rstrip('\n').split('\t')[:3]; f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; b=open(f,'rb').read().decode(); crlf='\r\n' in b; q=b.replace('\r\n','\n').split('\n')
    if '#define '+m in b: print(a,'has it already'); continue
    p=open(os.environ['S']+'/research/RS4/proven/%s.cpp'%a,encoding='utf-8').read().replace('\r\n','\n').split('\n'); i=[n for n,(x,y) in enumerate(zip(q,p)) if x!=y][0]; assert p[i].startswith('#define FABLE'),(a,p[i])
    if i==0: i=min(n for n,x in enumerate(q) if x.startswith(('#include','#define FABLE')))
    q.insert(i,'#define %s   // only declared: %s'%(m,what)); s='\n'.join(q); open(f,'wb').write((s.replace('\n','\r\n') if crlf else s).encode())
