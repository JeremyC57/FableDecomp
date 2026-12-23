"""decor.py: splits a decorated function name in qualified name, access letters and the rest"""
import re
def nameparts(s,i,depth=0):
    """end index of the qualified name that starts at i (after the leading ?): scans pieces up to the closing @@, templates nested"""
    while True:
        if s[i]=='@': return i+1
        i=piece(s,i)
def piece(s,i):
    if s.startswith('?$',i):
        i+=2
        if s[i]=='?': i=special(s,i)
        else: i=s.index('@',i)+1
        while s[i]!='@': i=typ(s,i)
        return i+1
    if s[i]=='?':   # nested scope: ?A0x..@ or ?1??f@@..
        if s.startswith('?A',i): return s.index('@',i)+1
        m=re.match(r'\?(?:[0-9]|[A-P]+@)\?',s[i:])
        if m: raise ValueError('local scope')
        raise ValueError('nested')
    if s[i].isdigit(): return i+1
    return s.index('@',i)+1
def special(s,i): return i+3 if s[i+1]=='_' else i+2
def typ(s,i):
    c=s[i]
    if c=='$':
        if s.startswith('$$C',i): return typ(s,i+4)
        if s.startswith('$$A6',i): return func(s,i+4)
        if s.startswith('$0',i): return num(s,i+2)
        if s.startswith('$1',i): raise ValueError('symbol arg')
        raise ValueError('$')
    if c=='?' and s[i+1] in 'ABCD': return typ(s,i+2)
    if c.isdigit(): return i+1
    if c in 'CDEFGHIJKMNOXZ': return i+1
    if c=='_': return i+2
    if c in 'TUV': return nameparts(s,i+1)
    if c=='W': return nameparts(s,i+2)
    if c in 'ABPQRS':
        if s[i+1]=='6': return func(s,i+2)
        if s[i+1]=='8': j=nameparts(s,i+2); return func(s,j+1)
        j=i+2
        if s[j]=='Y':
            j=num(s,j+1); k=j
            n=1
            j=num(s,i+3) if False else j
            # Y<dims><len..><type>
            q=num(s,i+3); 
            dims={'0':1,'1':2}.get(s[i+3],1); j=i+4
            for _ in range(dims): j=num(s,j)
            return typ(s,j)
        return typ(s,j)
    raise ValueError('type '+c)
def num(s,i):
    if s[i]=='?': i+=1
    if s[i].isdigit(): return i+1
    return s.index('@',i)+1
def func(s,i):
    i+=1  # call conv
    if s[i]!='@': i=typ(s,i)
    else: i+=1
    while s[i] not in '@Z': i=typ(s,i)
    return i+2 if s[i]=='@' else (i+2 if s[i]=='Z' and s[i+1:i+2]=='Z' else i+1)
def args(s,i):
    a=[]
    if s[i]=='X': return ['X'],i+1
    while s[i] not in '@Z': j=typ(s,i); a.append(s[i:j]); i=j
    return a,i+1
def parse(s):
    if not s.startswith('?'): return None
    try:
        i=1
        if s[1:3]=='?$': i=piece(s,1)
        elif s[1]=='?': i=special(s,1)
        else: i=s.index('@',1)+1
        fn=s[1:i]; j=nameparts(s,i); cls=s[i:j]
        l=s[j]; free=l in 'YZ'; k=j+1; cv=''
        if not free and l not in 'CDKLST':   # not static
            if l in 'GHOPWX': return None
            cv=s[k]; k+=1
        cc=s[k]; k+=1
        if s[k]=='@': ret='@'; r=k+1
        else: r=typ(s,k); 
        ret=s[k:r]; ar,e=args(s,r)
        return dict(fn=fn,cls=cls,q=s[1:j],free=free,l=l,cv=cv,cc=cc,ret=ret,args=ar,rest=s[k:],raw=s)
    except (ValueError,IndexError): return None
