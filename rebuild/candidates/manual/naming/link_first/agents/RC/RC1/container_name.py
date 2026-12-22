#!/usr/bin/env python3
"""container_name.py: name the container stand-ins of CLASSES_ALL.tsv from evidence; read-only on the repository.
Answers a row only when all five hold: (1) type bound to this address, (2) node / element size, (3) copy / destroy callee,
(4) FableWin.pdb spells the container, (5) an Ego_r member has the container type. Otherwise the row says what is missing.
usage: container_name.py [ALL.tsv] -> CONTAINER_NAMES.tsv ; container_name.py --selftest"""
import sys,re,csv,struct,pickle,collections,bisect
from lib1 import *
import mang
from mang import P,M,std,STD
LAY='../../wt_p2/ghidra_out/struct_layouts_egor.tsv'
PDB=pickle.load(open('pdb.pkl','rb'))
name=lambda a:names.get('%08x'%a,('',''))[0]
stat=lambda a:names.get('%08x'%a,('',''))[1]
MAL,FREE=0xbfea0e,0xbfea14
# ---- types -------------------------------------------------------------------------------------------------------------
PR={'C':('schar',1),'D':('char',1),'E':('uchar',1),'F':('short',2),'G':('ushort',2),'H':('int',4),'I':('uint',4),'J':('long',4),'K':('ulong',4),
    'M':('float',4),'N':('double',8),'X':('void',0),'_J':('__int64',8),'_K':('unsigned___int64',8),'_N':('bool',1),'_W':('wchar_t',2)}
def spell(t,top=0):
    k=t[0]
    if k=='prim': return PR[t[1]][0]
    if k=='cv': return spell(t[2])+('const' if t[1]=='B' else '')
    if k=='ptr': return spell(t[3])+('const' if t[2]=='B' else '')+('&' if t[1]=='A' else '*')+('const' if t[1]=='Q' else '')
    if k=='cls': return '::'.join(frag(f) for f in reversed(t[2]) if f!=STD)
    return '?fn'
def frag(f):
    if isinstance(f,str): return f
    return f[1]+'<'+','.join(str(a[1]) if a[0]=='c' else spell(a) for a in f[2])+'>'
def norm(s):
    s=s.replace('std::','').replace('_','').replace(' ','')
    for a,b in(('unsignedlong','ulong'),('unsignedchar','uchar'),('signedchar','schar'),('unsignedshort','ushort'),('unsignedint','uint'),('uint64','unsignedint64')):
        if not(a=='unsignedint' ): s=re.sub(r'(?<![A-Za-z])'+a+r'(?![a-z0-9])',b,s)
    return s
FLD=collections.defaultdict(list); SZ={}; HOLD=collections.defaultdict(set)
for l in open(LAY,errors='replace'):
    f=l.rstrip('\n').split('\t')
    if f[0]=='@STRUCT': SZ[norm(f[1])]=int(f[2])
    elif len(f)>=5:
        FLD[norm(f[0])].append((int(f[2]),norm(f[3]),f[4])); HOLD[norm(f[3])].add((f[0],f[4]))
DELTA={'vector':-4,'map':-4,'set':-4,'multimap':-4,'multiset':-4,'list':-8,'CArray':-4}
RET={'vector':12,'map':12,'set':12,'multimap':12,'multiset':12,'list':4,'CArray':12,'_Rb_tree':12}
def delta(n,seen=()):
    a=re.match(r'^(.*)\[(\d+)\]$',n); k=1
    if a: n=a.group(1); k=int(a.group(2))
    if n.endswith('*') or n in seen: return 0
    m=re.match(r'^(\w+)<',n)
    if m and m.group(1) in DELTA: return DELTA[m.group(1)]*k
    return k*sum(delta(t,seen+(n,)) for o,t,_ in FLD.get(n,()))
def al(t):
    if t[0]=='prim': return max(1,PR[t[1]][1])
    if t[0]=='cv': return al(t[2])
    if t[0]=='cls' and t[1]!='W4':
        f=t[2][0]
        if isinstance(f,tuple) and f[1]=='pair': return max(al(a) for a in f[2])
        s=FLD.get(norm(spell(t)),()); return 8 if any(x[1] in('unsignedint64','int64','double') for x in s) else 4 if s else 4
    return 4
