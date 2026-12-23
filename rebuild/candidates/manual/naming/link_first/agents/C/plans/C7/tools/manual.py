"""manual.py: hand edits as literal replacements (row -> [(old,new)...]; each old must occur); proven by run.py like every other edit.
 bip(t,X list): one stand-in class whose members sit at 00a01b10 / b50 / b90 / c10 becomes the shared CBaseIntelligentPointer of engine/CIntelligentPointer.h"""
import re
from fixes import blank
M={}
M['0040fa20']=[('void TransferOut(CPersistContext* context, CCharString* out, C2DVector* value);','void TransferOut(CPersistContext& context, CCharString& out, C2DVector& value);'),('CPersistTraits<C2DVector>().TransferOut((&context), (&out), &value.ControlDirection)','CPersistTraits<C2DVector>().TransferOut(context, out, value.ControlDirection)')]
M['00485348']=[('CCharString& out, const C3DVector* value);','CCharString& out, C3DVector& value);'),('traits.TransferOut(context, out, Object);','traits.TransferOut(context, out, *(T*)Object);')]
M['006421f0']=[('CCharString& out, const T* value);','CCharString& out, T& value);'),('traits.TransferOut(context, out, Object);','traits.TransferOut(context, out, *(T*)Object);')]
M['00800430']=[('CCharString& out, T* value);','CCharString& out, T& value);'),('traits.TransferOut(context, out, TransferableValue);','traits.TransferOut(context, out, *TransferableValue);')]
M['006c7960']=[('void TransferOut(CPersistContext* context, CCharString* out, const C3DVector* value);','void TransferOut(CPersistContext& context, CCharString& out, C3DVector& value);'),('vectorTraits.TransferOut(context, out, &(*value)->Position)','vectorTraits.TransferOut(*context, *out, *(C3DVector*)&(*value)->Position)')]
M['009e7f00']=[('void TransferOut(CPersistContext* context, CCharString* out, T* value);','void TransferOut(CPersistContext& context, CCharString& out, T& value);'),('TransferOut(CPersistContext* context, CCharString* out, C2DVector* value)\n{','TransferOut(CPersistContext& context, CCharString& out, C2DVector& value)\n{'),('    *out +=','    out +='),('value->','value.')]
M['009e8110']=[('void TransferOut(CPersistContext* context, CCharString* out, const CRGBColour* value);','void TransferOut(CPersistContext& context, CCharString& out, CRGBColour& value);'),('TransferOut(CPersistContext* context, CCharString* out, const CRGBColour* value)\n{','TransferOut(CPersistContext& context, CCharString& out, CRGBColour& value)\n{'),('    *out +=','    out +='),('value->','value.')]
M['009fc160']=[('struct S { char pad[0x2c]; long fv; void AddExperience(long a); };\nvoid S::AddExperience(long a){ this->fv += a; }','class CResourceList { public: char _pad[0x2c]; unsigned long CurrentFrame; void IncrementFrameCounter(unsigned long frames); };   // CurrentFrame +0x2c (Ego_r.pdb)\nvoid CResourceList::IncrementFrameCounter(unsigned long frames){ CurrentFrame += frames; }')]
M['009fd0c0']=[('struct CResourceList_009fd0c0 {','class CResourceList { public:'),('void SetScene(long scene);   ','void IncrementFrameCounter(unsigned long frames);   '),('CResourceList_009fd0c0','CResourceList'),('.SetScene(','.IncrementFrameCounter(')]
M['009f3220']=[('class C2DVector { public:\n    float X;    // +0x00\n    float Y;    // +0x04\n    C2DVector() {} ','class CPixelFormat;\nclass C2DExtentsI { public:\n    long X;     // +0x00\n    long Y;     // +0x04\n    C2DExtentsI() {} '),('C2DVector __fastcall CopyC2DVector(const C2DVector& source, long unused)','class CSurface { public:\n    static C2DExtentsI __fastcall GetNextValidDimensions(const C2DExtentsI& extents, const CPixelFormat& format);\n};\n\nC2DExtentsI __fastcall CSurface::GetNextValidDimensions(const C2DExtentsI& source, const CPixelFormat&)')]
M['00885f50']=[('C2DExtentsI __fastcall GetSurfaceExtents(const C2DCoordI& size, const CPixelFormat& format);   // 0x009F3220\n',''),('    void Uninitialise();                            // 0x009F2E20\n','    void Uninitialise();                            // 0x009F2E20\n    static C2DExtentsI __fastcall GetNextValidDimensions(const C2DExtentsI& extents, const CPixelFormat& format);   // 0x009F3220\n'),('class C2DExtentsI { public: long X, Y; C2DExtentsI() { } };','class C2DExtentsI { public: long X, Y; C2DExtentsI() { } C2DExtentsI(long x, long y) : X(x), Y(y) { } };'),('GetSurfaceExtents(C2DCoordI(Width, Height)','CSurface::GetNextValidDimensions(C2DExtentsI(Width, Height)'),('class C2DCoordI { public: long X, Y; C2DCoordI(long x, long y) : X(x), Y(y) { } };\n','')]
M['009f8c10']=[('struct C009f8c10 { int x; void M(); };','class CProfileManager { public: int x; void Update(); };'),('void C009f8c10::M(){ }','void CProfileManager::Update(){ }')]
M['004189c2']=[('struct CSystemObjectF8 { void Update(); };','class CProfileManager { public: void Update(); };'),('CSystemObjectF8*','CProfileManager*'),('m_f8','ProfileManager')]
M['00a66750']=[('void __fastcall operator_delete(void* p){','class CMemoryAllocatorBase { public: static void __fastcall operator delete(void* p); };\nvoid __fastcall CMemoryAllocatorBase::operator delete(void* p){')]
M['00a66600']=[('void __fastcall ReleaseAllocator_00a66750(void* block);   //','class CMemoryAllocatorBase { public: static void __fastcall operator delete(void* block); };   //'),('{ ReleaseAllocator_00a66750(block); }','{ CMemoryAllocatorBase::operator delete(block); }')]
M['00a65c60']=[('class CMemoryAllocatorVariableSize\n{ public:','class CMemoryAllocatorBase { public: static void __fastcall operator delete(void* block); };   // 0x00A66750\nclass CMemoryAllocatorVariableSize\n{ public:'),('    void FreeSelf();                // @0x4c73b0\n',''),('        FreeSelf();','        CMemoryAllocatorBase::operator delete(this);'),('void Destroy();                 //','virtual ~CMemoryAllocatorVariableSize();   //'),('    Destroy();','    CMemoryAllocatorVariableSize::~CMemoryAllocatorVariableSize();')]
M['00a47ef0']=[('*','''#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CSteeringAgent;
typedef std::vector<const CSteeringAgent*, std::allocator<const CSteeringAgent*> > CAgentVector;   // CNavigatorExternalInterface::AgentLists 0x013D2834 (Ego_r.pdb)
template std::_List_base<CAgentVector*, std::allocator<CAgentVector*> >::~_List_base();
''')]
M['00a61d20']=[('*','''#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
struct IDirect3DQuery9;
class CBusyResourceManager { public:
    struct CPendingQuery { IDirect3DQuery9* Query; long Frame; };   // element of FreeQueoryObjects / PendingQueories (Ego_r.pdb)
};
template std::_List_base<CBusyResourceManager::CPendingQuery, std::allocator<CBusyResourceManager::CPendingQuery> >::~_List_base();
''')]
def _sort(elem,cmp,fwd,cmpdef,me):
    return "%s\nnamespace std {\ntemplate <class T1, class T2> struct pair;\ntemplate <class _RandomAccessIter, class _Compare> void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);\n}\n%s\ntypedef std::pair<%s> TElem;\n\nstruct %s {                    // CVectorMap: STLport vector, Compare, Dirty\n    TElem* _M_start;                     // +0x00\n    TElem* _M_finish;                    // +0x04\n    TElem* _M_end_of_storage;            // +0x08\n    %s Compare;    // +0x0c\n    bool   Dirty;                        // +0x0d\n    void Sort();\n};\n\nvoid %s::Sort()\n{\n    std::sort(_M_start, _M_finish, Compare);\n    Dirty = false;\n}\n"%(fwd,cmpdef,elem,me,cmp,me)
