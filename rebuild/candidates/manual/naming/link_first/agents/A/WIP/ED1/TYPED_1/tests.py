"""tests.py ROOT : behaviour tests of the CVectorMap rows (the row's own object, a recording std::sort) and of ~CGlobalDef"""
import os,sys,glob
root=sys.argv[1]; K=os.environ['KEEP']+'/TYPED_1/tests/'
KP='template <class K, class V> class CKeyPairCompareLess { public: bool Flag; };\n'
PU='''namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParamDesc { public: A First; B Second; };
template <class A, class B> class CParticleUpdateParameters { public:
    template <class T> class CParticleUpdateCCompareVector { public: bool Flag; };
    template <class T> class CParticleUpdateCCompareParamDesc { public: bool Flag; };
};
}
'''
UP='NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::'; PD='NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>'
X={'004d2600':('Sort','enum EConversationAttitude { ATTITUDE };\n'+KP,'float','EConversationAttitude','CKeyPairCompareLess<float, EConversationAttitude>'),
'005e3cb0':('Sort','enum EAnimComponent { COMPONENT };\nclass CAnimComponentBase;\ntemplate <class T> class CIVCountedPointer { public: T* Data; };\n'+KP,'EAnimComponent','CIVCountedPointer<CAnimComponentBase>','CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >'),
'00681420':('Sort','enum EReactionSpeechType { SPEECH };\n'+KP,'EReactionSpeechType','long','CKeyPairCompareLess<EReactionSpeechType, long>'),
'0076c180':('Sort','class C3DVector { public: float X, Y, Z; };\n'+PU,'unsigned long','C3DVector',UP+'CParticleUpdateCCompareVector<unsigned long>'),
'0076c360':('Update','class C3DVector { public: float X, Y, Z; };\n'+PU,'unsigned long','C3DVector',UP+'CParticleUpdateCCompareVector<unsigned long>'),
'0076c380':('Sort',PU,'unsigned long',PD,UP+'CParticleUpdateCCompareParamDesc<unsigned long>'),
'0076c6b0':('Update',PU,'unsigned long',PD,UP+'CParticleUpdateCCompareParamDesc<unsigned long>'),
'0086e090':('Update','class CRandomAppearanceMorph { public: class CSkeletalMorph { public: long Id; float Weight; }; };\n'+KP,'long','CRandomAppearanceMorph::CSkeletalMorph','CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>')}
T='''// Behaviour test of %(m)s (0x%(A)s) on the row's own object: std::sort gets the map's first and last element and its compare object, then the
// "needs sorting" flag at +0x0D is cleared%(x)s. std::sort is a recording stand-in under its retail name.
#include <cstdio>

%(p)snamespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class C> void __fastcall sort(I first, I last, C compare);
}
typedef %(k)s Key;
typedef %(v)s Value;
typedef %(c)s Compare;
typedef std::pair<Key, Value> Element;
template <class K, class V, class C> class CVectorMap { public:
    void Sort();
    void Update();
    std::pair<K, V>* Begin;      // +0x00
    std::pair<K, V>* End;        // +0x04
    std::pair<K, V>* Capacity;   // +0x08
    C Less;                      // +0x0C
    bool NeedsSorting;           // +0x0D
};
typedef CVectorMap<Key, Value, Compare> Map;
template <> void Map::%(m)s();   // the row

static int g_calls; static void* g_first; static void* g_last; static bool g_flag;
namespace std {
template <> void __fastcall sort<Element*, Compare>(Element* first, Element* last, Compare compare)
{
    ++g_calls; g_first = first; g_last = last; g_flag = compare.Flag;
}
}

int main()
{
    static unsigned char room[256];
    Element* elements = reinterpret_cast<Element*>(room);
    Map map;
    map.Begin = elements; map.End = elements + 3; map.Capacity = elements + 4; map.Less.Flag = true; map.NeedsSorting = true;
    map.%(m)s();
    if (g_calls != 1 || g_first != elements || g_last != elements + 3 || !g_flag || map.NeedsSorting) { printf("FAIL first\\n"); return 1; }
    map.Less.Flag = false;
    map.%(m)s();                 // the flag is clear now
    if (g_calls != %(n)d || map.NeedsSorting) { printf("FAIL second\\n"); return 1; }
    map.End = elements + 1; map.NeedsSorting = true;
    map.%(m)s();
    if (g_calls != %(n)d + 1 || g_last != elements + 1 || g_flag || map.NeedsSorting) { printf("FAIL third\\n"); return 1; }
    if (map.Begin != elements || map.Capacity != elements + 4) { printf("FAIL map\\n"); return 1; }
    printf("%(o)s\\n");
    return 0;
}
'''
import re
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def cat(a):
    b=ps[ps.index("Address = '%s'"%a):][:1500]; b=b[:b.index('}')]; return dict(re.findall(r"(\w+) = '([^']*)'",b))
