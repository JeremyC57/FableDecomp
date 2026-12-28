"""gen6.py: half-done edits that say themselves what is missing: 'lines A-B go / remove lines A-B', a class moved into a namespace on one line (its closing brace), '-> .' of a respelled parameter, `public:` before a declaration."""
from gen3 import *
import difflib
RNG=[re.compile(p,re.I) for p in(r'\b(?:remove|delete|drop)\s+(?:the\s+)?(?:old\s+)?lines?\s+(\d+)(?:\s*(?:-|to|–)\s*(\d+))?',r'\blines?\s+(\d+)(?:\s*(?:-|to|–)\s*(\d+))?\s*(?:\([^)]*\)\s*)?(?:go(?:es)?|away|deleted)\b',r'\((?:lines?|l\.)\s*(\d+)(?:-(\d+))?\)\s*(?:go(?:es)?|deleted)\b')]
def opencls(x):
    """namespace X { class Y { ... };  on one line: the closing brace of the namespace after the class"""
    L=x.split('\n');o=[];st=[]
    for i,l in enumerate(L):
        o.append(l);m=re.match(r'\s*(?:namespace \w+ \{ *)+(?:class|struct) \w+[^;{]*\{',l);c=re.sub(r'//.*|"(?:\\.|[^"\\])*"','',l)
        if m:st.append(c.count('{')-c.count('}'));continue
        if st:
            st[-1]+=c.count('{')-c.count('}')
            if st[-1]==1 and re.match(r'\s*\}[^;]*;',c):o[-1]=re.sub(r'(\}[^;]*;)',r'\1 }',l,count=1);st.pop()
    return '\n'.join(o)
def ranges(f,H,x,y):
    """x = text of the tree, y = finished text; delete the lines the edits name (numbers of the tree text), keep a line that an edit has rewritten"""
    X=x.split('\n');Y=y.split('\n');DEL=set()
    for a,_,w in H[f]:
        for rx in RNG:
            for m in rx.finditer(w):
                i=int(m[1]);j=int(m[2] or i)
                if 0<i<=j<=len(X) and j-i<80:DEL|=set(range(i-1,j))
    if not DEL:return None
    mp={}
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,X,Y,autojunk=False).get_opcodes():
        if t=='equal':
            for k in range(i2-i1):mp[i1+k]=j1+k
    kill={mp[i] for i in DEL if i in mp}
    return '\n'.join(l for k,l in enumerate(Y) if k not in kill) if kill else None
def main():
    H=how();CD={};n=collections.Counter()
    for f in H:
        if '/src/' not in f or not Q.fa(f):continue
        a=Q.fa(f);y=current(f)[0];pre=ready(f);x=(Q.wt(f) or '').replace('\r\n','\n');C=[]
        for t0,base in(('',y),('ready/ ',pre)):
            if base is None:continue
            z=ranges(f,H,x,base)
            for t,q in(('the lines that go',z),('closing brace',opencls(base)),('both',opencls(z) if z else None)):
                if q and q not in(base,y) and q not in[c[1] for c in C]:C.append((t0+t,q));n[t]+=1
        if C:CD[f]=C
    print(n,len(CD),flush=True);pickle.dump(CD,open(BD+'cand6.pkl','wb'));return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'half edits',6);pickle.dump(dict(L),open(BD+'log6.pkl','wb'));tally(H)