_CS='template <class T> class CCompareString { };'; _KP='template <class K, class V> class CKeyPairCompareLess { };'
M['00a73790']=[('*',_sort('CCharString, C3DDummyObject','CCompareString<C3DDummyObject>','class CCharString;\nclass C3DDummyObject;',_CS,'CVectorMap_T_00a73790'))]
M['00a73770']=[('*',_sort('CCharString, C3DHelperPoint','CCompareString<C3DHelperPoint>','class CCharString;\nclass C3DHelperPoint;',_CS,'CVectorMap_T_20_00a73770'))]
M['009e7ec0']=[('*',_sort('CCharString, CSymbolMap::CSymbolInfo','CCompareString<CSymbolMap::CSymbolInfo>','class CCharString;\nclass CSymbolMap { public: class CSymbolInfo; };',_CS,'CVectorMap_T_16_009e7ec0'))]
for a in('00a2e900','00a2e910','00a2e960','00a2e970'):
    f='Lower' if a in('00a2e900','00a2e960') else 'Upper'; o='HelperPoints' if a<'00a2e95' else 'DummyObjects'
    M[a]=[('    std::pair<K, V>* %sBound(const K& key) const;'%f,'    const std::pair<K, V>* %sBound(const K& key) const;'%f)]
for a in('00a6ca20','00a6ca80'): M[a]=[('const_iterator LowerBound(const K& key) const;','iterator LowerBound(const K& key);'),('const_iterator UpperBound(const K& key) const;','iterator UpperBound(const K& key);'),('ContainmentVolumes.UpperBound(','((TVolumeMap&)ContainmentVolumes).UpperBound('),('ContainmentVolumes.LowerBound(','((TVolumeMap&)ContainmentVolumes).LowerBound('),('typedef const','typedef std::pair<K, V>* iterator;\n    typedef const')]
M['00a6cbc0']=[('const_iterator LowerBound(const K& key) const;','iterator LowerBound(const K& key);'),('const_iterator it = LowerBound(key);','const_iterator it = const_cast<CVectorMap*>(this)->LowerBound(key);')]
M['00a42fb0']=[('*','class CLipSyncDataBankEntry { public:\n    class CData { public:\n        virtual void OnResourceLoaded();\n        void BuildLipSync();              // 0x00A42EA0\n    };\n};\nvoid CLipSyncDataBankEntry::CData::OnResourceLoaded() { BuildLipSync(); }\n')]
M['00a35310']=[('*','''class C3DHelperPoint;
namespace std {
template <class T1, class T2> struct pair;
template <class _RandomAccessIter, class _Compare> void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);
}
template <class K, class V> class CKeyPairCompareLess { };
class C3DHelperPoint { public: float Position[3]; long BoneIndex; };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
typedef std::pair<unsigned long, C3DHelperPoint> TElem;     // 20 bytes
struct CDrawBase;
struct CSetIllustratorAsDrawing {                    // the pre-allocated vector map: Compare, Elements, Size, Dirty
    CKeyPairCompareLess<unsigned long, C3DHelperPoint> Compare;   // +0
    TElem*        Elements;       // +4
    int           Size;           // +8
    bool          Dirty;          // +0xc
    void __fastcall operator()(CDrawBase* db);
};
void __fastcall CSetIllustratorAsDrawing::operator()(CDrawBase* db)
{
    std::sort(Elements, Elements + Size, Compare);
    Dirty = false;
}
''')]
_DP='namespace NProgressDisplay {\nvoid __fastcall DisplayProgress(const CCharString& text, float fraction, bool flag, bool flag2);   // 0x009E9F40\n}'
for a,q in(('00a01950',['void __fastcall DisplayProgress(const CCharString& text, bool flag, float fraction, bool flag2);   // 0x009E9F40']),('00a25530',['void __fastcall DisplayProgress(const CCharString&,bool,float,bool);']),('00a25e70',['void FABLE_FASTCALL DisplayProgress(const CCharString&, bool, float, bool);']),('00a262b0',['void __fastcall DisplayProgress(const CCharString& text, bool flag, float fraction, bool flag2);   // 0x009E9F40'])):
    M[a]=[(q[0],_DP)]+[('DisplayProgress("%s", false, -1.0f, false)'%s,'NProgressDisplay::DisplayProgress("%s", -1.0f, false, false)'%s) for s in {'00a01950':['Sound Bank: Init Symbols'],'00a25530':['Asset Wait: Mesh Stats'],'00a25e70':['Asset Wait: Mesh 1','Asset Wait: Mesh 2'],'00a262b0':['Asset Wait: Physics Mesh']}[a]]
