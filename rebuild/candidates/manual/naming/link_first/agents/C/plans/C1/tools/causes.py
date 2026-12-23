import re,os
ME=os.environ['S']+'/research/C1'
def G(f): return f.startswith('??_G')
def ownd(f): return '??1'+f[4:].split('@@UAEPAXI')[0]+'@@'
C={}
C['SPAWNBASE']=dict(sel=lambda t:t[0]=='??1CSpawnedFuncBase@@UAE@XZ',overlay=ME+'/hdr')
# script entity / script classes whose copy calls a declared destructor while the landed scalar deleting destructor has the implicit one
def sel_dtor(t): return G(t[0]) and '@NScript@@UAEPAXI' in t[0] and re.match(r'\?\?_GC\w+@C\w+@NScript@@|\?\?_GC[QV]\w*_\w+@NScript@@|\?\?_GC\w+@NScript@@',t[0]) and any(x.startswith(ownd(t[0])) for x in t[7].split()) and not any(x.startswith(ownd(t[0])) for x in t[8].split()) and not re.match(r'\?\?_GCIsThing',t[0])
def edit_dtor(a,s,fs):
    n=0
    for f in fs:
        x=f[4:].split('@')[0]
        s,k=re.subn(r'[ \t]*(?:virtual[ \t]+)?~'+x+r'[ \t]*\([ \t]*(?:void)?[ \t]*\)[ \t]*;[ \t]*(?://[^\n]*)?\n?','',s); n+=k
        if not k: return None
    return s
C['SCRIPTDTOR']=dict(sel=sel_dtor,edit=edit_dtor)
C['LEVELBASE']=dict(sel=lambda t:'??_G?$CLevelScriptBase@' in t[0],edit=lambda a,s,fs:'#define FABLE_RETAIL_CLEVELSCRIPTBASE\n'+s if 'FABLE_RETAIL_CLEVELSCRIPTBASE\n' not in s else None)
# --- late bodies: an inline body placed after the row's function: VC7.1 calls it in the function above and expands it in the compiler-made copies at the end of the unit
CPDTOR='''template<> inline CCountedPointer<%s>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
'''
def app(txt): return lambda a,s,fs: s.rstrip()+'\n'+txt
C['MOVIE_LATE']=dict(sel=lambda t:t[0] in('??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z','??1CScriptGameResourceObjectMovieBase@@UAE@XZ') and '??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase' in t[7],edit=app(CPDTOR%'CScriptGameResourceObjectMovieBase'))
C['THING_LATE']=dict(sel=lambda t:t[0]=='??_GCScriptThing@@UAEPAXI@Z' and '??1CScriptThing' in t[7],edit=app('inline CScriptThing::~CScriptThing() { }\n'))
def leafname(a,s):
    m=re.search(r'^//\s*Leaf:\s*(\S+)',s,re.M); l=m[1] if m else ''
    if l.startswith('??0'): return None
    if l.startswith('?'): return l[1:].split('@')[0]
    if l: return l
    from rig import CAT
    return CAT[a][0].rsplit('_',2)[1]
def wrap(a,s,pre,post):
    """pre before the row's own function, post after its closing brace at column 0 (or column of the definition)"""
    n=leafname(a,s)
    if not n: return None
    M=[m for m in re.finditer(r'^([ \t]*)(?!//|#|return|template)[^\n;={}]*\b'+re.escape(n)+r'\s*\([^\n;]*(?:\n[^\n;{}]*)?\)\s*(?:const)?\s*(?://[^\n]*)?\n?\s*\{',s,re.M) if '::' in m[0] or m[1]=='']
    if not M: return None
    m=M[-1]; e=re.compile(r'^'+m[1]+r'\}[^\n]*\n?',re.M).search(s,m.end())
    if not e: return None
    return s[:m.start()]+pre+s[m.start():e.end()]+('' if s[e.end()-1]=='\n' else '\n')+post+s[e.end():]
MOVDECL=r'^[ \t]*template[ \t]*<>[ \t]*CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer\(\);[^\n]*\n'
def movnat(a,s,fs):
    s,k=re.subn(MOVDECL,'',s,flags=re.M)
    s,k2=re.subn(r'#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50[^\n]*\n','',s)
    return s if k+k2 else None
