# viewcheck.py KIT_DIR: row-local classes of a kit's sources that are laid over another object by a cast; prints NEW ones (not at HEAD under that name) as REVIEW
import re,sys,os,subprocess
K=sys.argv[1]; R='/tmp/claude-0/s/912842151751/scratchpad/wt_coord'; n=0
for d,_,F in os.walk(K+'/stage/rebuild/src'):
    for f in F:
        if not f.endswith('.cpp'): continue
        p=os.path.join(d,f); t=open(p,encoding='latin-1').read(); c=re.sub(r'//[^\n]*','',t)
        rel=os.path.relpath(p,K+'/stage'); h=subprocess.run(['git','show','HEAD:'+rel],cwd=R,capture_output=True).stdout.decode('latin-1')
        for m in re.finditer(r'^[ \t]*(?:struct|class)\s+(\w+)\s*(?::[^{;]*)?\{',c,re.M):
            x=m[1]; w=re.findall(r'[^\n;]*(?:\(\s*%s\s*[&*]+\s*\)|(?:static|reinterpret)_cast<\s*(?:const\s+)?%s\s*[&*]+\s*>)[^\n;]*'%(x,x),c)
            if w:
                new=not re.search(r'\b(?:struct|class)\s+%s\b'%x,h); n+=new
                print('REVIEW' if new else 'old   ',f[-12:-4],x,'|',w[0].strip()[:130])
print('viewcheck: %d new local classes laid over another object'%n)
