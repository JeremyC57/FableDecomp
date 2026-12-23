"""decide a name for each row of SHARED.tsv by rule; what no rule settles is printed"""
from treerule import *
import mangle as M
SH=tsv(ME+'/SHARED.tsv')
LIBDEL={'00bfe9bc','00c3c370'}
def tabs_of(a):
    C,Ts=xr(a); return [(t,k) for s,t,k in Ts if t]
def cls_of_table(t):
    r=tabs.A.get(t)
    if r: return re.match(r'\?\?_7(.*)6B',r[0]).group(1)
    return None
# class of a libpk table: the class whose own functions stand only in this table
slotrows=collections.defaultdict(set)
for v,ss in ABS.items():
    for s in ss:
        if pe.region(s)!='.text':
            t=table(s)
            if t: slotrows['%08x'%v].add(t[0])
GEN=re.compile(r'(^CClass_|^T$|^CLandscape|^CObject_)')
def cls_libpk(t):
    c=cls_of_table(t)
    if c: return c,'RTTI'
    v=collections.Counter(); k=0; w=t
    while k<40:
        x=pe.u32(w)
        if x is None or pe.region(x)!='.text' or (k and w in STO): break
        n=selfn.get('%08x'%x,'')
        try: cc=M.Wr().name(M.member(n)[2]) if n.startswith('?') else '@'
        except (M.Bad,IndexError,ValueError): cc='@'
        if cc!='@' and cc.endswith('@@') and slotrows['%08x'%x]=={t} and not GEN.search(cc[:-2]): v[cc]+=1+(n.startswith('??_G'))
        k+=1; w+=4
    if v: return v.most_common(1)[0][0],'the functions that stand only in this table'
    n=sorted(x for x in TN.get('%08x'%t,()) if not re.search(r'CScriptDefinitionManager|C3DAnimationUtil|SummonerFlame|??_7T@'.replace('??','\\?\\?'),x))
    e=[x for x in n if '%08x'%t in x]
    n=e or n
    if n: return re.match(r'\?\?_7(.*)6B',n[0]).group(1),'table name in the landed rows'
    return 'CVtable_%08x@@'%t,'no name: from the address'
def dd(a):
    """deleting destructor at a: (new name, evidence, destructor it calls, table)"""
    c=[x for x in calls(a) if not x.startswith('vt:')]
    k=next((i for i,x in enumerate(c) if x in LIBDEL),None)
    if k is None: return None
    d=c[0] if k==1 else None       # one destructor call, else the members are inlined
    ts=sorted({t for t,_ in tabs_of(a)})
    dn=selfn.get(d,'') if d else ''
    if ts:
        t=min(ts); cl,ev=cls_libpk(t)
        if ev!='RTTI' and dn.startswith('??1') and not dn.startswith('??1T@@'):
            cl=re.match(r'\?\?1(.*@@)[A-Z]',dn).group(1); ev='the destructor it calls, '+d
        return '??_G'+cl+'UAEPAXI@Z','slot %d of table %08x; class by %s'%(tabs_of(a)[0][1],t,ev),d,ts
    if dn.startswith('??1') and not dn.startswith('??1T@@'):
        m=re.match(r'\?\?1(.*@@)([A-Z])AE',dn)
        if m: return '??_G'+m.group(1)+('U' if m.group(2) in 'EMU' else 'Q')+'AEPAXI@Z','the destructor it calls, '+d+'; in no table',d,ts
    return None
R={}   # row -> (new, evidence, rule)
def isdd(n): return re.search(r'deleting_destructor|DeletingDestructor|^\?VecDel|^\?\?_G',n)
for r in SH:
    for a in r[3].split():
        if isdd(r[0]):
            x=dd(a)
            if x: R[a]=(x[0],x[1],'DD')
DD=dict(R)
for r in SH:
    for a in r[3].split():
        if r[0].startswith('??1CRetailTree_erase'):
            e=calls(a)[0]; en=BFIN.get(e,[None])[-1] or selfn[e]
            if '_M_erase@?$_Rb_tree' in en:
                try:
                    c=M.member(en)[2]; al=sorted(r[3].split())
                    if len(al)==2: R[a]=(M.dtor(c) if a==al[0] else M.dtor(M.assoc(c)),'calls _M_erase of this tree at %s; ~_Rb_tree lies below ~map/~set in all 58 landed pairs'%e,'TREE')
                except (M.Bad,IndexError,ValueError) as x: pass
# ~T rows: the class of the deleting destructor that calls them
for r in SH:
    if r[0]!='??1T@@QAE@XZ': continue
    for a in r[3].split():
        C,_=xr(a); g=[c for c,op in C if c in rows and calls(c)[:1]==[a] and any(x in LIBDEL for x in calls(c))]
        for c in g:
            x=dd(c)
            if x: R[a]=('??1'+x[0][4:].replace('EPAXI@Z','E@XZ'),'called by the deleting destructor %s, %s'%(c,x[1]),'D1'); break
def typed(a,old):
    c=[(n,h) for n,h in spells(a).items() if bl(n)!=bl(old)]
    good=[(n,h) for n,h in c if pdb.get(bl(n)) or ('@std@@' in n and not re.search(r'list_T_|CRetail|SElem|Unproven|value_type_',n))]
    return good
for r in SH:
    for a in r[3].split():
        if a in R: continue
        g=typed(a,r[0])
        if len(g)==1: R[a]=(g[0][0],'the name its callers use: '+(st(g[0][0]) or 'STLport form')+' in '+' '.join(sorted(set().union(*g[0][1].values()))[:3]),'CALLER')
        elif len(g)>1:
            p=[x for x in g if pdb.get(bl(x[0]))]
            if len(p)==1: R[a]=(p[0][0],'the name its callers use: '+st(p[0][0]),'CALLER')
if __name__=='__main__':
    n=collections.Counter(); left=[]
    for r in SH:
        for a in r[3].split():
            k=R[a][2] if a in R else 'OPEN'
            w='HOT' if a in HOT else who(a).split(':')[0]
            n[(k,w)]+=1
            if k=='OPEN' and w not in('HOT','B'): left.append((a,r[0]))
    for k,v in sorted(n.items()): print(v,k)
    open(ME+'/work/left.txt','w').write('\n'.join('%s\t%s'%x for x in left))
    print(len(left),collections.Counter(x[1][:60] for x in left).most_common(80))
    g=collections.Counter(v[0] for v in R.values()); print('doubles',[ (k,v) for k,v in g.items() if v>1][:30])
    # collisions with other landed rows
    col=[(a,v[0],rowsof.get(bl(v[0]))) for a,v in R.items() if [x for x in rowsof.get(bl(v[0]),[]) if x!=a and x not in R]]
    print('already the name of another row',len(col)); print('\n'.join(map(str,col[:40])))