selM=C['MOVIE_LATE']['sel']
C['MOVIE_NAT']=dict(sel=selM,edit=movnat)
def movdepth(n): return lambda a,s,fs: (lambda x: x and wrap(a,x,'#pragma inline_depth(%d)\n'%n,'#pragma inline_depth()\n'))(movnat(a,s,fs))
for n in(1,2,3): C['MOVIE_D%d'%n]=dict(sel=selM,edit=movdepth(n))
C['MOVIE_D1F']=dict(sel=selM,edit=movdepth(1),overlay=ME+'/hdrf')
for n in(20,35,50,60,68,80,90,110,140,200): C['MOVIE_T%d'%n]=dict(sel=selM,edit=movnat,flags=['/d2inlT%d'%n])
selA=lambda t:t[0] in('??_GCIsThingAlive@NScript@@UAEPAXI@Z','??1CIsThingAlive@NScript@@UAE@XZ')
PA='''#pragma inline_depth(1)
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
'''
TH='inline CScriptThing::~CScriptThing() { }\n'
def alive(thing):
    def f(a,s,fs):
        # drop any existing bodies of the predicate destructor and of ~CScriptThing outside classes; then the pair at the end
        s=re.sub(r'^[^\n/]*\bCIsThingAlive::~CIsThingAlive\(\)\s*\{\s*\}[^\n]*\n','',s,flags=re.M)
        if thing: s=re.sub(r'^[^\n/]*\bCScriptThing::~CScriptThing\(\)\s*\{\s*\}[^\n]*\n','',s,flags=re.M)
        if '"engine/CIsThingAlive.h"' not in s and 'class CIsThingAlive' not in s: return None
        s=s.replace('#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n','') if thing==2 else s
        return s.rstrip()+'\n'+(TH if thing else '')+PA
    return f
C['ALIVE_1']=dict(sel=selA,edit=alive(1))
C['ALIVE_2']=dict(sel=selA,edit=alive(2))
C['ALIVE_0']=dict(sel=selA,edit=alive(0))
def undef_body(s,cls,extra=''):
    """turn every inline body of ~cls in the row text into a declaration (in class) or drop it (out of class); returns text, had"""
    n=0
    pr=r'(?:#ifdef _MSC_VER\n)?#pragma inline_depth\(\d\)\n(?:#endif\n)?'
    po=r'(?:#ifdef _MSC_VER\n)?#pragma inline_depth\(\)\n(?:#endif\n)?'
    out=r'(?:template\s*<>\s*)?(?:inline|__forceinline|FABLE_FORCEINLINE)?[ \t]*(?:inline[ \t]+)?(?:NScript::)?'+cls+r'::~'+cls+r'\s*\(\s*\)\s*\{\s*\}[^\n]*\n'
    s,k=re.subn(r'^[ \t]*'+pr+r'[ \t]*'+out+po,'',s,flags=re.M); n+=k
    s,k=re.subn(r'^[ \t]*'+out,'',s,flags=re.M); n+=k
    s,k=re.subn(r'((?:FABLE_FORCEINLINE|__forceinline|inline)[ \t]+)?(virtual[ \t]+)?~'+cls+r'\s*\(\s*\)\s*\{\s*\}',lambda m:(m[2] or '')+'~'+cls+'();',s); n+=k
    return s,n
def pblock(c,q): return '#include "fable_compiler.h"\n#ifdef _MSC_VER\n#pragma inline_depth(1)\n#endif\nFABLE_FORCEINLINE %s%s::~%s() { }\n#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'%(q,c,c)
def hasclass(s,c): return re.search(r'\bclass\s+(?:__declspec\(novtable\)\s*)?'+c+r'\s*:',s) or '"engine/%s.h"'%c in s
def pred(c,vt=True,thing=True):
    def f(a,s,fs):
        s,n=undef_body(s,c)
        if thing: s,m=undef_body(s,'CScriptThing')
        if not vt: s=re.sub(r'^#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE[^\n]*\n','',s,flags=re.M); s=re.sub(r'class __declspec\(novtable\) CPredicateBase','class CPredicateBase',s)
        q='' if re.search(r'^class '+c,s,re.M) and not re.search(r'namespace NScript\s*\{[^}]*class '+c,s,re.S) else 'NScript::'
        return s.rstrip()+'\n'+(TH if thing else '')+pblock(c,q)
    return f
