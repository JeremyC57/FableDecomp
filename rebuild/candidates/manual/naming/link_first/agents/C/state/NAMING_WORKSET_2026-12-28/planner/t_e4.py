def sub(f,*prs):
    t=open(f).read()
    for a,b in prs:
        assert t.count(a)==1,(f,a[:60],t.count(a));t=t.replace(a,b)
    open(f,'w').write(t)
sub('gen7.py',("from gen8 import *\n","from gen8 import *\nfrom gen8 import _u\n"))
sub('gen8.py',("j+1+len(re.match(r'\\s*(const\\b)?',b[j+1:])[0])","j+1+len(re.match(r'(?:\\s*const\\b)?',b[j+1:])[0])"),
("def names(s):","""def style(q,t):
    \"\"\"class CThing const & -> const CThing&; the class key goes where the text knows the type\"\"\"
    q=re.sub(r'\\b(class|struct|enum) ([\\w:]+)',lambda m:m[2],q);q=re.sub(r'^([\\w:]+(?:<.*>)?(?: \\w+)?) const\\b',r'const \\1',q);return re.sub(r' ([*&])',r'\\1',q)
def names(s):"""),
("            new.append(q+(' ' if nm else '')+nm)","            new.append(style(q,t)+(' ' if nm else '')+nm)"),
("r_=(ret+' ') if ret else ''","r_=(style(ret,t)+' ') if ret else ''"),
("        if len(A)!=len(a1):continue\n","        if len(A)!=len(a1) or any(re.match(r'(?:const )?[\\w:]+(?:<.*>)?(?: \\w+)?[ *&]+\\w+$',x) for x in A):continue\n"),
("def args(t,fn,a0,a1):","""def body(t,fn,a0,a1):
    \"\"\"the function's own body: a pointer parameter that has become a reference\"\"\"
    b=bare(t)
    for m in re.finditer(r'\\b%s\\s*\\(([^;{}]*)\\)\\s*(?:const\\s*)?\\{'%re.escape(fn),b):
        A=splitp(t[m.start(1):m.end(1)]);j=blk(b,m.end()-1)
        if j is None or len(A)!=len(a1):continue
        x=t[m.end():j]
        for d,p,q in zip(A,a0,a1):
            n=names(d)
            if not n:continue
            if p[-1:]=='*' and q[-1:]=='&':
                x=re.sub(r'\\b%s->'%n,n+'.',x);x=re.sub(r'(?<![\\w)\\]] )(?<![\\w)\\]])\\*%s\\b'%n,n,x);x=re.sub(r'(?<![\\w.>&])%s\\b(?![\\w.(\\[])(?=\\s*[,)]|\\s*[=!]=)'%n,'&'+n,x)
            elif p[-1:]=='&' and q[-1:]=='*':x=re.sub(r'\\b%s\\.'%n,n+'->',x);x=re.sub(r'&%s\\b'%n,n,x)
        t=t[:m.end()]+x+t[j:];break
    return t
def args(t,fn,a0,a1):"""),
("                    v=args(z,fn,p0[4],P[4])\n","                    v=args(body(z,fn,p0[4],P[4]) if own else z,fn,p0[4],P[4])\n"),
("            for o,x in z[-2:]:","            for o,x in z[-3:]:"))
