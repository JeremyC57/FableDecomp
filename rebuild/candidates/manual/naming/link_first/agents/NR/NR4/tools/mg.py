# mini VC7.1 mangler. types: 'K','J','M','X','D'...; V/U/E(name,scope..); P(T) PA; CP(T) PB; R(T) AA; CR(T) AB; KP(T) QA (const ptr); C(T) template-arg const
def V(*n): return ('V',)+n
def U(*n): return ('U',)+n
def E(*n): return ('W4',)+n
def T(name,*a): return ('t',name)+a
def P(t): return ('ptr','PA',t)
def CP(t): return ('ptr','PB',t)
def R_(t): return ('ptr','AA',t)
def CR(t): return ('ptr','AB',t)
def KP(t): return ('ptr','QA',t)
def C(t): return ('c',t)
class X:
    def __init__(s,first=None): s.n=[first] if first else []; s.t=[]
    def name(s,x):
        if isinstance(x,str): k=x; e=x+'@'
        else:
            c=X(x[1]); e='?$'+x[1]+'@'+''.join(c.ty(a) for a in x[2:])+'@'; k=e
        if k in s.n: return str(s.n.index(k))
        if len(s.n)<10: s.n.append(k)
        return e
    def ty(s,t):
        if isinstance(t,str): return t
        if t[0]=='c': return '$$CB'+s.ty(t[1])
        if t[0]=='ptr': return t[1]+s.ty(t[2])
        if t[0]=='raw': return t[1]
        return t[0]+''.join(s.name(x) for x in t[1:])+'@'
    def pars(s,ps):
        o=''
        for p in ps:
            if p in s.t: o+=str(s.t.index(p)); continue
            e=s.ty(p); o+=e
            if len(e)>1 and len(s.t)<10: s.t.append(p)
        return o+('@Z' if ps else 'XZ')
def tfn(fname,targs,ret,pars,scope=('std',),cc='YI'):
    x=X(); c=X(fname); h='??$'+fname+'@'+''.join(c.ty(a) for a in targs)+'@'
    return h+''.join(x.name(n) for n in scope)+'@'+cc+x.ty(ret)+x.pars(pars)
def mem(fname,cls,ret,pars,cc='QAE',special=None):
    "cls=tuple of scopes inner first; special e.g. '?1' ,'?0','?F'"
    x=X(); h='?'+(special if special else x.name(fname))
    if special=='?1' : return h+''.join(x.name(n) for n in cls)+'@'+cc+'@'+'XZ'
    if special=='?0' : return h+''.join(x.name(n) for n in cls)+'@'+cc+'@'+x.pars(pars)
    r=lambda: ('?A' if isinstance(ret,tuple) and ret[0] in 'UV' else '')+x.ty(ret)
    h+=''.join(x.name(n) for n in cls)+'@'+cc
    return h+r()+x.pars(pars)
S_='std'
def pair(a,b): return U(T('pair',a,b),S_)
def alloc(t): return V(T('allocator',t),S_)
def vec(t): return V(T('vector',t,alloc(t)),S_)
def lst(t): return V(T('list',t,alloc(t)),S_)
def less(t): return U(T('less',t),S_)
def smap(k,v): return V(T('map',k,v,less(k),alloc(pair(C(k) if not(isinstance(k,tuple) and k[0]=='ptr') else ('ptr',k[1].replace('P','Q'),k[2]),v))),S_)
def tree(k,v):
    ck=C(k) if not(isinstance(k,tuple) and k[0]=='ptr') else ('ptr',k[1].replace('P','Q'),k[2])
    p=pair(ck,v); return T('_Rb_tree',k,p,U(T('_Select1st',p),S_),less(k),alloc(p)), p
CS=V('CCharString'); WS=V('CWideString')
def dtor(t): return mem('',t[1:],None,[],special='?1')
def Destroy(t): return tfn('_Destroy',[t],'X',[P(t)])
def Construct(t): return tfn('_Construct',[t,t],'X',[P(t),CR(t)])
def fill_n_u(t): return tfn('uninitialized_fill_n',[P(t),'I',t],P(t),[P(t),'I',CR(t)])
FT=U('__false_type',S_)
def fill_n_uu(t): return tfn('__uninitialized_fill_n',[P(t),'I',t],P(t),[P(t),'I',CR(t),CR(FT)])
def resize(t): return mem('resize',vec(t)[1:],'X',['I',CR(t)])
def mclear(t): return mem('_M_clear',vec(t)[1:],'X',[],cc='IAE')
def verase(t): return mem('erase',vec(t)[1:],P(t),[P(t),P(t)])
def tclear(k,v): return mem('clear',(tree(k,v)[0],S_),'X',[])
def tlb(k,v):
    t,p=tree(k,v); return mem('_M_lower_bound',(t,S_),P(U(T('_Rb_tree_node',p),S_)),[CR(k)],cc='ABE')
def allocate(t): return mem('allocate',alloc(t)[1:],P(t),['I',CP('X')])
if __name__=='__main__':
    from lib import *
    IP=lambda t:V(T('CIntelligentPointer',t))
    OW=set(SELF.values())
    import json
    A=U('AttackParticleAndEndPoints')
    tests=[Destroy(pair(CS,V('CSymbolInfo','CSymbolMap'))),dtor(pair(CS,V('CSymbolInfo','CSymbolMap'))),dtor(vec(CS)) ,resize(V('C4DVector')),verase(IP(V('CThing'))),mclear(IP(V('CThing'))),fill_n_uu(V('C4DVector')),fill_n_u(V(T('CDefPointer',C(V('CThingBaseDef'))))),tclear('K','J'),Construct(CS)]
    al=set(SELF.values())|{s for v in BIND.values() for _,s in v}|{s for v in BIND.values() for s,_ in v}
    for t in tests: print(t in al, t)