def selG(c): return lambda t:t[0] in('??_G%s@NScript@@UAEPAXI@Z'%c,'??1%s@NScript@@UAE@XZ'%c)
for n,c in(('AL','CIsThingAlive'),('CO','CIsThingConscious')):
    C[n+'_F']=dict(sel=selG(c),edit=pred(c)); C[n+'_FV']=dict(sel=selG(c),edit=pred(c,vt=False))
OD=r'^#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR[^\n]*\n'
def stbnat(a,s,fs):
    s,k=re.subn(OD,'',s,flags=re.M); return s if k else None
C['STB_NAT']=dict(sel=lambda t:t[0]=='??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z',edit=stbnat)
def impl(c,vt=True):
    U='#define FABLE_RETAIL_%s_IMPLICIT_DTOR\n'%c.upper()
    def f(a,s,fs):
        s,n=undef_body(s,c)                                            # row-side bodies become declarations
        s,k=re.subn(r'(?:virtual[ \t]+)?~'+c+r'\s*\(\s*\)\s*;[ \t]*(?://[^\n]*)?','',s)   # local class: no declaration
        if not vt: s=re.sub(r'^#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE[^\n]*\n','',s,flags=re.M); s=re.sub(r'class __declspec\(novtable\) CPredicateBase','class CPredicateBase',s)
        return U+s
    return f
for n,c in(('AL','CIsThingAlive'),('CO','CIsThingConscious')):
    C[n+'_I']=dict(sel=selG(c),edit=impl(c),overlay=ME+'/hdri'); C[n+'_IV']=dict(sel=selG(c),edit=impl(c,False),overlay=ME+'/hdri')
C['MOVIE_I']=dict(sel=lambda t:t[0]=='??1CScriptGameResourceObjectMovieBase@@UAE@XZ',edit=impl('CScriptGameResourceObjectMovieBase'),overlay=ME+'/hdri')
C['STB_I']=dict(sel=lambda t:t[0] in('??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ','??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z'),edit=impl('CScriptGameResourceObjectScriptedThingBase'),overlay=ME+'/hdri')
def both(a,s,fs):
    n=C['SCRIPTDTOR']['edit'](a,s,fs)
    if n is None: return None
    return C['LEVELBASE']['edit'](a,n,fs) or n
S48=set(l.split('\t')[0] for l in open(ME+'/tmp/trial_SCRIPTDTOR.tsv') if '\tSTILL\t' in l) if os.path.exists(ME+'/tmp/trial_SCRIPTDTOR.tsv') else set()
C['SDLB']=dict(sel=lambda t:t[2] in S48 and sel_dtor(t),edit=both)
J={}
if os.path.exists(ME+'/tmp/join.tsv'):
    for l in open(ME+'/tmp/join.tsv'):
        p=l.rstrip('\n').split('\t'); J[p[0],p[2]]=p[4]
def differs(t): return J.get((t[0],t[2]))!='same'
def ctorcls(f):
    m=re.match(r'\?\?0(\w+)@',f); return m and m[1]
def edit_scaf(a,s,fs):
    n=0
    for f in fs:
        c=ctorcls(f); k0=n
        # declaration (or inline body) inside the class, and the definition outside
        s,k=re.subn(r'(^[ \t]*(?:explicit[ \t]+)?)('+c+r')\s*\(((?:[^()]|\([^()]*\))*?)\)(\s*(?:;|:|\{))',lambda m:m[1]+'struct EmitVftable;   // scaffolding, not retail: a constructor of its own type emits the vftable, no copy of the real constructor\n    '+m[2]+'('+m[3]+', EmitVftable*)'+m[4],s,count=1,flags=re.M); n+=k
        s,k=re.subn(r'(\b'+c+r'::'+c+r'\s*\()((?:[^()]|\([^()]*\))*?)(\)\s*(?::|\{))',lambda m:m[1]+m[2]+', EmitVftable*'+m[3],s); n+=k
        if n==k0: return None
    return s
C['SCAFCTOR']=dict(sel=lambda t:t[0].startswith('??0C') and '?$' not in t[0].split('@')[0] and differs(t) and not re.match(r'\?\?0C(ArenaWave|Region|Cutscene|ParentDef|ScriptDefinition)',t[0]),edit=edit_scaf)
def dt(f): return re.match(r'\?\?(?:1|_G)(\w+)@',f)[1]
def edit_dtdecl(a,s,fs):
    n=0
    for c in {dt(f) for f in fs}:
        s,k=undef_body(s,c); n+=k
    return s if n else None
