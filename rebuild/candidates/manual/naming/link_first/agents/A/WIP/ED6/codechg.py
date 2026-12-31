"""codechg.py OLD NEW OUT : landed rows (repo files under src/compiled) and headers whose code (comments and blank space removed) differs between two commits. Read only (git cat-file)."""
import sys,re,subprocess,os
old,new,out=sys.argv[1:4]; W=os.environ['S']+'/wt_ed2'
g=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True).stdout
L=[l.split('\t') for l in g('diff','--name-status','--no-renames',old,new,'--','rebuild/src/compiled','rebuild/include').decode().splitlines()]
q=''.join('%s:%s\n'%(c,f) for s,f in L for c in (old,new)); d=subprocess.run(['git','-C',W,'cat-file','--batch'],input=q.encode(),capture_output=True).stdout; p=0
def nxt():
    global p
    e=d.index(b'\n',p); h=d[p:e].split(b' '); p=e+1
    if h[-1]==b'missing': return None
    n=int(h[-1]); r=d[p:p+n]; p+=n+1; return r
TOK=re.compile(rb'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/',re.S)
norm=lambda t: None if t is None else re.sub(rb'\s+',b' ',TOK.sub(lambda m: b' ' if m[0][:1]==b'/' else m[0],t)).strip()
R=[f for s,f in L if norm(nxt())!=norm(nxt())]
open(out,'w').write('\n'.join(R)+'\n'); print(len(L),'files differ;',len([f for f in R if '/compiled/' in f]),'rows and',len([f for f in R if '/include/' in f]),'headers in their code')
