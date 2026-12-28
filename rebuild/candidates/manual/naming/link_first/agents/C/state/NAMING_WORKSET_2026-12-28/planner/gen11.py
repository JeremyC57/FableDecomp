"""gen11.py: edits of the form 'lines A-B go: HEADER with SWITCH, SWITCH; X -> Y': the local class X (and its local base) goes, switches and #include stand before the first #include, X is written Y."""
from gen7 import *
def main():
    H=how();CD={}
    for f,L in H.items():
        if '/src/' not in f or not Q.fa(f) or current(f)[0] is None:continue
        a=Q.fa(f);t0=current(f)[0];C=[]
        for A,st,w in L:
            m=re.search(r'((?:engine|stlport|libpk)/\w+\.h) with (FABLE_\w+(?:, FABLE_\w+)*).*?;\s*(\w+)\s*->\s*([\w:]+<[\w:<>* ]+>)',w)
            if not m or not clsdef(t0,m[3]):continue
            h,sw,X,Y=m[1],m[2].split(', '),m[3],m[4].strip()
            for drop in((X,),(X,'CBaseIntelligentPointer')):
                for extra in((),('FABLE_RETAIL_CINTELLIGENTPOINTER_CTORS',) if h.endswith('CIntelligentPointer.h') else ()):
                    t=t0
                    for z in drop:
                        c0=clsdef(t,z)
                        if c0:t=t[:c0[0]]+t[c0[1]+1:]
                    t='\n'.join(l if re.match(r'\s*#',l) or l.startswith('//') else re.sub(r'\b%s\b(?!\s*<)'%X,Y,l) for l in t.split('\n'))
                    de=[z for z in sw if not re.search(r'(?m)^#define %s\b'%z,t)];l_=t.split('\n');k=next((q for q,l in enumerate(l_) if re.match(r'\s*#',l)),next((q for q,l in enumerate(l_) if not l.startswith('//')),0))
                    E_=re.findall(r'<\s*(?:const )?(\w+)',Y);D_=['#define '+z for z in de]+(['#include "%s"'%h] if '"%s"'%h not in t else [])
                    fw=['class %s;'%z for z in E_ if not re.search(r'\b(?:class|struct) %s\b'%z,bare(t))]
                    y='\n'.join(l_[:k]+D_+fw+l_[k:])
                    if a in DEC:y=re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],y,count=1) if LEAF.search(y) else leafline(f,y)
                    if y not in[c_[1] for c_ in C]:C.append(('%s -> %s of %s'%(X,Y,h),y))
        if C:CD[f]=C
    print(len(CD),'files',flush=True);return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'switch and class',4);pickle.dump(dict(L),open(BD+'log11.pkl','wb'))