C['DTORDECL']=dict(sel=lambda t:re.match(r'\?\?(1|_G)C\w+@NScript@@UAE',t[0]) and differs(t) and not sel_dtor(t),edit=edit_dtdecl)
CM=r'(?:[ \t]*//[^\n]*\n|\s)*'
def edit_scaf(a,s,fs):
    for f in fs:
        c=ctorcls(f)
        s,k=re.subn(r'(^[ \t]*(?:explicit[ \t]+)?)('+c+r')\s*\(((?:[^()]|\([^()]*\))*?)\)('+CM+r'(?:;|:|\{))',lambda m:m[1]+'struct EmitVftable;   // scaffolding, not retail: a constructor of its own type emits the vftable, no copy of the real constructor\n    '+m[2]+'('+m[3]+', EmitVftable*)'+m[4],s,count=1,flags=re.M)
        if not k: return None
        s,k=re.subn(r'(\b'+c+r'::'+c+r'\s*\()((?:[^()]|\([^()]*\))*?)(\)'+CM+r'(?::|\{))',lambda m:m[1]+m[2]+', EmitVftable*'+m[3],s)
    return s

def edit_dtadd(a,s,fs):
    home={l.split('\t')[0]:l.split('\t')[1] for l in open(ME+'/tmp/copies.tsv')}
    for c in {dt(f) for f in fs}:
        m=re.search(r'\bclass[ \t]+(?:\w+::)*'+c+r'\s*:[^{;]*\{',s)
        if not m or re.search(r'~'+c+r'\s*\(',s): return None
        p=re.compile(r'public:[^\n]*\n').search(s,m.end()); i=p.end() if p else m.end()
        q='' if p else '\npublic:\n'
        s=s[:i]+q+'    virtual ~'+c+'();\n'+s[i:]
    return s
C['DTORADD']=dict(sel=C['DTORDECL']['sel'],edit=edit_dtadd)
# --- remaining `differs` copies: small text causes
HS={}   # cause -> rows
def rx(p,r,n=1,fl=re.M):
    def f(a,s,fs):
        s,k=re.subn(p,r,s,flags=fl); return s if k>=n else None
    return f
def seq(*F):
    def f(a,s,fs):
        for g in F:
            s=g(a,s,fs)
            if s is None: return None
        return s
    return f
def body2decl(name):
    """in-class body of a member function (balanced braces, after an optional comment) becomes a declaration"""
    def f(a,s,fs):
        m=re.search(name+r'\s*\([^()]*\)\s*(?:const)?',s)
        while m:
            i=m.end(); q=re.compile(CM).match(s,i).end()
            if s[q:q+1]=='{':
                d=0; j=q
                while 1:
                    d+={'{':1,'}':-1}.get(s[j],0); j+=1
                    if not d: break
                return s[:i]+';'+s[j:]
            m=re.compile(name+r'\s*\([^()]*\)\s*(?:const)?').search(s,i)
        return None
    return f