for a,S_ in(('009c4120','SCriticalSection'),('009d6420','SCriticalSection'),('009d6490','CRITICAL_SECTION_Fable')):
    M[a]=[('CCriticalSectionLock(%s* section, bool tryOnly);'%S_,'CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool tryOnly);'),('CCriticalSectionLock lock(&CriticalSection, false);','CCriticalSectionLock lock(CriticalSection, false);'),('re:\\b%s\\b(?! +CriticalSection;)|\\b%s(?= +CriticalSection;)'%(S_,S_),'_RTL_CRITICAL_SECTION')]
for a in('00a66ac0','00a673a0'):
    c='CKeyboard' if a=='00a66ac0' else 'CMouse'
    M[a]=[('*','#define FABLE_RETAIL_%s\n#include "stlport/fable_containers.h"\n#include "engine/CBaseClass.h"\n#include "engine/CInputEvent.h"\n#include "engine/CMaintainedEvent.h"\n#include "engine/%s.h"\nvoid %s::SetHasInputFocus(bool) {}\n'%(c.upper(),c,c))]
M['00a42790']=[('*','#define FABLE_RETAIL_CBANKFILEASYNC_DATA\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS\nclass CDataInputStream;\nclass CCharString;\nclass CWideString;\n#include "engine/CLipSyncDataBank.h"\nunsigned long CLipSyncDataBank::GetDataFormatVersion()\n{\n    return 112;\n}\n')]
for a,x in(('00a81bc0','void __fastcall iter_swap(_ForwardIter1 __i1, _ForwardIter2 __i2);'),('009e6c80','void __fastcall iter_swap(_ForwardIter1 __a, _ForwardIter2 __b);')):
    M[a]=[('template <class _ForwardIter1, class _ForwardIter2>\n'+x,'template <class _Tp>\nvoid __fastcall swap(_Tp& __a, _Tp& __b);'),('iter_swap(__first, __last);','swap(*__first, *__last);')]
