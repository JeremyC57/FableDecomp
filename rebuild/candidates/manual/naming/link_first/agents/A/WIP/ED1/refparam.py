"""refparam.py : library for SIG kits: turns pointer parameters into references (or back) at declaration, definition and call sites of a named function in one text"""
import re
def balanced(s,i):
    """i at '(' -> index after the matching ')'"""
    d=0
    for k in range(i,len(s)):
        if s[k] in '([{': d+=1
        elif s[k] in ')]}':
            d-=1
            if d==0: return k+1
    raise ValueError
def split(a):
    o=[];d=0;c=''
    for i,ch in enumerate(a):
        if ch in '([{<': d+=1
        elif ch in ')]}' or (ch=='>' and a[i-1]!='-'): d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    return o+[c] if c.strip() or o else []
def mask(s):
    """comments and strings blanked, same length"""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',lambda m:' '*len(m[0]) if m[0][0]=='/' else '"'+' '*(len(m[0])-2)+'"',s,flags=re.S)
DECL=re.compile(r'^(\s*(?:const\s+)?(?:class\s+|struct\s+)?[A-Za-z_][\w:]*(?:\s*<.*>)?(?:\s+const)?)\s*\*(\s*)(\w*)(\s*)$',re.S)
def body_ref(b,p):
    m=mask(b); o='';k=0
    for x in re.finditer(r'(?<![\w.>])(\*\s*)?(?<!\w)%s\b(\s*->)?'%re.escape(p),m):
        if m[max(0,x.start()-1):x.start()]=='.' or m[max(0,x.start()-2):x.start()]=='->': continue
        st,ar=x[1],x[2]
        # '*p' only when the star is a dereference (nothing to multiply before it)
        if st:
            pre=m[:x.start()].rstrip()[-1:]
            if re.match(r'[\w)\]]',pre) and not re.search(r'\breturn$',m[:x.start()].rstrip()): st=None
        if st and not ar: r=p
        elif ar: r=(x[1] or '')+p+'.'
        else: r=(x[1] or '')+'&'+p
        o+=b[k:x.start()]+r; k=x.end()
    return o+b[k:]
def conv(s,name,pos,log=None):
    """every NAME( ... ): argument positions pos from pointer to reference"""
    out=[]; i=0; m=mask(s); edits=[]
    for x in re.finditer(r'(?<![\w])%s\s*\('%re.escape(name),m):
        a=m.index('(',x.start()); e=balanced(m,a); args=split(m[a+1:e-1]); off=[];k=a+1
        for q in args: off.append((k,k+len(q))); k+=len(q)+1
        if len(args)<=max(pos): continue
        d=[DECL.match(s[off[p][0]:off[p][1]]) for p in pos]
        if all(d):
            for p,g in zip(pos,d): edits.append((off[p][0],off[p][1],g[1]+'&'+(g[2] or ' ' if g[3] else '')+g[3]+g[4]))
            t=re.match(r'\s*(const\s*)?(?=[:{])',m[e:])
            if t:
                q=m.index('{',e); f=balanced(m,q); b=s[e:f]
                for g in d:
                    if g[3]: b=body_ref(b,g[3])
                edits.append((e,f,b))
        else:
            for p in pos:
                u=s[off[p][0]:off[p][1]]; w=u.strip(); ld=u[:len(u)-len(u.lstrip())]
                if w.startswith('&'): n=w[1:]
                elif re.fullmatch(r'\(&([\w.>-]+)\)',w): n=w[2:-1]
                elif re.fullmatch(r'[\w:]+(?:(?:->|\.)\w+)*(?:\(\))?',w): n='*'+w
                else: n='*('+w+')' if not w.startswith('(') else '*'+w
                edits.append((off[p][0],off[p][1],ld+n))
        if log is not None: log.append((name,'decl' if all(d) else 'call',s[x.start():e][:120]))
    # nested edits (a call inside a definition body that is rewritten too) are handled by a second pass of the caller
    edits.sort(key=lambda t:(t[0],-t[1])); o='';k=0
    for a,b,t in edits:
        if a<k: continue
        o+=s[k:a]+t; k=b
    return o+s[k:]
if __name__=='__main__':
    t='''struct X { X(CThing* thing); };
X::X(CThing* thing) : CTCBase(thing), P(*thing), Z(thing->Q) { if (thing->a) f(thing); g(3*thing->b); }
CTCBase* Alloc(CThing* owner) { return new X(owner); }
'''
    print(conv(t,'X',[0]))
