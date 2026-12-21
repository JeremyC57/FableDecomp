# small VC7.1 name mangler: types are strings (primitive codes) or tuples
# ('V'|'U'|'W4', [tok,...innermost first]) ; tok = 'name' or ('name',[targs]); ('P',cv,T) cv A/B ; ('Q',cv,T); ('R',cv,T); ('C',T) const template arg
class S:
    def __init__(s,n=()): s.n=list(n); s.p=[]
def tok(t,s):
    if isinstance(t,str):
        if t in s.n: return str(s.n.index(t))
        if len(s.n)<10: s.n.append(t)
        return t+'@'
    q=S([t[0]]); r='?$'+t[0]+'@'+''.join(ty(a,q) for a in t[1])+'@'
    if r in s.n: return str(s.n.index(r))
    if len(s.n)<10: s.n.append(r)
    return r
def qual(l,s): return ''.join(tok(t,s) for t in l)+'@'
def ty(t,s):
    if isinstance(t,str): return t
    k=t[0]
    if k in('V','U','W4'): return k+qual(t[1],s)
    if k in('P','Q','R'): return {'P':'P','Q':'Q','R':'A'}[k]+t[1]+ty(t[2],s)
    if k=='C': return '$$CB'+ty(t[1],s)
    raise KeyError(k)
def params(l,s):
    if not l: return 'X'
    o=''
    for t in l:
        m=ty(t,S()) ; key=repr(t)
        if key in s.p: o+=str(s.p.index(key)); continue
        r=ty(t,s); o+=r
        if len(r)>1 and len(s.p)<10: s.p.append(key)
    return o+'@'
def fn(name,cls,acc,ret,args):
    """name '?find' style: plain name, '?0','?1','?E'; or (name,[targs])"""
    s=S()
    if isinstance(name,tuple):
        q=S([name[0]]); h='??$'+name[0]+'@'+''.join(ty(a,q) for a in name[1])+'@'
    elif name.startswith('?'): h='?'+name
    else: h='?'+name+'@'; s.n.append(name)
    r=h+qual(cls,s)+acc
    if ret is None: r+='@'
    else:
        m=ty(ret,s); r+=('?A'+m if isinstance(ret,tuple) and ret[0] in('V','U','W4') else m)
    return r+params(args,s)+'Z'
std='std'
def st(n,*a): return ('U',[(n,list(a)),std])
def vt(n,*a): return ('V',[(n,list(a)),std])
def alloc(T): return vt('allocator',T)
def pair(a,b): return st('pair',a,b)
def cls(*n): return ('V',list(n))
def strct(*n): return ('U',list(n))
def enum(*n): return ('W4',list(n))
def rbmap(k,v): p=pair(('C',k),v); return [('_Rb_tree',[k,p,st('_Select1st',p),st('less',k),alloc(p)]),std]
def rbset(k): return [('_Rb_tree',[k,k,st('_Identity',k),st('less',k),alloc(k)]),std]
def mapc(k,v): p=pair(('C',k),v); return [('map',[k,v,st('less',k),alloc(p)]),std]
def cc(n): return ('V',[('CCountedPointer',[cls(n)])])
def ci(n): return ('V',[('CIntelligentPointer',[cls(n)])])
if __name__=='__main__':
    import pickle
    T=pickle.load(open('trk.pkl','rb')); own={v[0] for v in T.values()}|set(pickle.load(open('ps.pkl','rb')))
    p=pair(('C','K'),'J')
    chk=[fn('find',rbmap('K','J'),'QBE',('U',[('_Rb_tree_iterator',[p,st('_Const_traits',p)]),std]),[('R','B','K')]),
     fn('?1',rbmap(cls('CCharString'),cc('C3DSkeletalMorphTarget')),'QAE',None,[]),
     fn('?1',rbset(cls('CCharString')),'QAE',None,[]),
     fn('?0',mapc(cls('CCharString'),strct('MirroredCriminalStatus','CTCHeroStats')),'QAE',None,[]),
     fn('clear',[('_List_base',[ci('CThingAICreature'),alloc(ci('CThingAICreature'))]),std],'QAE','X',[]),
     fn('?0',[('_Deque_base',[cls('CSetTextInfo','CSubtitleRenderer'),alloc(cls('CSetTextInfo','CSubtitleRenderer'))]),std],'QAE',None,[('R','B',alloc(cls('CSetTextInfo','CSubtitleRenderer'))),'I']),
     fn(('__destroy_aux',[('P','A',cls('CAbilityButtonGuiDef'))]),[std],'YI','X',[('P','A',cls('CAbilityButtonGuiDef')),('P','A',cls('CAbilityButtonGuiDef')),('R','B',strct('__false_type',std))]),
     fn('?0',[('_List_base',[ci('CThing'),alloc(ci('CThing'))]),std],'QAE',None,[('R','B',alloc(ci('CThing')))])]
    for c in chk: print(c in own,c)
