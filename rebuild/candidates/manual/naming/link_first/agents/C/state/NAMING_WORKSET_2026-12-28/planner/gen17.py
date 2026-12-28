"""gen17.py: `virtual void v00();` of a local class model whose table slot 0 is the deleting destructor (the edit says so) -> the virtual destructor. Proof: compile."""
from gen8 import *
def owner_(x,p):
    """name of the class whose body holds offset p"""
    b=bare(x);d=0;i=p
    while i>0:
        i-=1
        if b[i]=='}':d+=1
        elif b[i]=='{':
            if d==0:
                m=list(re.finditer(r'\b(?:class|struct)\s+(?:FABLE_\w+\s+)?(\w+)(?=\s*(?::[^;{}()]*)?$)',b[max(0,i-400):i]))
                return m[-1][1] if m else None
            d-=1
    return None
def v00(x,body):
    o=[];l=0;n=0
    for m in re.finditer(r'virtual void v00\(\)(?: const)?\s*(;|\{\s*\})',x):
        c=owner_(x,m.start())
        if not c:return None
        o.append(x[l:m.start()]);o.append('virtual ~%s()%s'%(c,' { }' if m[1]!=';' or body(c) else ';'));l=m.end();n+=1
    return ''.join(o)+x[l:] if n else None
def main():
    H=how();CD={}
    for f in H:
        a=Q.fa(f)
        if not a or '/src/' not in f or not any('v00' in l[2] and re.search(r'destructor|~\w+\(',l[2]) or 'v00' in l[2] and 'goes with' in l[2] for l in H[f]):continue
        x=current(f)[0]
        if x is None:continue
        C=[]
        for body in(lambda c:False,lambda c:'Base' not in c,lambda c:True):
            y=v00(x,body)
            if y and y not in[c[1] for c in C]:C.append(('the slot 0 of the local model is the virtual destructor',y))
        if C:CD[f]=C
    print(len(CD),'files',sum(map(len,CD.values())),'texts');return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'v00 destructors',3);pickle.dump(dict(L),open(BD+'log17.pkl','wb'));tally(H)