isf=lambda *p:(lambda t:any(re.match(q,t[0]) for q in p) and (differs(t)))
C['SUSPEND_STOP']=dict(sel=isf(r'\?SuspendableProcess@\?\$CSpawnedFunc'),edit=rx(r'(virtual void SuspendableProcess\(\) \{ \(PClass->\*Func\)\([^()]*\);)( \})',r'\1 StopRunning = true;\2'))
C['SUSPEND_DECL']=dict(sel=C['SUSPEND_STOP']['sel'],edit=body2decl('SuspendableProcess'))
C['LSB_VTABLE']=dict(sel=isf(r'\?\?0\?\$CLevelScriptBase'),edit=rx(r'struct __declspec\(novtable\) CLevelScriptBase','struct CLevelScriptBase'))
C['LSB_DECL']=dict(sel=C['LSB_VTABLE']['sel'],edit=rx(r'(CLevelScriptBase\(CScriptDataBase\* data, CGameScriptInterfaceBase& game\))\s*:[^{]*\{ *\}',r'\1;'))
C['STREQ_DECL']=dict(sel=isf(r'\?\?8\?\$CBasicString'),edit=body2decl('operator=='))
C['NE_DECL']=dict(sel=isf(r'\?\?9CCharString'),edit=body2decl('operator!='))
C['NE_BODY']=dict(sel=isf(r'\?\?9CCharString'),edit=rx(r'bool operator!=\(const CCharString& other\) const \{[^\n]*\}','bool operator==(const CCharString& other) const;\n    bool operator!=(const CCharString& other) const { return !(*this == other); }'))
gs=lambda t:t[0]=='?GetAsCharArray@CCharString@@QBEPBDXZ' and t[3]=='NAMES'
C['NULLCHAR']=dict(sel=gs,edit=rx(r'(const char\* GetAsCharArray\(\) const \{ return PStringData == 0 \? )(?:""|g_emptyLiteral_0129aaf4)( :[^\n]*\})',r'\1&NullChar\2\n    static const char NullChar;                          // 0x0129AAF4 ?NullChar@CCharString@@1DB'))
gp=lambda t:t[0].startswith('?GetPos@CScriptThing')
C['NULLCOORD']=dict(sel=gp,edit=rx(r'\b(?:g_ZeroPos|g_ZeroVector)\b','CScriptThing::NullCoord'))
C['DELDATA']=dict(sel=isf(r'\?DeleteData@'),edit=lambda a,s,fs:'#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY\n'+s)
C['ERASE_OUT']=dict(sel=isf(r'\?erase@\?\$vector'),edit=lambda a,s,fs:'#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE\n'+s)
C['MAPCTOR']=dict(sel=isf(r'\?\?0\?\$map@'),edit=rx(r'^([ \t]*)map\(\)\s*\{\s*\}',r'\1map();'))
C['PARENTDEF']=dict(sel=isf(r'\?\?0CParentDefClassBase'),edit=rx(r'struct __declspec\(novtable\) CParentDefClassBase','struct CParentDefClassBase'))
C['CUTDEF']=dict(sel=isf(r'\?\?0CCutsceneDef'),edit=edit_scaf)
C['COUNTER']=dict(sel=lambda t:t[0]=='??0CCounter@@QAE@XZ',edit=rx(r'\bg_pGameScriptInterface\b','pDSTGame'))
C['MAPCTOR']['edit']=rx(r'(^class map \{\npublic:\n(?:[ \t]*typedef[^\n]*\n)*)',r'\1    map();                                                               // called out of line, no copy\n')
def edit_scaf(a,s,fs,_c=None):
    A=lambda x:x+', EmitVftable*' if x.strip() else 'EmitVftable*'
    for f in fs:
        c=ctorcls(f)
        s,k=re.subn(r'(^[ \t]*(?:explicit[ \t]+)?)('+c+r')\s*\(((?:[^()]|\([^()]*\))*?)\)('+CM+r'(?:;|:|\{))',lambda m:m[1]+'struct EmitVftable;   // scaffolding, not retail: a constructor of its own type emits the vftable, no copy of the real constructor\n    '+m[2]+'('+A(m[3])+')'+m[4],s,count=1,flags=re.M)
        if not k: return None
        s,k=re.subn(r'(\b'+c+r'::'+c+r'\s*\()((?:[^()]|\([^()]*\))*?)(\)'+CM+r'(?::|\{))',lambda m:m[1]+A(m[2])+m[3],s)
    return s
C['CUTDEF']['edit']=edit_scaf; C['SCAFCTOR']['edit']=edit_scaf
C['NULLCHAR']['edit']=rx(r'(const char\* GetAsCharArray\(\) const \{ return PStringData == 0 \? )(?:""|g_emptyLiteral_0129aaf4)( :[^\n]*\})',r'\1&NullChar\2\nprotected:\n    static const char NullChar;                          // 0x0129AAF4 ?NullChar@CCharString@@1DB\npublic:')
C['NULLCOORD']['edit']=seq(rx(r'^extern const C3DVector (?:g_ZeroPos|g_ZeroVector);[^\n]*\n',''),rx(r'\b(?:g_ZeroPos|g_ZeroVector)\b','NullCoord'),rx(r'(^class CScriptThing : public CBaseClass \{ public:[^\n]*\n)',r'\1protected:\n    static C3DVector NullCoord;                          // 0x0143E8E0 ?NullCoord@CScriptThing@@1VC3DVector@@A\npublic:\n'))
C['COUNTER']['edit']=seq(rx(r'\bstruct GameCalls \{','class CGameScriptInterfaceBase { public: '),rx(r'\bGameCalls\b','CGameScriptInterfaceBase'),rx(r'\bg_pGameScriptInterface\b','pDSTGame'))
C['NOVT']=dict(sel=lambda t:t[2] in('00f29c50',) and differs(t),edit=lambda a,s,fs:None)
def eqmove(a,s,fs):
    m=re.search(r'    bool operator==\(const CBasicString& other\) const\n    \{.*?\n    \}\n',s,re.S)
    if not m: return None
    b=m[0].replace('CBasicString&','CCharString&'); s=s.replace(m[0],'')
    s=re.sub(r'(class CCharString : public CBasicString<char> \{\npublic:\n)',lambda k:k[1]+b,s); return s