for a,(m,p,k,v,c) in X.items():
    q=cat(a); o=[w for w in q.values() if 'PASS' in w or 'OK' in w or a in w]; pat=q.get('PassPattern','')
    if not pat: print(a,q); continue
    open(root+'/rebuild/tests/'+q['TestSource'],'w').write(T%dict(m=m,A=a.upper(),p=p,k=k,v=v,c=c,o=pat,n=1 if m=='Update' else 2,x=', all of it only when that flag is set' if m=='Update' else ''))
q=cat('00458a4f'); f='rebuild/tests/'+q['TestSource']; import subprocess
t=subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True).stdout
for o,n in (('class CGlobalDef;\n',''),('extern "C" void __fastcall CGlobalDef_dtor(CGlobalDef* thisptr);\n','class CGlobalDef { public: virtual ~CGlobalDef(); };                                        // the row\n'),('CGlobalDef_dtor(reinterpret_cast<CGlobalDef*>(blob));','reinterpret_cast<CGlobalDef*>(blob)->CGlobalDef::~CGlobalDef();')): assert t.count(o)==1,o; t=t.replace(o,n)
o='class CParentDefClassBase { public: virtual ~CParentDefClassBase(); };\nCParentDefClassBase::~CParentDefClassBase()'; assert t.count(o)==1
t=t.replace(o,'''// The row's unit also holds the constructor and the vftable; what those name is defined here and never called.
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
class CDataInputStream; class CDataOutputStream; class CPersistContext; class CValidateDefinitionInitBase; class CDefString;
class CDefString { public: void* PStringData; };
class CIVCountedPointeeBase { public: virtual void Delete() const; };
void CIVCountedPointeeBase::Delete() const { }
class CResource { public:
    virtual void ResetDebugMemoryInUse(); virtual unsigned long GetDebugMemoryInUse() const; virtual void OnResourceLoadAborted();
    virtual bool CanAbortResourceLoad(long) const; virtual void OnResourceLoaded(); virtual bool IsResourceLoaded() const; virtual unsigned long GetUnloadableMemory() const;
};
void CResource::ResetDebugMemoryInUse() { }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::OnResourceLoadAborted() { }
bool CResource::CanAbortResourceLoad(long) const { return false; }
void CResource::OnResourceLoaded() { }
bool CResource::IsResourceLoaded() const { return false; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
class CDefClassBase { public:
    class CSubDefInfo;
    virtual void Validate(const CValidateDefinitionInitBase&, const CCharString&) const; virtual void PostTransfer(); virtual bool UnloadResource();
};
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }
void CDefClassBase::PostTransfer() { }
bool CDefClassBase::UnloadResource() { return false; }
typedef CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > CSubDefInfoMap;
class CParentDefClassBase { public:
    CParentDefClassBase(); virtual ~CParentDefClassBase();
    virtual CSubDefInfoMap* GetPSubDefInfoMap(); virtual void InternalLoadBinary(CDataInputStream&); virtual void InternalSaveBinary(CDataOutputStream&);
    virtual bool IsParentDef() const; virtual CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&); virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) const;
    virtual void RemoveSubDef(const CCharString&); virtual void AddSubDef(const CCharString&, long, long);
    virtual void SetInstantiationName(CDefString); virtual CDefString GetInstantiationName() const;
};
CParentDefClassBase::CParentDefClassBase() { }
CSubDefInfoMap* CParentDefClassBase::GetPSubDefInfoMap() { return 0; }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
bool CParentDefClassBase::IsParentDef() const { return true; }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CParentDefClassBase::SetInstantiationName(CDefString) { }
CDefString CParentDefClassBase::GetInstantiationName() const { CDefString none; none.PStringData = 0; return none; }
CParentDefClassBase::~CParentDefClassBase()''')
o='class CCharString { public: ~CCharString(); void* PStringData; };\n'; assert t.count(o)==1; t=t.replace(o,'class CCharString { public: CCharString(); ~CCharString(); void* PStringData; };\nCCharString::CCharString() { }\n')
o='class CGlobalDef { public: virtual ~CGlobalDef(); };'; assert t.count(o)==1
i=t.index(o); j=t.index('\n',i); t=t[:i]+'''class CDefClassBase;
class CGlobalDef { public: virtual ~CGlobalDef(); virtual unsigned long GetSizeofClass(); virtual void Copy(const CDefClassBase*); virtual void Transfer(CPersistContext&); };   // the destructor is the row
unsigned long CGlobalDef::GetSizeofClass() { return 0; }
void CGlobalDef::Copy(const CDefClassBase*) { }
void CGlobalDef::Transfer(CPersistContext&) { }'''+t[j:]
open(root+'/'+f,'w').write(t); print('9 tests')
