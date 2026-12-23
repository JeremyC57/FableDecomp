"""Read a VC7.1 decorated type / class name into a tree and write it again, so that a template argument can move into another template.
Type: ('b',code) builtin | ('p',code+cv,type) pointer/reference | ('c',type cv) $$C | ('n',key,name) class/struct/enum | ('f',conv,ret,args,ext) function
Name: tuple of parts, innermost first; part: str | ('t',template name,(args)) | ('a',text) anonymous namespace"""
import re
class Bad(Exception): pass
class R:
    def __init__(s,x,i=0): s.x=x;s.i=i;s.names=[];s.types=[]
    def c(s,n=1): r=s.x[s.i:s.i+n]; s.i+=n; return r
    def pk(s,n=1): return s.x[s.i:s.i+n]
    def ident(s):
        j=s.x.index('@',s.i); r=s.x[s.i:j]; s.i=j+1; return r
    def part(s):
        ch=s.pk()
        if ch.isdigit(): s.c(); return s.names[int(ch)]
        if s.pk(2)=='?$':
            s.c(2); q=R(s.x,s.i); nm=q.ident(); q.names.append(nm); a=[]
            while q.pk()!='@': a.append(q.arg())
            q.c(); s.i=q.i; p=('t',nm,tuple(a))
        elif s.pk(2)=='?A': s.c(); p=('a','?'+s.ident())
        elif ch=='?': raise Bad(s.x[s.i:s.i+20])
        else: p=s.ident()
        if p not in s.names and len(s.names)<10: s.names.append(p)
        return p
    def name(s):
        r=[]
        while s.pk()!='@': r.append(s.part())
        s.c(); return tuple(r)
    def arg(s):
        if s.pk(2)=='$0':
            s.c(2); m=re.match(r'\??(\d|[A-P]+@)',s.x[s.i:])
            if not m: raise Bad('number')
            s.i+=m.end(); return ('i',m.group(0))
        if s.pk(2)=='$1':
            raise Bad('$1')
        return s.type()
    def type(s):
        ch=s.c()
        if ch in 'XDCEFGHIJKMNO': return ('b',ch)
        if ch=='_': return ('b','_'+s.c())
        if ch in 'VUT': return ('n',ch,s.name())
        if ch=='W': return ('n','W'+s.c(),s.name())
        if ch in 'PQRSAB':
            if s.pk()=='6': s.c(); return ('p',ch+'6',s.func())
            cv=s.c()
            if cv not in 'ABCD': raise Bad('cv '+cv)
            return ('p',ch+cv,s.type())
        if ch=='$' and s.pk(2)=='$C': s.c(2); cv=s.c(); return ('c',cv,s.type())
        raise Bad('type '+ch+s.x[s.i:s.i+20])
    def func(s):
        conv=s.c(); ret=s.type(); return ('f',conv,ret,s.args())
    def args(s):
        if s.pk()=='X': s.c(); return (('b','X'),)
        a=[]
        while s.pk()!='@':
            if s.pk().isdigit(): a.append(s.types[int(s.c())])
            else:
                k=s.i; t=s.type(); a.append(t)
                if s.i-k>1 and t not in s.types and len(s.types)<10: s.types.append(t)
        s.c()
        if s.pk()=='Z': s.c()
        return tuple(a)
class Wr:
    def __init__(s): s.names=[];s.types=[]
    def part(s,p):
        if p in s.names: return str(s.names.index(p))
        if isinstance(p,str): r=p+'@'
        elif p[0]=='a': r=p[1]+'@'
        else:
            q=Wr(); q.names.append(p[1]); r='?$'+p[1]+'@'+''.join(q.arg(a) for a in p[2])+'@'
        if len(s.names)<10: s.names.append(p)
        return r
    def name(s,n): return ''.join(s.part(p) for p in n)+'@'
    def arg(s,a): return '$0'+a[1] if a[0]=='i' else s.type(a)
    def type(s,t):
        k=t[0]
        if k=='b': return t[1]
        if k=='n': return t[1]+s.name(t[2])
        if k=='c': return '$$C'+t[1]+s.type(t[2])
        if k=='p': return t[1]+(s.func(t[2]) if t[1][1]=='6' else s.type(t[2]))
        raise Bad(k)
    def func(s,f): return f[1]+s.type(f[2])+s.args(f[3])
    def args(s,a):
        if a==(('b','X'),): return 'XZ' if 0 else 'X'+'Z'
        o=''
        for t in a:
            if t in s.types: o+=str(s.types.index(t)); continue
            w=s.type(t); o+=w
            if len(w)>1 and len(s.types)<10: s.types.append(t)
        return o+'@Z'
def member(sym):
    """'?m@<class>...' or '??1<class>...' -> (prefix, class name parts, rest)"""
    m=re.match(r'(\?\?(?:_[A-Z]|[0-9A-Z])|\?)',sym); r=R(sym,m.end()); 
    if m.group(1)=='?': nm=r.part()
    else: nm=None
    cls=r.name(); return m.group(1),nm,cls,sym[r.i:]
def dtor(cls,acc='QAE@XZ'): return '??1'+Wr().name(cls)+acc
def T(n,*a): return ('t',n,tuple(a))
STD=lambda t,k='V':('n',k,(t,'std'))
def assoc(cls):
    """the class name of a _Rb_tree<K,V,KeyOf,Cmp,Alloc> -> the name of the map or set over it"""
    t=cls[0]
    if t[0]!='t' or t[1]!='_Rb_tree': raise Bad('no tree')
    K,Vv,Ko,Cm,Al=t[2]
    if Ko[2][0][1]=='_Identity': return (T('set',K,Cm,Al),'std')
    return (T('map',K,Vv[2][0][2][1],Cm,Al),'std')
if __name__=='__main__':
    from db import selfn
    ok=bad=no=0
    for n in set(selfn.values()):
        if not re.match(r'\?\?1',n): continue
        try:
            p,nm,c,rest=member(n)
            w='??1'+Wr().name(c)+rest
            if w==n: ok+=1
            else: bad+=1; print('BAD',n,w) if bad<6 else 0
        except (Bad,ValueError,IndexError) as e: no+=1
    print('round trip of landed destructors: same',ok,'other',bad,'not read',no)
