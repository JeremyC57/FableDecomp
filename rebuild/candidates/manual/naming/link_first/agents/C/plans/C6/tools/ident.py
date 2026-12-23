"""ident.py: mangled name -> (class path without template args, member, number of parameters or None)"""
import re,os
D=os.path.dirname(os.path.abspath(__file__))+'/../tmp/'
def strip(x):
    out='';dep=0;i=0
    while i<len(x):
        m=re.match(r'operator(<<=|>>=|<<|>>|<=|>=|->\*|->|<|>)(?=<|\s*\()',x[i:])
        if m and dep==0: out+=m[0];i+=len(m[0]);continue
        if x[i]=='<':dep+=1
        elif x[i]=='>':dep-=1
        elif dep==0: out+=x[i]
        i+=1
    return out
def ident(u):
    u=re.sub(r"`(.*?)'",lambda m:'`'+m[1].replace(' ','_')+"'",u) if 'deleting' in u else u
    t=strip(u); d=0
    if 'operator()' in t: k=t.index('operator()')+10
    else: k=t.index('(') if '(' in t else len(t)
    # function pointer return types are rare here
    head=t[:k].strip(); e=k;d=0
    for q in range(k,len(t)):
        if t[q]=='(':d+=1
        elif t[q]==')':
            d-=1
            if d==0:e=q;break
    ps=t[k+1:e]; np=0 if ps.strip() in('void','') else 1; d=0
    for c in ps:
        if c=='(':d+=1
        elif c==')':d-=1
        elif c==',' and d==0:np+=1
    m=re.search(r"((?:[\w`'\-]+::)*)(operator.*|~?[\w`'\-]+)$",head)
    cls=[x for x in m[1].split('::') if x]
    return cls,m[2].replace(' ','') if m[2].startswith('operator') and not re.match(r'operator [A-Za-z]',m[2]) else m[2],np
def table():
    return {l.split('\t')[0]:ident(l.rstrip('\n').split('\t')[1]) for l in open(D+'und.txt')}
def nparams(p):
    p=p.strip()[1:-1].strip()
    if p in('','void'): return 0
    d=0;n=1
    for c in p.split():
        if c in'(<[':d+=1
        elif c in')>]':d-=1
        elif c==',' and d==0:n+=1
    return n
def find(defs,classes,n,I):
    """all definitions that can be this function"""
    cls,mem,np=I
    if mem.startswith('`scalar') or mem.startswith('`vector'): mem='~'+cls[-1];np=0
    r=[]
    for d in defs:
        if d['name']!=mem and d['name'].replace(' ','')!=mem.replace(' ',''): continue
        sc=[re.sub(r'<.*','',x) for x in d['scope']]
        if cls and (not sc or sc[-1]!=cls[-1]): continue
        if not cls and [x for x in sc if x not in('<anon>',)]: continue
        k=nparams(d['params'])
        dflt=d['params'].count('=')
        if k!=np : continue
        r.append(d)
    return r
if __name__=='__main__':
    T=table(); import collections
    for i,(k,v) in enumerate(T.items()):
        if i%9==0: print(k[:80],v)
