"""gen4.py: a row whose decided name is the same template function as a landed row, with other types: the landed row's text with the types exchanged (explicit instantiation from the shared headers)."""
from gen3 import *
def opn(m):
    x=re.match(r'\?\?\$(\w+)@',m) or re.match(r'\?(\w+)@\?\$(\w+)@',m) or re.match(r'\?(\?[0-9_A-Z])\?\$(\w+)@',m) or re.match(r'\?\?\$(\w+)@.*@@(\w+)@@',m)
    return x and '/'.join(x.groups())
INST=re.compile(r'(?m)^\s*(?:namespace \w+ \{ ?)?template [^<;{]*[^;{]*;')
def head(t):
    L=[];
    for l in t.split('\n'):
        if not l.startswith('//') and l.strip():break
        L.append(l)
    return L
def fresh(f,mt,M,b):
    """the model's text for file f with the identifiers of M exchanged"""
    a=Q.fa(f);cur=current(f)[0];h=head(cur);keep=[];on=False
    for i,l in enumerate(h):
        if l.startswith('// Leaf:') or not l.strip():continue
        if i==0 or re.match(r'// (Retail|Identity|Name|Callers?)\b',l):keep.append(l);on=True
        elif on and re.match(r'//  +',l):keep.append(l)
        else:on=False
    if not any(l.startswith('// Retail') for l in keep):keep.append('// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.'%a.upper())
    keep.insert(1 if keep and not keep[0].startswith('// Retail') else 0,'// Leaf: '+DEC[a])
    mh=head(mt);body=mt[len('\n'.join(mh)):].lstrip('\n')
    fl=[l for l in mh if re.match(r'// Flags:',l)]
    if M:
        rx=re.compile(r'\b(%s)\b'%'|'.join(map(re.escape,sorted(M,key=len,reverse=True))));out=[]
        for l in body.split('\n'):
            l=rx.sub(lambda m:M[m[0]],l)
            if re.match(r'\s*#\s*define\s+FABLE_RETAIL_',l):
                for x,y in M.items():l=re.sub(r'(?<=FABLE_RETAIL_)%s(?=_|$|\s)'%re.escape(x.upper()),y.upper(),l)
            out.append(l)
        body='\n'.join(out)
    body=re.sub(r'0x%s\b'%b,'0x'+a.upper(),body,flags=re.I)
    return '\n'.join(keep+['// Form: as row 0x%s (the same template function, other types), shared headers.'%b.upper()]+fl)+'\n'+body
def models():
    M=collections.defaultdict(list)
    for a,f in SXF.items():
        x=Q.wt(f);m=LEAF.search(x)
        if m and m[1][0]=='?' and INST.search(x) and '#include' in x and 'Inline-budget' not in x:
            o=opn(m[1])
            if o:M[o].append((a,m[1],x))
    return M
def missing(x):return [h for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"((?:engine|libpk|stlport)/[^"]+)"',x,re.M) if not os.path.exists(INC+h)]
def main():
    H=how();MO=models();CD={};n=collections.Counter();F=[f for f in H if '/src/' in f and Q.fa(f) in DEC and current(f)[0]]
    R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F})
    for f in F:
        a=Q.fa(f);r=R.get(a);RR=DEC[a]
        if good(a,r):continue
        o=opn(RR)
        if not o:n['no template']+=1;continue
        e0=rd(int(a,16),12);C_=[]
        for b,nm,x in MO.get(o,()):
            if b==a:continue
            d=diff(nm,RR)
            if d is None or d[2] is not None or d[1]:continue
            M=d[0];y=fresh(f,x,M,b);mi=missing(y)
            if mi:continue
            C_.append((len(M)+(0 if rd(int(b,16),12)==e0 else 3)+x.count('\n')/200,'as row %s with %s'%(b,', '.join('%s -> %s'%q for q in M.items()) or 'the same types'),y,flags(b)))
        C_.sort(key=lambda q:q[0])
        if C_:CD[f]=[q[1:] for q in C_[:6]];n['candidates']+=1
        else:n['template, no model with the same type form' if MO.get(o) else 'template, no model']+=1
    print(n,flush=True);pickle.dump(CD,open(BD+'cand4.pkl','wb'));return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'siblings',6);pickle.dump(dict(L),open(BD+'log4.pkl','wb'));tally(H)
