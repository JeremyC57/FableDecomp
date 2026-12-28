"""patches.py: find, split and apply the prepared patches"""
from conf import *
import tempfile
_ix={}
def patchfile(q):
    for b in('',W):
        if os.path.isfile(b+q):return b+q
    if not _ix:
        for r in(W+'rebuild/candidates/manual/naming/link_first/agents/C/plans/R2/',S+'lanes/CB2/r/',W+'rebuild/candidates/manual/naming/link_first/agents/C/state/RESCUE/'):
            for p in glob.glob(r+'*/patches/*.patch')+glob.glob(r+'*/*/*/patches/*.patch'):_ix.setdefault(os.path.basename(p),p);_ix.setdefault('/'.join(p.split('/')[-3:]),p)
    return _ix.get(q) or _ix.get(os.path.basename(q))
@functools.lru_cache(None)
def parts(p):
    """file -> its part of the patch (git form and plain ---/+++ form may stand mixed in one file)"""
    o={};L=rd(p).split('\n');h=[i for i in range(len(L)-2) if L[i][:4]=='--- ' and L[i+1][:4]=='+++ ' and L[i+2][:2]=='@@']
    for n,i in enumerate(h):
        z=h[n+1] if n+1<len(h) else len(L);X=L[i:z]
        while X and re.match(r'(diff --git|index|new file|deleted file|similarity|old mode|new mode) ?',X[-1]):X.pop()
        f=re.sub(r'^b/','',L[i+1][4:].split('\t')[0].strip());f=re.sub(r'^a/','',L[i][4:].split('\t')[0].strip()) if f=='/dev/null' else f
        o[f]=o[f]+'\n'.join(X[2:])+'\n' if f in o else '\n'.join(X)+'\n'
    return o
def patch(t,h,rev=False):
    """text after the hunk part h, or None"""
    crlf='\r\n' in t
    with tempfile.TemporaryDirectory(dir=ORD) as d:
        wr(d+'/f',t.replace('\r\n','\n'));wr(d+'/p',h.replace('\r\n','\n'))
        r=subprocess.run(['patch','-s','-F1','--no-backup-if-mismatch','-r','-']+(['-R'] if rev else ['-N'])+[d+'/f',d+'/p'],capture_output=True,text=True)
        if r.returncode:return None
        z=rd(d+'/f') if os.path.exists(d+'/f') else '';return z.replace('\n','\r\n') if crlf else z
HUNK=re.compile(r"apply (?:this file's|the) hunk|git apply|hunk of|draft of this file",re.I);PQ=re.compile(r"[\w./\-]+\.patch")