for a in('00a6ca20','00a6ca80'): M[a]+=[('template <class _T1, class _T2> class pair {\npublic:','template <class _T1, class _T2> struct pair {')]
M['00a6cbc0']+=[('template <class _T1, class _T2> class pair {\npublic:','template <class _T1, class _T2> struct pair {'),('    typedef const value_type* const_iterator;','    typedef value_type* iterator;\n    typedef const value_type* const_iterator;')]
M['00a42790']=[('*','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS\n#define FABLE_RETAIL_CBANKFILEASYNC_DATA\n#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY\n#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT\n#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS\n#define FABLE_RETAIL_LIPSYNC_BANK_DTOR\n#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CBankFile.h"\n#include "engine/CBankFileAsync.h"\n#include "engine/CResource.h"\n#include "engine/CResourceBank.h"\n#include "engine/CIVCountedPointer.h"\n#include "engine/EThreadedFilePriority.h"\n#include "engine/CLipSyncDataBank.h"\nunsigned long CLipSyncDataBank::GetDataFormatVersion()\n{\n    return 112;\n}\n')]
M['009f0e30']=[('*','#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_STLP_TREE_ERASE\n#define FABLE_RETAIL_STLP_TREE_ERASE_BODY\n#include "fable_string.h"\n#include "stlport/fable_map.h"\n\ntypedef std::map<CCharString, unsigned long> TNameToHandle;      // CCodeSectionManager::ShortNameToHandle / LongNameToHandle\ntemplate void TNameToHandle::erase(TNameToHandle::iterator);     // its base-class twin std::_Rb_tree<..>::erase is 0x009F0C40\n')]
for a in('00a7efe0','00a7f060'): M[a]=[('template <class _T1, class _T2> class pair {\npublic:','template <class _T1, class _T2> struct pair {')]
M['00a547c0']=[('class pair {\npublic:','struct pair {'),('class less {\npublic:','struct less {'),('template <class _Key, class _Value, class _Compare, class _Alloc>','template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>'),('_Rb_tree<_Key, _Value, _Compare, _Alloc>','_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>'),('struct _Rb_tree_node_base {','template <class _Pair> struct _Select1st { };\n\nstruct _Rb_tree_node_base {'),('template class _Rb_tree<CCharString, pair<const CCharString, long>, less<CCharString>, allocator<pair<const CCharString, long> > >;','template class _Rb_tree<CCharString, pair<const CCharString, float>, _Select1st<pair<const CCharString, float> >, less<CCharString>, allocator<pair<const CCharString, float> > >;   // C3DAnimationStats::TimingEvents')]
def apply(t,L):
    for o,n in L:
        if o=='*':         # new body under the kept leading comments
            K=[]
            for l in t.split('\n'):
                if l.startswith('//') and not l.startswith('// Leaf:'): K.append(l)
                elif l.strip() and not l.startswith('//') and not l.startswith('#include'): break
            t='\n'.join(K)+('\n' if K else '')+n; continue
        if o.startswith('re:'): t=re.sub(o[3:],n,t); continue
        if o not in t: raise ValueError('manual edit: text not found: '+o[:80])
        t=t.replace(o,n)
    return t
def match(b,i,o='(',c=')'):
    d=0
    for j in range(i,len(b)):
        d+=(b[j]==o)-(b[j]==c)
        if d==0: return j
    raise ValueError('unbalanced')
