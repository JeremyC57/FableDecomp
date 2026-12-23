"""C++ virtual declarations of a class in retail's order. decls(cls, len of the base's table, set of slots) -> (lines, forward declarations, nested names, problems)"""
from model import *
ACC={1:'private',2:'protected',3:'public'}
def chain_of(n):
    """[n, base, ..., root] along offset 0, by PDB"""
    s,_=recs(n); o=[n]
    while True:
        b=[x[1] for x in BS[s].get(o[-1],[]) if x[0]==0]
        # the polymorphic base (the one with a table)
        b=[x for x in b if x in VT[s]] 
        if not b: return o
        o.append(b[0])
def slots_for(c,child):
    """slots of class c as retail keeps them (from its own table, else from the child's)"""
    o=RVT(c)
    if o: return o
    s,v=recs(c); cv=recs(child)[1]; a=PRIM.get(scope(child),[]); keep=align(child,a[0]) if len(a)==1 else None
    if keep is None: return None
    r=retail(a[0]); out=[]
    for j,i in enumerate(keep):
        if i<len(v): out.append(dict(k=j,addr='',rec=v[i],set=s,name=symof(s,v[i]) if v[i] else None,row=''))
    return out
def argtypes(s,t):
    T=ty(s); T.used=set(); return T
def one(sl,cls):
    """declaration text of one slot; used types"""
    s,it=sl['set'],sl['rec']; intro,own,nm,t,pure,made,acc=it; T=ty(s); T.used=set()
    if nm=='__vecDelDtor' or nm[0]=='~': return 'virtual ~%s()%s;'%(cls.split('::')[-1],' = 0' if pure else ''),set()
    if isinstance(t,tuple): return t[1]+(' = 0' if pure else '')+';',set(t[3])
    d=T.decl(nm,t,pure); return d,set(T.used)
def decls(cls,slots,nbase,want=None):
    """slots: all slots of cls; the class itself declares slots >= nbase and those whose owner is cls. want: extra slots to declare"""
    out=[];used=set();prob=[]
    mine=[x for x in slots if x['rec'] and (x['k']>=nbase or x['rec'][1]==cls or (want and x['k'] in want))]
    holes=[x['k'] for x in slots if not x['rec'] and x['k']>=nbase]
    if holes: prob.append('PDB has no function for slot '+','.join(map(str,holes)))
    i=0; seq=[]
    while i<len(mine):
        x=mine[i];j=i+1
        if x['k']>=nbase:
            while j<len(mine) and mine[j]['rec'][2]==x['rec'][2] and mine[j]['k']==mine[j-1]['k']+1: j+=1
        seq+=mine[i:j][::-1]; i=j
    acc=None
    for x in seq:
        try: d,u=one(x,cls)
        except (ValueError,KeyError) as e: prob.append('slot %d %s: %s'%(x['k'],x['rec'][2],e)); continue
        a=x['rec'][6] or 3
        if a!=acc: out.append(ACC[a]+':'); acc=a
        used|=u; out.append('    %-90s // slot %d%s'%(d,x['k'],('  0x'+x['addr'].upper()) if x['addr'] and x['addr']!='00bfea08' else ''))
    return out,used,prob
KW={'class','struct','enum','union'}
def tsplit(s):
    d=0;c='';o=[]
    for ch in s:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and d==0: o.append(c.strip());c=''
        else: c+=ch
    return o+[c.strip()]
def forwards(used,known=()):
    """(global / namespace forward declaration lines, {outer class: nested lines}, problems) for the types used in declarations"""
    out=set();nest=C.defaultdict(set);prob=set();todo=set(used);seen=set()
    cl=lambda q:any(q in D3 for D3 in FULL)
    while todo:
        k,n=todo.pop()
        if (k,n) in seen: continue
        seen.add((k,n)); tpl='<' in n
        base=n[:n.index('<')] if tpl else n
        parts=base.split('::'); 
        if tpl:
            args=tsplit(n[n.index('<')+1:n.rindex('>')]); ps=[]
            for a in args:
                a2=a.strip()
                if re.fullmatch(r'-?\d+|0x[0-9a-f]+',a2): ps.append('int'); continue
                ps.append('class')
                for m in re.finditer(r'(?:\w+::)*\w+(?:<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)?',re.sub(r'\bconst\b|\bvolatile\b','',a2)):
                    q=m.group(0)
                    if q.split('<')[0] in ('unsigned','long','int','short','char','bool','float','double','void','signed','wchar_t','__wchar_t','__int64','__fastcall','__cdecl','__stdcall','__thiscall'): continue
                    kk=KEY.get(q) or KEYB.get(q.split('<')[0]) or 'class'; todo.add((kk,q))
            line='template<%s> %s %s;'%(','.join(ps),k,parts[-1])
        else: line='%s %s;'%(k,parts[-1])
        # the outermost class among the qualifiers
        j=next((i for i in range(1,len(parts)) if cl('::'.join(parts[:i])) ),None)
        if j is not None:
            if len(parts)-j>1: prob.add('nested twice '+n); continue
            nest['::'.join(parts[:j])].add(line); continue
        for ns in reversed(parts[:-1]): line='namespace %s { %s }'%(ns,line)
        out.add(line)
    return sorted(out),nest,prob
FULL=[ty('Ego_r').p.full,ty('FableWin').p.full]
KEY={}
for s in ('FableWin','Ego_r'):
    P_=ty(s).p
    for i,(k,b) in P_.t.items():
        if k in(0x1504,0x1505,0x1506): KEY[P_._class(i)[1]]={0x1504:'class',0x1505:'struct',0x1506:'union'}[k]
        elif k==0x1507: KEY[b[12:].split(b'\0')[0].decode('latin-1')]='enum'
KEYB={}
for q_,k_ in KEY.items():
    if '<' in q_ and not re.search(r'>\s*::',re.sub(r'^[^<]*<.*>(?=[^<>]*$)','X>',q_)) and q_.endswith('>'):
        d_=0;top=0
        for c_ in q_:
            d_+=(c_=='<')-(c_=='>'); top+=(c_=='>' and d_==0)
        if top==1: KEYB[q_.split('<')[0]]=k_