def size(t):
    """retail size of a type, None when the layouts do not hold it"""
    k=t[0]
    if k=='prim': return PR[t[1]][1]
    if k=='cv': return size(t[2])
    if k in('ptr','fn') or k=='cls' and t[1]=='W4': return 4
    f=t[2][0]
    if isinstance(f,tuple):
        if f[1] in RET: return RET[f[1]]
        if f[1]=='pair':
            a,b=f[2]; x,y=size(a),size(b)
            if x is None or y is None: return None
            o=-(-x//al(b))*al(b); A=max(al(a),al(b)); return -(-(o+y)//A)*A
        if f[1]=='CDefPointer': return 4
        if f[1] in('CCountedPointer','CIntelligentPointer'): return 8
        if f[1]=='CIVCountedPointer': return 4
    n=norm(spell(t))
    if n in SZ and (SZ[n]>1 or FLD.get(n)): return SZ[n]+delta(n)
def alloc(t): return std('allocator',t,k='V')
def cont(kind,*a):
    if kind in('list','vector'): return (('t',kind,(a[0],alloc(a[0]))),STD)
    if kind in('_List_base','_Vector_base'): return (('t',kind,(a[0],alloc(a[0]))),STD)
    if kind=='CArray': return (('t','CArray',(a[0],)),)
def keyof(v,sel): return v if sel=='_Identity' else v[2][0][2][0]
def tree_from(c):
    """(value, selector, compare) of any landed _Rb_tree / map / set spelling, malformed argument lists repaired"""
    f=c[0]; a=f[2]
    def strip(t): return t[2] if t[0]=='cv' else ('ptr','P',t[2],t[3]) if t[0]=='ptr' and t[1]=='Q' else t
    if f[1]=='_Rb_tree':
        if len(a)<2: return
        v=a[1]; sel='_Select1st' if v[0]=='cls' and isinstance(v[2][0],tuple) and v[2][0][1]=='pair' and strip(v[2][0][2][0])==strip(a[0]) and v[2][0][2][0]!=a[0] else '_Identity'
        if len(a)>2 and a[2][0]=='cls' and isinstance(a[2][2][0],tuple) and a[2][2][0][1] in('_Select1st','_Identity'): sel=a[2][2][0][1]
        cmp_=a[3] if len(a)>3 and a[3][0]=='cls' else std('less',a[0]); return a[0],v,sel,cmp_
    if f[1] in('map','multimap'):
        K=a[0]; ck=('ptr','Q',K[2],K[3]) if K[0]=='ptr' else ('cv','B',K)
        return K,std('pair',ck,a[1]),'_Select1st',a[2] if len(a)>2 else std('less',K)
    return a[0],a[0],'_Identity',a[1] if len(a)>1 else std('less',a[0])
def tree_c(t):
    K,v,sel,c=t; v=v if v[0]!='cls' or not isinstance(v[2][0],tuple) or v[2][0][1]!='pair' else ('cls','U',v[2])
    return (('t','_Rb_tree',(K,v,std(sel,v),c,alloc(v))),STD)
def map_c(t,kind):
    K,v,sel,c=t
    if sel=='_Identity': return (('t',kind,(K,c,alloc(v))),STD)
    v=('cls','U',v[2]); return (('t',kind,(K,v[2][0][2][1],c,alloc(v))),STD)
def cref(t): return ('ptr','A','B',('ptr','Q')+t[2:] if t[0]=='ptr' else t)
# decorated names of members
def mk(c,m,q,ret=None,args=(),ctor=None):
    x=M(); r=('??'+ctor+x.name(c)) if ctor else '?'+x.frag(m)+x.name(c)
    if ctor=='1': return r+'QAE@XZ'
    r+=q+('@' if ctor=='0' else x.type(ret) if ret else 'X'); ty=[]
    if not args: return r+'XZ'
    for a in args:
        if a in x.types: r+=str(x.types.index(a)); continue
        e=x.type(a); r+=e
        if len(e)>1 and len(x.types)<10: x.types.append(a)
    return r+'@Z'
def nm_of(kind,row,T):
    """kind: container base name; row: member; T: element type or tree tuple"""
    if kind in('list','_List_base'):
        c=cont(kind,T); nd=('ptr','P','A',std('_List_node',T))
        return {'ctor':lambda:mk(c,'','QAE',ctor='0',args=(cref(alloc(T)),)),'ctor0':lambda:mk(c,'','QAE',ctor='0'),'dtor':lambda:mk(c,'','',ctor='1'),
          'clear':lambda:mk(c,'clear','QAE'),'_M_create_node':lambda:mk(c,'_M_create_node','IAE',nd,(cref(T),))}[row]()
    if kind in('vector','CArray'):
        c=cont(kind,T); I=('prim','I'); pt=('ptr','P','A',T)
        return {'push_back':lambda:mk(c,'push_back','QAE',None,(cref(T),)),'resize2':lambda:mk(c,'resize','QAE',None,(I,cref(T))),'resize1':lambda:mk(c,'resize','QAE',None,(I,)),
          'erase1':lambda:mk(c,'erase','QAE',pt,(pt,)),'dtor':lambda:mk(c,'','',ctor='1')}[row]()
    if kind=='_Rb_tree':
        c=tree_c(T); K,v,sel,cm=T; v=c[0][2][1]; nd=('ptr','P','A',std('_Rb_tree_node',v)); it=std('_Rb_tree_iterator',v,std('_Nonconst_traits',v))
        if row=='insert_unique': return mk(c,'insert_unique','QAE',std('pair',it,('prim','_N')),(cref(v),)).replace('@@QAEU?$pair','@@QAE?AU?$pair',1)
        return {'ctor':lambda:mk(c,'','QAE',ctor='0',args=(cref(cm),cref(alloc(v)))),'dtor':lambda:mk(c,'','',ctor='1'),'clear':lambda:mk(c,'clear','QAE'),
          '_M_erase':lambda:mang.erase(c),'_M_copy':lambda:mk(c,'_M_copy','AAE',nd,(nd,nd)),'erase1':lambda:mk(c,'erase','QAE',None,(it,)),
          'op=':lambda:M_assign(c)}[row]()
    c=map_c(T,kind); return mk(c,'','QAE',ctor='0') if row=='ctor0' else mk(c,'','',ctor='1')
def M_assign(c):
    x=M(); r='??4'+x.name(c)+'QAEAA'; k=str(x.names.index(c[0])) if c[0] in x.names else '0'
    return r+'V%s1@ABV%s1@@Z'%(k,k)
def parse(n):
    try: return mang.cls_of(n)
    except Exception: return None
def isnew(n): return bool(re.search(r'Retail|Unproven|_00[0-9a-f]{6}|SElement|CElement\d|Owner_|@T@@',n))
# ---- image: instances --------------------------------------------------------------------------------------------------
from ex3 import shape
def rel(a,o): return (a+o+4+struct.unpack('<i',rd(a+o,4))[0])&0xffffffff
CT=re.compile(rb'\x56\x8b\xf1(?:\x6a(.)|\x68(....))\xc7\x06\x00\x00\x00\x00\xe8....\x89\x00\x89\x40\x04\x89\x06\x83\xc4\x04\x8b\xc6\x5e(\xc2\x04\x00|\xc3)',re.S)
DT=re.compile(rb'\x56\x8b\xf1\xe8(....)\x8b\x36\x85\xf6\x74.\x56\xe8(....)(?:\x83\xc4\x04|\x59)\x5e\xc3',re.S)
LC,LD={},{}      # list ctor -> element size ; clear+free destructor -> clear callee (list or tree)
for b,d,_ in secs:
    if b>0xf00000+0x400000: continue
    for m in CT.finditer(d): LC[b+m.start()]=(m.group(1)[0] if m.group(1) else struct.unpack('<I',m.group(2))[0])-8,m.end()-m.start()
    for m in DT.finditer(d):
        a=b+m.start(); t=(a+8+struct.unpack('<i',m.group(1))[0])&0xffffffff
        if (a+m.start(2)-m.start()+4+struct.unpack('<i',m.group(2))[0])&0xffffffff==FREE: LD[a]=t
bycl=collections.defaultdict(list)
for a in sorted(LD): bycl[LD[a]].append(a)
def body(a):
    s,c=shape(a); return s,[t for t in c if t not in(MAL,FREE,a)]
def first_ret(a):
    """callees of the function at a up to its first ret (the starts list can run functions together)"""
    r=[]; loop=0
    for i in md.disasm(rd(a,0x200),a):
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if i.mnemonic=='call' : r.append(t)
        if i.mnemonic=='ret': break
    return r
def end(a):
    for i in md.disasm(rd(a,0x400),a):
        if i.mnemonic=='ret':
            e=i.address+i.size
            while rd(e,1) in(b'\xcc',b'\x90'): e+=1
            return e
def elem_of_clear(cl):
    """element type of the list whose clear body is cl: (type, how)"""
    c=parse(name(cl)); own_=[t for t in first_ret(cl) if t not in(MAL,FREE)]
    if c and isinstance(c[0],tuple) and c[0][1] in('_List_base','list') and not isnew(name(cl)): return c[0][2][0],'landed name of clear 0x%08X'%cl
    for t in own_:
        d=parse(name(t))
        if d and re.match(r'^\?(\?1|ReleaseData@)',name(t)) and not isnew(name(t)):
            if d==('CBaseIntelligentPointer',): return None,'its value destructor is ~CBaseIntelligentPointer 0x%08X, shared by every CIntelligentPointer<T>'%t
            if len(own_)==1 or isinstance(d[0],tuple): return ('cls','V',d),'the only value destructor in clear 0x%08X is 0x%08X'%(cl,t)
    return None,('clear 0x%08X destroys several members and has no real name'%cl if own_ else 'clear 0x%08X destroys nothing and has no real name'%cl)
def reach(t,dep=0,seen=None):
    """classes held by value in t"""
    seen=set() if seen is None else seen
    if t[0]=='cv': return reach(t[2],dep,seen)
    if t[0]=='cls' and t[1]!='W4':
        f=t[2][0]
        if isinstance(f,tuple) and f[1]=='pair':
            for a in f[2]: reach(a,dep,seen)
        else: rs(norm(spell(t)),seen)
    return seen
def rs(n,seen):
    n=re.sub(r'\[\d+\]$','',n)
    if n in seen or n.endswith('*') or n in('float','long','ulong','int','bool','char','uchar'): return
    seen.add(n)
    for o,t,_ in FLD.get(n,()): rs(t,seen)
def ctn(k): return re.match(r'^(vector|list|map|set|multimap|CArray)<',k)
PTRS=re.compile(r'^(CCountedPointer<|CIntelligentPointer<|CDefPointer<|CIVCountedPointer<)')
def indirect(a):
    for i in md.disasm(rd(a,0x200) or b'',a):
        if i.mnemonic=='call' and not i.op_str.startswith('0x'): return True
        if i.mnemonic=='ret': return False
def value_check(t,cal,ind=False):
    """does the set of value callees fit type t -> (level, text); level 2 own, 1 member, 0 unknown, -1 none"""
    R=reach(t); me=norm(spell(t if t[0]!='cv' else t[2])); got=[]
    for c in cal:
        d=parse(name(c)); 
        if not d: continue
        n=norm(spell(('cls','V',d)))
        if n==me: return 2,'value callee 0x%08X is %s of the type itself'%(c,name(c)[:3])
        if n=='CBaseIntelligentPointer' and any(x.startswith('CIntelligentPointer<') for x in R): got.append(c); continue
        if n in R: got.append(c)
    if (ind or any(name(c).startswith('??3@') for c in cal)) and any(PTRS.match(x) for x in R) and all(name(c).startswith('??3@') for c in cal):
        return 1,'the value release is inlined (indirect call or operator delete), which fits the pointer class in the type'
    if got: return 1,'value callee 0x%08X belongs to a member of the type'%got[0]
    if not cal:
        triv=not any(ctn(x) or re.match(r'^(CCharString|CWideString|CCountedPointer<|CIntelligentPointer<|CDefPointer<|CIVCountedPointer<)',x) for x in R)
        return (-1,'no value callee, and the type needs none') if triv else (0,'no value callee, but the type needs a destructor')
    return 0,'value callee 0x%08X (%s) is not known to belong to the type'%(cal[0],name(cal[0])[:50])
def holders(c):
    s=norm(spell(('cls','V',c))); return sorted(HOLD.get(s,()))
OWN=collections.defaultdict(list)     # element spelling -> bodies with a real container name
for k,(n,*_) in names.items():
    if '?$list@' in n or '?$_List_base@' in n or '?$_Rb_tree@' in n or '?$vector@' in n[:60]:
        if isnew(n): continue
        c=parse(n)
        if c and isinstance(c[0],tuple) and c[0][2]:
            f=c[0]
            if f[1] in('list','_List_base','vector'): OWN[f[1].replace('_List_base','list')+norm(spell(f[2][0]))].append(int(k,16))
            elif f[1]=='_Rb_tree' and len(f[2])>1: OWN['t'+norm(spell(f[2][1]))].append(int(k,16))
def linked(addrs,hs):
    """a caller of one of the bodies that is a method of a holder class"""
    H={norm(h[0]) for h in hs}
    lv=set(addrs)
    for _ in range(2):
        nx=set()
        for a in lv:
            for s,k in calls.get(a,()):
                o=own(s); n=name(o); d=parse(n) if n and not isnew(n) else None
                if d and norm(spell(('cls','V',d))) in H: return '0x%08X %s calls 0x%08X'%(o,n[:70],a)
                if d and isinstance(d[0],tuple): nx.add(o)
        lv=nx-set(addrs)
    return ''
def pdb_has(c):
    s=mk(c,'','',ctor='1'); return s in PDB
def kind_of_tree(t):
    ks=[k for k in(('map','multimap') if t[2]=='_Select1st' else ('set','multiset')) if pdb_has(map_c(t,k))]; return ks
# ---- judge -------------------------------------------------------------------------------------------------------------
def judge(kind,row,T,src,sz,cal,grp,extra=(),ind=False):
    """sz: element size read from the image (None = not visible); cal: value callees (None = not visible)"""
    r=dict(name='',type='',ev=[src],miss=list(extra))
    if kind in('_Rb_tree','map'):
        v=T[1]; ks=kind_of_tree(T); r['type']='std::'+spell(('cls','V',tree_c(T)))
        hs=[h for k in(('map','multimap') if T[2]=='_Select1st' else ('set','multiset')) for h in holders(map_c(T,k))]
        okey='t'+norm(spell(v))
        if not ks: r['miss'].append('PDB spelling: FableWin.pdb has no map / set destructor of this type')
        elif len(ks)>1 : r['miss'].append('container kind: the PDB holds '+' and '.join(ks)); 
        else: r['ev'].append('FableWin.pdb spells std::'+ks[0]+' of it')
        if len(ks)>1 and kind=='_Rb_tree': r['miss'].pop(); r['ev'].append('FableWin.pdb spells '+' and '.join(ks))
        k2=(ks or ['map' if T[2]=='_Select1st' else 'set'])[0]
        r['name']=nm_of(k2 if kind=='map' else '_Rb_tree',row,T)
    else:
        v=T; c0=cont('list' if 'ist' in kind else kind,T); r['type']='std::'+spell(('cls','V',c0)) if kind!='CArray' else spell(('cls','V',c0)); hs=holders(c0)
        okey=('list' if 'ist' in kind else 'vector')+norm(spell(v))
        if pdb_has(c0): r['ev'].append('FableWin.pdb spells the destructor')
        else: r['miss'].append('PDB spelling: FableWin.pdb has no destructor of this container')
        r['name']=nm_of(kind,row,T)
    if isnew(r['name']): r['miss'].append('type: the landed name holds an invented part')
    z=size(v)
    if sz is None: r['miss'].append('size: no body of this instance shows it')
    elif z is None: r['miss'].append('size: Ego_r has no size for '+spell(v)[:60])
    elif z!=sz: r['miss'].append('size: image 0x%X, type 0x%X'%(sz,z))
    else: r['ev'].append('size 0x%X in the image and in the Ego_r layout'%sz)
    lk=linked(set(grp)|set(OWN.get(okey,())),hs)
    lv=-2
    if cal is None: r['miss'].append('value callee: no body of this instance shows it')
    else:
        lv,tx=value_check(v,cal,ind or any(indirect(g) for g in grp if g in ERS)); (r['ev'] if lv else r['miss']).append(tx if lv else 'value callee: '+tx)
    if not hs: r['miss'].append('holder: no Ego_r member has this type')
    else: r['ev'].append('Ego_r member '+', '.join('%s::%s'%h for h in hs[:2]))
    if not lk and hs:
        keys={norm(spell(('cls','V',c))) for c in ([map_c(T,k) for k in ('map','multimap','set','multiset') if (T[2]=='_Identity')==(k in('set','multiset'))] if kind in('_Rb_tree','map') else [c0])}
        ow=owners(grp)
        if ow and not any(keys&held(H) for H in ow): r['miss'].append('holder: the calling class %s does not hold this type'%next(iter(ow)))
    if lk: r['ev'].append(lk)
    elif lv in(-1,1): r['miss'].append('binding: nothing but the landed name ties this address to the type (no holder method calls it)')
    return r
def none(why,sz=None): return dict(name='',type='',ev=[],miss=[why] if isinstance(why,str) else why)
ERS=set(LD.values())|{e for a in LD.values() for e in first_ret(a) if e in first_ret(e)}
PC={}
for n in PDB:
    if re.match(r'^\?\?1\?\$(list|map|set|multimap|multiset|vector)@',n) and n.endswith('@std@@QAE@XZ'):
        c=parse(n)
        if c: PC[norm(spell(('cls','V',c)))]=c
def held(H,seen=None):
    """member types of a class, members of members included"""
    seen=set() if seen is None else seen
    for o,t,m in FLD.get(H,()):
        t=re.sub(r'\[\d+\]$','',t)
        if t not in seen: seen.add(t); held(t,seen)
    return seen
def owners(addrs,depth=3,lev=False):
    out=[]; r={}; lv=set(addrs); seen=set(addrs)
    for _ in range(depth):
        nx=set(); r={} if lev else r
        for a in lv:
            for s,k in calls.get(a,()):
                o=own(s)
                if o in seen: continue
                seen.add(o); n=name(o); d=parse(n) if n and not isnew(n) else None
                if d and isinstance(d[0],str) and norm(spell(('cls','V',d))) in FLD: r.setdefault(norm(spell(('cls','V',d))),(o,n))
                elif not d or isinstance(d[0],tuple) or isnew(n): nx.add(o)
        lv=nx; out.append(r)
    return out if lev else r
def holder_route(addrs,z,cal,kinds,ind=False):
    """the single container member of the calling classes that fits size and value callee"""
    if z is None: return None,'no body shows the element size, so a member cannot be picked'
    lv=owners(addrs,lev=True); fit={}
    if not any(lv): return None,'no caller is a method of a class with a layout'
    for H,(o,n),d in [(H,x,i) for i,ow in enumerate(lv) for H,x in ow.items()]:
        if fit and d>min(f[2] for f in fit.values()): break
        for off,t,m in FLD[H]:
            k=re.match(r'^(\w+)<',t)
            if k and k.group(1) in kinds and t in PC:
                c=PC[t]; v=c[0][2][0] if k.group(1) in('list','vector') else tree_from(c)[1]
                if z is not None and size(v)!=z: continue
                if cal is not None and value_check(v,cal,ind)[0]==0: continue
                fit.setdefault(t,(c,'member %s::%s of the calling class (0x%08X %s) is the only one that fits'%(H,m,o,n[:60]),d))
    if len(fit)==1: return next(iter(fit.values()))[:2]
    return None,('no member of the calling classes fits' if not fit else '%d members of the calling classes fit'%len(fit))
def TZ(a,cal):
    """erase(iterator) shows no size: 0 tells the route to compare the value callee only when it names the value class"""
    return None
# ---- rows --------------------------------------------------------------------------------------------------------------
def list_inst(cl):
    T,how=elem_of_clear(cl); cal=[t for t in first_ret(cl) if t not in(MAL,FREE)]
    z=None; prs=[]
    for d in bycl.get(cl,()):
        for q in(0x20,0x1d,0x30):
            if d-q in LC and end(d-q)==d: z=LC[d-q][0]; prs.append(d-q)
    if T is not None and how.startswith('the only value') and size(T) not in(None,z) and z is not None: T=None; how='clear 0x%08X destroys one 0x%X-byte member of a 0x%X-byte value'%(cl,size(('cls','V',('CCharString',))) or 4,z)
    if T is None:
        c,h=holder_route([cl]+bycl.get(cl,[])+prs,z,cal,('list',),indirect(cl))
        if c: T=c[0][2][0]; how=h
        else: how+='; '+h
    return T,how,cal,z,prs
def create_size(T):
    """element size from a _M_create_node / insert body with a real name for the same list"""
    for a in OWN.get('list'+norm(spell(T)),()):
        if name(a).startswith('?_M_create_node@'):
            m=re.search(rb'\x6a(.)(?:\xe8|\x5f|\x59)',rd(a,0x18) or b'')
            if m: return m.group(1)[0]-8
def is_list_clear(cl): 
    n=name(cl); return not('?$_Rb_tree@' in n or '_M_erase' in n)
def do_dtor(a):
    cl=LD[a]
    if not is_list_clear(cl) or tree_clear(cl): 
        t,how=tree_of_clear(cl)
        if not t: return none('type: '+how)
        z,cal=tree_facts(t,cl,a); tw=bycl[cl]
        if len(tw)==1: return judge('_Rb_tree','dtor',t,how,z,cal,[a,cl])
        k='_Rb_tree' if a==tw[0] else 'map'; r=judge(k,'dtor',t,how,z,cal,tw+[cl]); 
        if len(tw)>2: r['miss'].append('order: %d identical bodies'%len(tw))
        return r
    T,how,cal,z,prs=list_inst(cl); tw=bycl[cl]
    if T is None: return none('type: '+how)
    if z is None: z=create_size(T)
    ex=[] if len(tw)==2 else ['order: %d bodies over one clear'%len(tw)]
    return judge('_List_base' if a==tw[0] else 'list','dtor',T,how,z,cal,tw+prs+[cl],ex)
def tree_clear(cl):
    # clear body of a tree: tests the count and calls an erase, writes header +8 / +0xc
    return b'\x89\x40\x0c' in (rd(cl,0x40) or b'') and len(first_ret(cl))==1 and is_erase(first_ret(cl)[0])
def is_erase(e): return e in first_ret(e)
def tree_of_erase(e):
    c=parse(name(e))
    if c and isinstance(c[0],tuple) and c[0][1]=='_Rb_tree' and not isnew(name(e)):
        t=tree_from(c)
        if t: return t,'landed name of _M_erase 0x%08X'%e
    if e in MINE: return MINE[e],'RC1 proposal for _M_erase 0x%08X'%e
    return None,'_M_erase 0x%08X has no real name'%e
MINE={}
try:
    for f in csv.reader(open('PROPOSALS.tsv'),delimiter='\t'):
        for w in f[2:3]:
            m=re.match(r'^\?\?1\?\$_Rb_tree@',w)
            if m:
                a=int(f[0],16); e=[t for t in first_ret(a) if t!=FREE]
                if e: MINE[e[0]]=tree_from(parse(w))
except FileNotFoundError: pass
def tree_of_clear(cl):
    c=parse(name(cl))
    e=[t for t in first_ret(cl) if t!=FREE]
    if e:
        t,h=tree_of_erase(e[0])
        if t: return t,h
    if c and isinstance(c[0],tuple) and c[0][1]=='_Rb_tree' and not isnew(name(cl)): return tree_from(c),'landed name of clear 0x%08X'%cl
    ds=bycl.get(cl,[]); z=None; grp=[cl]+ds+e
    for ct in TC:
        if end(ct) in ds: z=tree_node(ct); grp.append(ct)
    for m,(ct,j) in MCT.items():
        if j in ds: grp+=[m,ct]; z=tree_node(ct) if z is None else z
    cal=[x for x in first_ret(e[0]) if x not in(FREE,e[0])] if e and is_erase(e[0]) else None
    k,h=holder_route(grp,z,cal,('map','set','multimap','multiset'),bool(e) and bool(indirect(e[0])))
    if k: return tree_from(k),h
    return None,'neither clear 0x%08X nor its _M_erase has a real name; %s'%(cl,h)
BASEZ={}
def tree_node(ct):
    """node size from a tree constructor: malloc in it or in the first callee"""
    for a in [ct]+[t for t in first_ret(ct)]:
        if a in(MAL,FREE): continue
        b=rd(a,0x30) or b''
        m=re.search(rb'(?:\x6a(.)|\x68(....))[^\xe8]{0,12}\xe8(....)',b,re.S)
        if m and (a+m.end(3)+struct.unpack('<i',m.group(3))[0])&0xffffffff==MAL: return (m.group(1)[0] if m.group(1) else struct.unpack('<I',m.group(2))[0])-16
def tree_facts(t,cl,a):
    """value size and value callees of a tree"""
    e=[x for x in first_ret(cl) if x!=FREE]; e=e[0] if e and is_erase(e[0]) else cl if is_erase(cl) else None
    cal=[x for x in first_ret(e) if x not in(FREE,e)] if e else None
    z=None
    for d in bycl.get(cl,[a]) if a in LD else [a]:
        for ct in list(TC):
            if end(ct)==d: z=tree_node(ct)
    if z is None:
        for x in OWN.get('t'+norm(spell(t[1])),()):
            if name(x).startswith(('??0?$_Rb_tree@','?_M_create_node@','??0?$_Rb_tree_base')):
                z=tree_node(x)
                if z is not None: break
    return z,cal
TCS=bytes.fromhex('56ff74240c8bf1e8'); TC={}
for b,d,_ in secs:
    i=d.find(TCS)
    while i>=0 and b<0x1200000: TC[b+i]=1; i=d.find(TCS,i+1)
MCT={}   # map constructor -> (tree constructor, destructor it is followed by)
MC=re.compile(rb'\x55\x8b\xec\x51\x56\x8d\x45\xff\x50\x8d\x45\xff\x50\x8b\xf1\xe8(....)\x8b\xc6\x5e\xc9\xc3(\xe9(....))?',re.S)
for b,d,_ in secs:
    if b<0x1200000:
        for m in MC.finditer(d):
            a=b+m.start(); t=(a+20+struct.unpack('<i',m.group(1))[0])&0xffffffff
            j=(a+m.end()-m.start()+struct.unpack('<i',m.group(3))[0])&0xffffffff if m.group(2) else None
            MCT[a]=(t,j)
T2M=collections.defaultdict(list)
for a,(t,j) in MCT.items(): T2M[t].append(a)
def tree_of_ctor(ct):
    """-> tree, how, destructor"""
    c=[]
    d=end(ct)
    if d in LD: c.append((d,'its destructor 0x%08X follows it'%d))
    for m in T2M.get(ct,()):
        j=MCT[m][1]
        if j in LD: c.append((j,'its map constructor 0x%08X is followed by the destructor 0x%08X'%(m,j)))
    ty={}
    for d,h in c:
        t,w=tree_of_clear(LD[d]); ty[LD[d]]=(t,w,d,h)
    if not ty: return None,'no destructor follows the constructor',None
    if len(ty)>1: return None,'the two neighbours give two trees',None
    t,w,d,h=next(iter(ty.values()))
    return t,(h+'; '+w) if t else w,d
def do_tctor(a):
    t,how,d=tree_of_ctor(a)
    if not t: return none('type: '+how)
    _,cal=tree_facts(t,LD[d],d); return judge('_Rb_tree','ctor',t,how,tree_node(a),cal,[a,d,LD[d]]+T2M.get(a,[]))
def do_mctor(a):
    ct,j=MCT[a]; t,how,d=tree_of_ctor(ct)
    if not t: return none('type: '+how)
    _,cal=tree_facts(t,LD[d],d); return judge('map','ctor0',t,how,tree_node(ct),cal,[a,ct,d,LD[d]])
def ctor_type(a):
    """list constructor directly followed by a list destructor"""
    d=end(a)
    if d in LD and is_list_clear(LD[d]) and not tree_clear(LD[d]): return d
def do_lctor(a):
    z=LC[a][0]; d=ctor_type(a); ex=[]
    if d is None:
        cand=[b for b in LC if b!=a and LC[b][0]==z and abs(b-a)<0x4000]
        if len(cand)==1 and ctor_type(cand[0]) is not None:
            d0=ctor_type(cand[0]); tw=bycl[LD[d0]]; hi=a>cand[0]
            if len(tw)==2 and (d0==tw[0])==hi: how='the only other constructor of node size 0x%X in the object, 0x%08X, stands directly before the destructor 0x%08X'%(z+8,cand[0],d0); base=not hi; d=d0
            else: return none('type: the only constructor of the same size nearby is on the wrong side')
        else:
            n=name(end(a)) if end(a) else ''
            m=parse(n) if re.match(r'^\?\?1\?\$(list|_List_base)@',n) and not isnew(n) else None
            if m:
                T=m[0][2][0]; return judge(m[0][1],'ctor',T,'its destructor 0x%08X follows it (landed name)'%end(a),z,[t for t in first_ret(end(a)) if t!=FREE],[a,end(a)])
            return none('type: %s; %d constructors of the same size nearby, none decides it'%('no list destructor follows it',len(cand)))
    else: how='the list destructor 0x%08X follows it directly'%d; base=d==bycl[LD[d]][0]
    if len(bycl[LD[d]])!=2: ex.append('order: %d bodies over one clear'%len(bycl[LD[d]]))
    T,h,cal,_,prs=list_inst(LD[d])
    if T is None: return none('type: '+h)
    return judge('_List_base' if base else 'list','ctor',T,how+'; '+h,z,cal,bycl[LD[d]]+prs+[LD[d],a],ex)
def find_callee(a,pat,n=0):
    for t in (body(a)[1] if n else first_all(a)):
        if re.match(pat,name(t)) and not isnew(name(t)): return t
def first_all(a):
    r=[];e=a+0x200
    for i in md.disasm(rd(a,0x200),a):
        if i.mnemonic=='call' and i.op_str.startswith('0x'): r.append(int(i.op_str,16))
        if i.mnemonic=='int3': break
        if i.mnemonic=='jmp' and i.op_str.startswith('0x') and not a<=int(i.op_str,16)<a+0x200: r.append(int(i.op_str,16))
    return r
def stride(a):
    b=rd(a,0x60)
    m=re.search(rb'\x83(?:\x46\x04|\xc0|\xc1|\xc2)(.)',b,re.S); return m.group(1)[0] if m else None
def do_vec(a,row):
    t=find_callee(a,r'^\?(_M_insert_overflow|_M_fill_insert|erase|resize)@\?\$vector@')
    cal=[x for x in first_all(a)]
    if t is None:
        bad=[x for x in cal if re.search('insert|Insert|resize|erase',name(x)[:40])]
        return none('type: '+('its growth callee 0x%08X has no real name'%bad[0] if bad else 'no callee names a vector'))
    T=parse(name(t))[0][2][0]; vc=[x for x in cal if x!=t and re.match(r'^\?\?[01]',name(x))]
    z=stride(a) if row=='push_back' else strides(t,T,a)
    if row!='push_back' and not vc: vc=[x for x in first_ret(t) if re.match(r'^\?\?[01]',name(x))]; 
    return judge('vector',row,T,'landed name of its callee 0x%08X (%s)'%(t,name(t).split('@')[0][1:]),z,vc,[a,t])
def magic(d):
    """signed division constant for d (Hacker's Delight)"""
    t=1<<31; anc=t-1-t%d; p=31; q1,r1=divmod(t,anc); q2,r2=divmod(t,d)
    while 1:
        p+=1; q1*=2; r1*=2
        if r1>=anc: q1+=1; r1-=anc
        q2*=2; r2*=2
        if r2>=d: q2+=1; r2-=d
        if not(q1<d-r2 or q1==d-r2 and r1==0): break
    return (q2+1)&0xffffffff
def strides(t,T=None,a=None):
    """element size of a vector body: the pointer difference is divided by it"""
    z=size(T)
    if not z: return None
    for x in(t,a):
        b=rd(x,min(max(sz(x),0x20),0x300)) or b''
        if z&(z-1)==0:
            k=z.bit_length()-1
            if k==0 or re.search(rb'\xc1[\xf8-\xff]'+bytes([k]),b): return z
        elif struct.pack('<I',magic(z)) in b or z%2==0 and struct.pack('<I',magic(z)>>1) in b: return z
def do_node(a):
    b=rd(a,0x40); m=re.search(rb'\x6a(.)\xe8',b); o=re.search(rb'\x8d\x4e(.)',b); 
    if not m or not o: return none('type: body is not a node constructor')
    off=o.group(1)[0]; z=m.group(1)[0]-off; c=[t for t in first_ret(a) if t!=MAL]
    d=parse(name(c[0])) if c else None
    if off==8:
        if not d or isnew(name(c[0])): return none('type: the copy constructor 0x%08X has no real name'%(c[0] if c else 0))
        return judge('list','_M_create_node',('cls','V' if not(isinstance(d[0],tuple) and d[0][1]=='pair') else 'U',d),'the copy constructor 0x%08X of the node value'%c[0],z,c,[a])
    if not d or isnew(name(c[0])): return none('type: tree node; the copy constructor 0x%08X has no real name'%(c[0] if c else 0))
    v=('cls','U' if isinstance(d[0],tuple) and d[0][1]=='pair' else 'V',d); K=d[0][2][0] if v[1]=='U' else None
    if K and K[0]=='cv' or K and K[0]=='ptr' and K[1]=='Q': K=K[2] if K[0]=='cv' else ('ptr','P',K[2],K[3]); t=(K,v,'_Select1st',std('less',K))
    else: t=(v,v,'_Identity',std('less',v))
    r=judge('_Rb_tree','dtor',t,'the copy constructor 0x%08X of the node value'%c[0],z,c,[a])
    x=M(); C=tree_c(t); V=C[0][2][1]; r['name']=mk(C,'_M_create_node','IAE',('ptr','P','A',std('_Rb_tree_node',V)),(cref(V),)); return r
def do_treefn(a,row):
    for p in(r'^\?_M_insert@\?\$_Rb_tree@',r'^\?(_M_copy|_M_create_node|_M_erase)@\?\$_Rb_tree@'):
        t=find_callee(a,p)
        if t: break
    if t is None:
        for x in first_all(a):
            if x in MINE: t=x; tr=MINE[x]; how='RC1 proposal for _M_erase 0x%08X'%x; break
        else: return none('type: no callee with a real _Rb_tree name')
    else: tr=tree_from(parse(name(t))); how='landed name of its callee 0x%08X (%s)'%(t,name(t).split('@')[0][1:])
    z=None;cal=None
    for x in OWN.get('t'+norm(spell(tr[1])),()):
        if name(x).startswith('?_M_erase@'): cal=[y for y in first_ret(x) if y not in(x,FREE)]
        if name(x).startswith(('??0?$_Rb_tree@','?_M_create_node@','??0?$_Rb_tree_base')) and z is None: z=tree_node(x)
    for e,t2 in MINE.items():
        if tr==t2: cal=[y for y in first_ret(e) if y not in(e,FREE)]
    return judge('_Rb_tree',row,tr,how,z,cal,[a,t])
def do_erase(a):
    t,h=tree_of_erase(a)
    if not t: return none('type: '+h)
    z,cal=tree_facts(t,a,a); return judge('_Rb_tree','_M_erase',t,h,z,cal,[a])
def do_clear(a):
    T,how=elem_of_clear(a)
    if T is None: T,how=list_inst(a)[:2]
    if T is None: return none('type: '+how)
    _,_,cal,z,_=list_inst(a); z=z if z is not None else create_size(T); return judge('_List_base','clear',T,how,z,cal,[a]+bycl.get(a,[]))
def row(a,cls):
    n=name(a)
    if a>=0x1200000: return none('type: exception table or unwind funclet, follows the name of its parent function')
    if cls.startswith(('PKCTR','CAutoMapOwner','CResourceMapOwner','CMorphable')): return none('type: libpk class, not an STL container; no PDB covers it')
    if a in LC: 
        if n.startswith('?Initialise'): return none('type: argument-less constructor or helper without a neighbour')
        return do_lctor(a)
    if a in TC: return do_tctor(a)
    if a in MCT: return do_mctor(a)
    if a in LD: return do_dtor(a)
    if '?Buynode@' in n: return do_node(a)
    if '?PushBack' in n: return do_vec(a,'push_back')
    if n.startswith('?resize@') or n.startswith('?Resize'):
        return do_vec(a,'resize2' if rd(a,2) and b'\xc2\x08\x00' in rd(a,0x80) else 'resize1')
    if n.startswith('?InsertUnique'): return do_treefn(a,'insert_unique')
    if n.startswith('??4CRetailTree'): return do_treefn(a,'op=')
    if n.startswith('?Copy@CRetailTree'): return do_treefn(a,'_M_copy')
    if n.startswith('?FreeTree'): return do_erase(a)
    if re.match(r'^\?clear',n,re.I) and is_list_clear(a): return do_clear(a)
    if n.startswith('?Erase_CRetailTree'):
        cal=[t for t in first_ret(a) if t not in(FREE,0x42a34e)]; k,h=holder_route([a],TZ(a,cal),cal,('map','set','multimap','multiset'))
        if k:
            t=tree_from(k); z=None
            for x in OWN.get('t'+norm(spell(t[1])),()):
                if name(x).startswith(('??0?$_Rb_tree@','?_M_create_node@','??0?$_Rb_tree_base')) and z is None: z=tree_node(x)
            return judge('_Rb_tree','erase1',t,h,z,cal,[a])
        return none('type: _Rb_tree::erase(iterator): value destructor 0x%08X; %s'%((cal+[0])[0],h))
    if 0: return none('type: _Rb_tree::erase(iterator): only the value destructor 0x%08X is visible'%([t for t in first_ret(a) if t not in(FREE,0x42a34e)]+[0])[0])
    if n.startswith('??1CRetailTree_erase'):
        e=[t for t in first_ret(a) if t!=FREE]; t,h=tree_of_erase(e[0])
        if t: 
            z,cal=tree_facts(t,e[0],a); r=judge('_Rb_tree','dtor',t,h,z,cal,[a,e[0]]); r['miss'].append('order: lone or third destructor body over this _M_erase, so it may be ~_Rb_tree, ~map or the destructor of an owner class'); return r
    return none('type: no rule for this body (%s)'%n.split('@')[0][:40])
def selftest():
    """rebuild landed names of each member from the parsed class only"""
    pats={r'^\?\?0\?\$_List_base@.*ABV':('_List_base','ctor'),r'^\?\?0\?\$list@.*QAE@ABV\?\$alloc':('list','ctor'),r'^\?\?1\?\$list@':('list','dtor'),r'^\?\?1\?\$_List_base@':('_List_base','dtor'),
     r'^\?clear@\?\$_List_base@':('_List_base','clear'),r'^\?_M_create_node@\?\$list@':('list','_M_create_node'),r'^\?push_back@\?\$vector@':('vector','push_back'),r'^\?resize@\?\$vector@.*AEXI@Z$':('vector','resize1'),
     r'^\?resize@\?\$vector@.*AEXI[^@].*@Z$':('vector','resize2'),r'^\?\?0\?\$_Rb_tree@.*ABU\?\$less':('_Rb_tree','ctor'),r'^\?\?0\?\$map@.*XZ$':('map','ctor0'),r'^\?\?1\?\$map@':('map','dtor'),r'^\?\?1\?\$_Rb_tree@':('_Rb_tree','dtor'),
     r'^\?_M_copy@\?\$_Rb_tree@':('_Rb_tree','_M_copy'),r'^\?_M_erase@\?\$_Rb_tree@':('_Rb_tree','_M_erase'),r'^\?insert_unique@\?\$_Rb_tree@.*pair@U\?\$_Rb':('_Rb_tree','insert_unique'),r'^\?\?4\?\$_Rb_tree':('_Rb_tree','op='),r'^\?erase@\?\$_Rb_tree@.*@@QAEXU\?\$_Rb_tree_iterator@.*[^0]@Z$':('_Rb_tree','erase1'),r'^\?clear@\?\$_Rb_tree@':('_Rb_tree','clear')}
    for p,(k,m) in pats.items():
        ok=[];bad=[]
        for a,(n,*_) in names.items():
            if re.match(p,n):
                c=parse(n)
                try: T=c[0][2][0] if k in('list','_List_base','vector') else tree_from(c); g=nm_of(k,m,T)
                except Exception as e: g=repr(e)
                (ok if g==n else bad).append((a,n,g))
        print('%-12s %-14s %4d same %3d differ'%(k,m,len(ok),len(bad)),('e.g. '+bad[0][0]+' '+bad[0][1][:200]+'\n      -> '+bad[0][2][:200]) if bad else '')
def positions():
    """how often do the position rules hold where another source decides"""
    g=b=0
    for a,(z,_) in LC.items():
        d=ctor_type(a)
        if d is None: continue
        T,_,_,_,_=list_inst(LD[d]); s=size(T) if T else None
        if s is None: continue
        if s==z: g+=1
        else: b+=1; print('  size differs %08x -> %08x image %x type %s %x'%(a,d,z,spell(T)[:70],s))
    print('list constructor directly before a destructor: node size agrees',g,'differs',b)
    lo=collections.Counter()
    for cl,v in bycl.items():
        for i,a in enumerate(v):
            m=re.match(r'^\?\?1\?\$(\w+)@',name(a))
            if m and not isnew(name(a)): lo[len(v),i,m.group(1)]+=1
    print('landed destructor names by place among the bodies over one clear',dict(lo))
    g=b=0
    for a in TC:
        d=end(a)
        if d in LD:
            t,_=tree_of_clear(LD[d]); s=size(t[1]) if t else None; z=tree_node(a)
            if s is None or z is None: continue
            if s==z: g+=1
            else: b+=1; print('  size differs %08x image %x type %x %s'%(a,z,s,spell(t[1])[:80]))
            c=parse(name(a))
    print('tree constructor directly before a destructor: node size agrees',g,'differs',b)
def blind():
    """holder route on instances whose type a real landed name already gives"""
    ok=bad=no=0; mm=0
    for cl,ds in bycl.items():
        c=parse(name(cl)) if name(cl) and not isnew(name(cl)) else None
        if tree_clear(cl):
            t,h=tree_of_clear(cl)
            if not t or 'landed' not in h: continue
            e=[x for x in first_ret(cl) if x!=FREE]; grp=[cl]+ds+e; z=None
            for ct in TC:
                if end(ct) in ds: z=tree_node(ct); grp.append(ct)
            for m,(ct,j) in MCT.items():
                if j in ds: grp+=[m,ct]; z=tree_node(ct) if z is None else z
            cal=[x for x in first_ret(e[0]) if x not in(FREE,e[0])]; k,h=holder_route(grp,z,cal,('map','set','multimap','multiset'),indirect(e[0]))
            got=norm(spell(tree_from(k)[1])) if k else None; want=norm(spell(t[1]))
        elif c and isinstance(c[0],tuple) and c[0][1] in('list','_List_base'):
            T,_,cal,z,prs=list_inst(cl); k,h=holder_route([cl]+ds+prs,z,cal,('list',),indirect(cl))
            got=norm(spell(k[0][2][0])) if k else None; want=norm(spell(c[0][2][0]))
        else: continue
        if got is None: no+=1
        elif got==want: ok+=1
        else: bad+=1; print('  holder route gives %s, landed %s at %08x'%(got[:90],want[:90],cl))
    print('holder route against landed names: same',ok,'differ',bad,'no answer',no)
if __name__=='__main__':
    if '--selftest' in sys.argv: selftest(); positions(); blind(); sys.exit()
    src=sys.argv[1] if len(sys.argv)>1 else 'ALL.tsv'
    R=[x for x in csv.DictReader(open(src),delimiter='\t') if x['family'].startswith('container stand-in') and x['link_rows']=='0']
    out=[]
    for x in R:
        for s in x['addresses'].split():
            a=int(s,16)
            r=row(a,x['class'])
            st='ANSWER' if not r['miss'] else 'PARTIAL' if r['name'] else 'NONE'
            out.append([s,x['class'],st,r['name'],r['type'],'; '.join(r['ev']),' | '.join(r['miss']),name(a)])
    taken=collections.Counter(o[3] for o in out if o[2]=='ANSWER')
    rev=collections.defaultdict(list)
    for k,v in names.items(): rev[v[0]].append(k)
    for o in out:
        if o[2]=='ANSWER' and (taken[o[3]]>1 or [k for k in rev.get(o[3],()) if k!=o[0]]):
            o[2]='PARTIAL'; o[6]='conflict: the name is also at '+' '.join([k for k in rev.get(o[3],()) if k!=o[0]]+[p[0] for p in out if p[3]==o[3] and p[0]!=o[0]])
    with open('CONTAINER_NAMES.tsv','w') as f:
        f.write('address\tclass\tresult\tproposed\ttype\tevidence\tmissing\tlanded\n')
        for o in out: f.write('\t'.join(o)+'\n')
    print(len(R),'classes',len(out),'rows',collections.Counter(o[2] for o in out))
    m=collections.Counter()
    for o in out:
        if o[2]!='ANSWER': m[o[2],' + '.join(sorted({p.split(':')[0] for p in o[6].split(' | ')}))]+=1
    for k,v in m.most_common(40): print(' ',v,k)