def bip(t,T,D):
    H={'00a01b10','00a01b50','00a01b90','00a01c10'}
    q=[(D(x[1]) or '',x[3]) for x in T if x[3] in H and x[0]=='use']; C=set(); meth={}
    for u,h in q:
        m=re.search(r'([\w:]+(?:<.*>)?)::(~?\w+)\(',u)
        if not m: raise ValueError('no class in '+u)
        C.add(m[1].split('::')[-1]); meth[h]=m[2]
    if len(C)!=1: raise ValueError('several stand-in classes: %s'%','.join(sorted(C)))
    C=C.pop(); N='CBaseIntelligentPointer'
    if '<' in C: raise ValueError('template stand-in '+C)
    b=blank(t); m=re.search(r'^[ \t]*(class|struct)\s+%s\b[^;{]*\{'%C,b,re.M)
    if not m: raise ValueError('no definition of '+C)
    e=match(b,m.end()-1,'{','}'); e=b.index(';',e)+1; body=b[m.end():e]
    if '{' in body: raise ValueError('inline members in '+C)
    if C!=N:      # a second local model of the same class: both go
        m2=re.search(r'^[ \t]*(class|struct)\s+%s\b[^;{]*\{'%N,b,re.M)
        if m2:
            e2=b.index(';',match(b,m2.end()-1,'{','}'))+1
            if '{' in b[m2.end():e2]: raise ValueError('inline members in '+N)
            z=t[m2.start():e2]
            if m2.start()<m.start(): t=t[:m.start()]+t[e:]; t=t[:m2.start()]+'struct %s {'%N+t[b.index('{',m2.start())+1:]; C1=C; t=re.sub(r'\b%s\b'%C1,N,t); C=N
            else: t=t[:m2.start()]+t[e2:]
            b=blank(t); m=re.search(r'^[ \t]*(class|struct)\s+%s\b[^;{]*\{'%C,b,re.M); e=b.index(';',match(b,m.end()-1,'{','}'))+1; body=b[m.end():e]
    ns=len(re.findall(r'\{',b[:m.start()]))-len(re.findall(r'\}',b[:m.start()]))
    if ns: raise ValueError(C+' sits in a scope')
    ret={}
    for d in re.finditer(r'([\w:<> ]+?[*&\s]+)(\w+)\s*\(([^)]*)\)',body): ret[d[2]]=(re.sub(r'^\s*(virtual|public:|private:)\s*','',d[1]).strip(),d[3])
    get,set_=meth.get('00a01b50','GetPItem'),meth.get('00a01b90','SetPItem')
    inc='' if 'engine/CIntelligentPointer.h' in b.replace('"','') or re.search(r'#include "engine/CIntelligentPointer\.h"',t) else '#ifndef FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#endif\n#include "engine/CIntelligentPointer.h"   // CBaseIntelligentPointer 0x00A01B10 / B50 / B90 / C10; was the local %s\n'%C
    if not inc and t.index('#include "engine/CIntelligentPointer.h"')>m.start(): raise ValueError('header behind the stand-in')
    rest=t[e:]; own=re.compile(r'\b%s\s*\(\s*\)\s*const\s*\{'%get)
    def calls(z,name,f):
        i=0; out=''
        while 1:
            k=re.compile(r'((?:\b\w+(?:\[[^\]]*\]|\(\))?\s*(?:\.|->|::)\s*)*)\b%s\s*\('%name).search(blank(z),i)
            if not k: return out+z[i:]
            c=match(blank(z),k.end()-1)
            if re.match(r'\s*(const\b|\{)',blank(z)[c+1:]) or own.search(blank(rest)) and '%s::'%N not in k[1] and '%s::'%C not in k[1] and name==get: out+=z[i:c+1]; i=c+1; continue      # a definition, or the derived class's own GetPItem
            out+=z[i:k.start()]+f(z[k.start():k.end()-1],z[k.end():c],k[1]); i=c+1
    if get in ret: rest=calls(rest,get,lambda h,a,o: '((%s)%s)'%(ret[get][0],h.replace(get,'GetPItem')+'()'))
    if set_ in ret: rest=calls(rest,set_,lambda h,a,o: h.replace(set_,'SetPItem')+'((CBaseObject*)(%s))'%a)
    for k,v in(('00a01c10',''),):
        if k in meth and not meth[k].startswith('~'): rest=re.sub(r'(->|\.)\s*%s\s*\(\s*\)'%meth[k],r'\1%s::~%s()'%(N,N),rest)
    t=t[:m.start()]+inc+rest.lstrip('\n')
    t=re.sub(r'(?<!was the local )\b%s\b'%C,N,t); t=re.sub(r'^(class|struct) %s;[^\n]*\n'%N,'',t,flags=re.M)
    return t
