// Behaviour test of ~CGlobalDef (0x00458A4F): seven member destructors in the retail order and at the retail offsets, then the base destructor.
// Each callee is a recording stand-in under its retail name.
#include "rebuild_abi.h"
#include <cstdio>

static int g_calls = 0;
static int g_kind[16];
static void* g_at[16];
static void Record(int kind, void* at) { if (g_calls < 16) { g_kind[g_calls] = kind; g_at[g_calls] = at; } ++g_calls; }

class CCharString { public: CCharString(); ~CCharString(); void* PStringData; };
CCharString::CCharString() { }
CCharString::~CCharString() { Record(4, this); }                                          // 0x0099EAE0
// The row's unit also holds the constructor and the vftable; what those name is defined here and never called.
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
CParentDefClassBase::~CParentDefClassBase() { Record(5, this); }                          // 0x00430300
namespace NSpeechGainManager { class CDialogueLayerDef; }
namespace std
{
    template <class T> class allocator;
    template <class T> struct less;
    template <class P> struct _Select1st;
    template <class A, class B> struct pair;
    template <class T, class A> class vector { public: ~vector(); };
    template <class K, class V, class S, class C, class A> class _Rb_tree { public: ~_Rb_tree(); };
}
typedef std::pair<const long, CCharString> CLongStringPair;
typedef std::vector<NSpeechGainManager::CDialogueLayerDef, std::allocator<NSpeechGainManager::CDialogueLayerDef> > CDialogueLayerVector;
typedef std::vector<CCharString, std::allocator<CCharString> > CStringVector;
typedef std::_Rb_tree<long, CLongStringPair, std::_Select1st<CLongStringPair>, std::less<long>, std::allocator<CLongStringPair> > CLongStringTree;
template <> CDialogueLayerVector::~vector() { Record(1, this); }                          // 0x0045322C
template <> CStringVector::~vector() { Record(2, this); }                                 // 0x00414EA0
template <> CLongStringTree::~_Rb_tree() { Record(3, this); }                             // 0x004543AF

class CDefClassBase;
class CGlobalDef { public: virtual ~CGlobalDef(); virtual unsigned long GetSizeofClass(); virtual void Copy(const CDefClassBase*); virtual void Transfer(CPersistContext&); };   // the destructor is the row
unsigned long CGlobalDef::GetSizeofClass() { return 0; }
void CGlobalDef::Copy(const CDefClassBase*) { }
void CGlobalDef::Transfer(CPersistContext&) { }

int main()
{
    static unsigned char blob[0x200];
    static const int kind[8] = { 1, 2, 3, 4, 4, 4, 4, 5 };
    static const unsigned long offset[8] = { 0x10c, 0x100, 0xf4, 0xac, 0x98, 0x94, 0x90, 0 };
    reinterpret_cast<CGlobalDef*>(blob)->CGlobalDef::~CGlobalDef();
    int bad = g_calls == 8 ? 0 : 1;
    for (int i = 0; i < 8 && !bad; ++i)
        if (g_kind[i] != kind[i] || g_at[i] != blob + offset[i]) bad = 2 + i;
    if (!bad) printf("OK_00458a4f\n");
    else printf("FAIL %d (%d calls)\n", bad, g_calls);
    return bad;
}