C['STREQ_MOVE']=dict(sel=C['STREQ_DECL']['sel'],edit=eqmove)
def only(*A): return lambda t:t[2] in A and differs(t)
def one(a0,f): return dict(sel=only(a0),edit=f)
VEC=seq(rx(r'^template <class T> struct allocator \{.*?^template <class T> struct vector [^\n]*\n.*?^\};\n','#include "stlport/fable_containers.h"\n',fl=re.M|re.S),rx(r'(?<![:\w])vector<','std::vector<'),lambda a,s,fs:'#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n'+s)
def delctor(c): return rx(r'^(?:inline )?(?:NScript::)?'+c+r'::'+c+r'\s*\([^)]*\)[^{;]*\{\s*\}\n','')
NOD=lambda c:rx(r'[ \t]*(?:virtual[ \t]+)?~'+c+r'[ \t]*\([ \t]*\)[ \t]*;[ \t]*(?://[^\n]*)?\n?','')
C['V_CLASSVEC']=dict(sel=only('00dc24e0','00dfa020','00e0e760','00cef950'),edit=lambda a,s,fs:seq(VEC,LVT,NOD({'00dc24e0':'CQ_OakValeBanditRaidScript','00dfa020':'CQ_TraderConflictEvilScript','00e0e760':'CQ_UndeadRisingScript','00cef950':'CGameflowScript'}[a]))(a,s,fs))
LVT=lambda a,s,fs:s.replace('struct __declspec(novtable) CLevelScriptBase','struct CLevelScriptBase')
C['V_SCAFDROP']=dict(sel=only('00d835a0','00ea80a0'),edit=lambda a,s,fs:delctor({'00d835a0':'CQ_HeroSoulsMotherScript','00ea80a0':'CV_MazeResearchScript'}[a])(a,s,fs))
C['V_TELEPORT']=one('00cfa340',rx(r'^( *)CCharString   teleportTo;[^\n]*\n[^\n]*teleportMkr;[^\n]*\n',r'\1std::vector<CCharString> itemsCarried;                // +0x10 (landed ~TeleportData 0x00CDBC50, 28 bytes)\n'))
C['V_FIREHEART']=one('00f34160',rx(r'(^class CFireHeartPatternDef : public CDefClassBase \{[^\n]*\npublic:\n)',r'\1    virtual ~CFireHeartPatternDef();                    // the deleting destructor 0x00D34F60 calls it\n'))
C['V_REGIONDEF']=one('00f29c50',seq(lambda a,s,fs:edit_scaf(a,s,['??0CRegionScriptDef@@QAE@XZ']),rx(r'(^class CParentDefClassBase : public CDefClassBase \{[^\n]*\npublic:\n)',r'\1    CParentDefClassBase();                              // 0x00430370, called out of line\n')))
C['V_RELEASE']=one('00e12330',body2decl('void ReleaseData'))
C['V_MOVIEDTOR']=dict(sel=only('00d02b80','00d37530','00dc3fc0','00e1b1f0','00e7e640'),edit=rx(r'(^class CScriptGameResourceObjectMovieBase : public CBaseObject \{ public:[^\n]*\n)',r'\1    virtual ~CScriptGameResourceObjectMovieBase();      // 0x006E7B80\n'))
C['V_THINGDTOR']=dict(sel=only('00def6a0','00e9a5c0'),edit=rx(r'(^class CScriptThing : public CBaseClass \{ public:[^\n]*\n)',r'\1    virtual ~CScriptThing();               // 0x004AA840\n'))
C['V_WAVE_A']=one('00f25ca0',lambda a,s,fs:None)
def whole(defs,body):
    def f(a,s,fs):
        top=re.match(r'(?:[ \t]*//[^\n]*\n)*',s)[0]
        return top+''.join('#define %s\n'%d for d in defs.split())+body.strip()+'\n'
    return f
