"""minim.py INDIR OUTDIR ROW... : drops the defines and includes that autoshare.py added and that change nothing: the object without them has the same own function, tables and functions"""
import sys,os
A=sys.argv; exec(open(os.environ['L']+'/r/autoshare.py').read().split("\nif __name__=='__main__':")[0].replace("A=sys.argv;","A=sys.argv; sys.argv=[A[0],A[2]];",1)); sys.argv=A
IN=A[1]; OUT=A[2]
def sig(o): return sorted((k,v[0],[x[:3] for x in v[1]]) for k,v in secs(o).items() if k[0][:5] in('.text','.rdat'))
def clos_text(o):
    q=['rebuild/include/'+x for x in re.findall(r'#include "([^"]+)"',o)]; seen=set(); t=o
    while q:
        g=q.pop()
        if g in seen or not os.path.exists(g): continue
        seen.add(g); y=open(g,errors='replace').read(); t+='\n'+y
        for x in re.findall(r'#\s*include "([^"]+)"',y): q+=['rebuild/include/'+x,os.path.dirname(g)+'/'+x]
    return t
for a in A[3:]:
    while subprocess.run(['pgrep','-f',f'^(nice .*)?bash {L}/(tools/preb|r/pt|r/pretest).sh'],capture_output=True).stdout: time.sleep(5)
    f=f'{IN}/{a}.cpp'
    if not os.path.exists(f): print(a,'NOTEXT'); continue
    t=open(f).read(); h=set(open(F[a],errors='replace').read().split('\n')); s=f'{OUT}/{a}.cpp'; no=f'{OUT}/{a}.n.obj'
    ct=clos_text(t); L_=t.split('\n')
    L_=[l for l in L_ if l in h or not (m:=re.match(r'#define (\w+)$',l)) or len(re.findall(r'(?m)^\s*#\s*(?:if|elif)\w*\b.*\b'+m[1]+r'\b',ct))>0]
    open(s,'w').write('\n'.join(L_)); cc(s,no,a)
    if not os.path.exists(no): print(a,'STATIC FAIL'); continue
    S0=sig(no); add=[l for l in L_ if l not in h and re.match(r'#(define|include) ',l)]; n0=len(add)
    def ok(dr):
        o='\n'.join(l for l in L_ if l not in dr); open(s,'w').write(o); cc(s,no,a); return os.path.exists(no) and sig(no)==S0
    drop=set(); k=max(1,len(add)//2); todo=list(add)
    while True:
        i=0; rest=[x for x in todo if x not in drop]
        while i<len(rest):
            c=set(rest[i:i+k])
            if ok(drop|c): drop|=c
            elif k==1: pass
            i+=k
        if k==1: break
        k=max(1,k//2)
    ok(drop); os.path.exists(no) and os.remove(no); print(a,'added',n0,'dropped',len(drop),'left',' '.join(l.split(None,1)[1] for l in add if l not in drop),flush=True)