BS='FABLE_RETAIL_NSCRIPT FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CLEVELSCRIPTBASE FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE FABLE_RETAIL_BASE_OBJECT '
CT='''
NScript::%(c)s::%(c)s(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)%(i)s
{
}
'''
TM='''#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
'''
AL='''
inline NScript::%(c)s::%(c)s(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
CScriptBase* FABLE_FASTCALL NScript::%(c)s::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new %(c)s(data, game);
}
'''
H=lambda c:'#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n#include "stlport/fable_containers.h"\n#include "engine/%s.h"\n'%c
W={'00d12cb0':(BS+'FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_IMPLICIT_DTOR_PASS33',H('CQ_BountyHuntScript')+TM+CT%dict(c='CQ_BountyHuntScript',i='')),
'00d7c700':(BS+'FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CDEFSTRINGTABLE FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS',
 '#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n#include "engine/CHeroSoulsRoundDef.h"\n#include "engine/CHeroSoulsWaveDef.h"\n#include "engine/CQ_HeroSoulsArenaScript.h"\n'+TM+CT%dict(c='CQ_HeroSoulsArenaScript',i='')),
'00dc2570':(BS+'FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS',H('CQ_OpeningGraveyardSecretPassageScript')+CT%dict(c='CQ_OpeningGraveyardSecretPassageScript',i='')),
'00d84b50':(BS+'FABLE_RETAIL_CQ_HEROSOULSGUILDMASTERSCRIPT_ALLOC_DECLS FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY',H('CQ_HeroSoulsGuildmasterScript')+CT%dict(c='CQ_HeroSoulsGuildmasterScript',i='')),
'00e299f0':(BS+'FABLE_RETAIL_SCYTHE_INFO_PASS30 FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY',H('CQS_ScytheInfoScript')+CT%dict(c='CQS_ScytheInfoScript',i=''))}
C['W_CLASS']=dict(sel=only(*W),edit=lambda a,s,fs:whole(*W[a])(a,s,fs))
INC=lambda *h:(lambda a,s,fs:''.join('#include "%s"\n'%x for x in h)+s)
C['V_CLASSVEC2']=dict(sel=only('00dfa020','00e0e760','00cef950'),edit=lambda a,s,fs:'#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CCHARSTRING\n'+C['V_CLASSVEC']['edit'](a,s.replace('#define FABLE_RETAIL_NSCRIPT\n','').replace('class CCharString;\n',''),fs).replace('#include "stlport/fable_containers.h"','#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n#include "stlport/fable_containers.h"'))
# the arena wave definition: both rows take engine/CArenaWaveDef.h
WV='FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CDEFSTRINGTABLE FABLE_RETAIL_ARENA_WAVE_ASSIGNMENT_DECL_PASS29 FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE'
C['W_WAVE']=dict(sel=only('00f25ca0','00f25f50'),edit=lambda a,s,fs:whole(WV,'#include "engine/CArenaWaveDef.h"\n'+{'00f25ca0':'unsigned long CArenaWaveDef::GetSizeofClass()\n{\n    return sizeof(CArenaWaveDef);\n}','00f25f50':'void CArenaWaveDef::Copy(const CDefClassBase* other)\n{\n    *this = *static_cast<const CArenaWaveDef*>(other);\n}'}[a])(a,s,fs))
def decl_alloc(c):  # the shared header lacks Alloc: declare it through the header's opt-in when there is one
    return None
W2={'00dbf190':(BS+'FABLE_RETAIL_CQ_OAKVALEBANDITRAIDSCRIPT_CTORS','CQ_OakValeBanditRaidScript','c'),
'00df5c90':(BS+'FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTORS','CQ_TraderConflictEvilScript','c')}
C['W_NEEDCTOR']=dict(sel=only(*W2),edit=lambda a,s,fs:whole(W2[a][0],'#include "engine/CScriptThing.h"\n' and H(W2[a][1])+(TM if a=='00df5c90' else '')+CT%dict(c=W2[a][1],i=''))(a,s,fs),overlay=ME+'/hdrc')
C['V_CLASSVEC3']=dict(sel=only('00dfa020','00e0e760'),edit=lambda a,s,fs:'#define FABLE_RETAIL_CLEVELSCRIPTBASE\n'+C['V_CLASSVEC2']['edit'](a,s,fs))
C['V_ESCORT']=one('00e0af60',lambda a,s,fs:'#define FABLE_RETAIL_CLEVELSCRIPTBASE\n'+(NOD('CQ_TraderEscortScript')(a,s,fs)))
C['V_ESCORT']['edit']=lambda a,s,fs:'#define FABLE_RETAIL_CLEVELSCRIPTBASE\n'+NOD('CQ_TraderEscortScript')(a,s.replace('class CCharString { public: void* PStringData; CCharString(); };','class CCharString { public: void* PStringData; CCharString(); ~CCharString(); };'),fs)
_w=C['W_NEEDCTOR']['edit']
C['W_NEEDCTOR']['edit']=lambda a,s,fs:_w(a,s,fs).replace('#include "engine/CScriptThing.h"\n','#include "engine/CScriptThing.h"\n'+('inline CScriptThing::CScriptThing() { }\n' if a=='00dbf190' else ''))
C['COUNTER']['edit']=seq(rx(r'^extern GameCalls\* g_pGameScriptInterface;[^\n]*\n','class CGameScriptInterfaceBase;\nextern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A\n'),rx(r'\bg_pGameScriptInterface\b','((GameCalls*)pDSTGame)'))
C['THINGCOPY']=dict(sel=lambda t:t[2] in('00d864b0',) and '??_GCIsThing' in t[0],edit=rx(r'\bScriptThingCopy\b','CScriptThing'))
C['V_RELEASE']['edit']=rx(r'(    void ReleaseData\(\)\n    \{\n.*?\n        \}\n)(    \}\n)',r'\1        Data = 0;\n        Info = 0;\n\2',fl=re.M|re.S)
W['00ea76e0']=(BS+'FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY',H('CV_MazeResearchScript').replace('#include "stlport/fable_containers.h"','#include "stlport/fable_map.h"')+CT%dict(c='CV_MazeResearchScript',i=''))
C['W_CLASS']['sel']=only(*W)
C['V_MDTOR']=dict(sel=only('00d02b80','00d37530','00dc3fc0','00e1b1f0','00e7e640'),edit=None)
_mz=W.pop('00ea76e0'); C['W_CLASS']['sel']=only(*W)
W2['00ea76e0']=('FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CTORS '+_mz[0],'CV_MazeResearchScript','c'); C['W_NEEDCTOR']['sel']=only(*W2); _w2=C['W_NEEDCTOR']['edit']
C['W_NEEDCTOR']['edit']=lambda a,s,fs:whole(W2[a][0],_mz[1].replace('#include "engine/CScriptThing.h"\n','#include "engine/CScriptThing.h"\ninline CScriptThing::CScriptThing() { }\n'))(a,s,fs) if a=='00ea76e0' else _w2(a,s,fs)
ORDER=['W_CLASS','W_NEEDCTOR','W_WAVE','V_CLASSVEC','V_CLASSVEC2','V_CLASSVEC3','V_ESCORT','V_TELEPORT','V_FIREHEART','V_REGIONDEF','V_RELEASE','V_SCAFDROP','V_THINGDTOR','V_MOVIEDTOR','SCRIPTDTOR','SDLB','SCAFCTOR','MAPCTOR','DTORADD','SUSPEND_STOP','SUSPEND_DECL','LSB_VTABLE','STREQ_MOVE','NULLCHAR','NULLCOORD','DELDATA','PARENTDEF','CUTDEF','COUNTER']
C['V_NOCASE']=dict(sel=lambda t:t[2]=='00ece460',edit=seq(rx(r'bool operator!=\(const CCharString& other\) const \{ return (_stricmp\([^\n]*\)) != 0; \}',r'bool EqualsCaseInsensitive(const CCharString& other) const { return \1 == 0; }'),rx(r'if \(arg != "NULL"\)','if (!arg.EqualsCaseInsensitive("NULL"))'),C['NULLCHAR']['edit']))
C['HOMECONV']=dict(sel=lambda t:t[2]=='00e54d10' and 'CConversation' in t[0],edit=None)
C['THINGCOPY']['edit']=lambda a,s,fs:s
ORDER.insert(ORDER.index('NULLCHAR'),'V_NOCASE')
C['THINGCOPY']['edit']=seq(rx(r'^struct ScriptThingCopy:CScriptThing[^\n]*\n',''),rx(r'\bScriptThingCopy\b','CScriptThing'))
