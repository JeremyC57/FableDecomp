#include <cstdio>
// Behaviour test for COpinionDeedReactionDef::`scalar deleting destructor' @ 0x0047200D: reached through slot 0 of the class table.

static int g_member_dtor = 0;
static int g_main_dtor = 0;
static int g_deleted = 0;
static void* g_member = 0;
static void* g_freed = 0;

enum EOpinionAttitudeType { };
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public: vector(const vector&); ~vector(); void* Words[3]; };
template <> vector<EOpinionAttitudeType, allocator<EOpinionAttitudeType> >::vector(const vector&) { }   // 0x00471F97
template <> vector<EOpinionAttitudeType, allocator<EOpinionAttitudeType> >::~vector() { ++g_member_dtor; g_member = this; }   // 0x00472033
}
class CCharString;
class CDataInputStream;
class CDataOutputStream;
class CPersistContext;
class CValidateDefinitionInitBase;
class CDefString { public: unsigned long Position; };
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;

// The other functions of the class table. The test does not call them, the link needs them.
class CIVCountedPointeeBase { public: virtual void Delete() const; };
void CIVCountedPointeeBase::Delete() const { }
class CResource {
public:
    virtual bool CanAbortResourceLoad(long) const;
    virtual bool IsResourceLoaded() const;
    virtual unsigned long GetDebugMemoryInUse() const;
    virtual unsigned long GetUnloadableMemory() const;
    virtual void OnResourceLoadAborted();
    virtual void OnResourceLoaded();
    virtual void ResetDebugMemoryInUse();
};
bool CResource::CanAbortResourceLoad(long) const { return false; }
bool CResource::IsResourceLoaded() const { return false; }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
void CResource::OnResourceLoadAborted() { }
void CResource::OnResourceLoaded() { }
void CResource::ResetDebugMemoryInUse() { }
class CDefClassBase {
public:
    class CSubDefInfo;
    virtual bool UnloadResource();
    virtual void PostTransfer();
    virtual void Validate(const CValidateDefinitionInitBase&, const CCharString&) const;
};
bool CDefClassBase::UnloadResource() { return false; }
void CDefClassBase::PostTransfer() { }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }

class CParentDefClassBase {
public:
    typedef CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > CInfoMap;
    CParentDefClassBase(const CParentDefClassBase&);
    virtual ~CParentDefClassBase();
    virtual CDefString GetInstantiationName() const;
    virtual void SetInstantiationName(CDefString);
    virtual void AddSubDef(const CCharString&, long, long);
    virtual void RemoveSubDef(const CCharString&);
    virtual CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&);
    virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) const;
    virtual bool IsParentDef() const;
    virtual void InternalSaveBinary(CDataOutputStream&);
    virtual void InternalLoadBinary(CDataInputStream&);
    virtual CInfoMap* GetPSubDefInfoMap();
    char Data[0x38];
};
CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase&) { }
CParentDefClassBase::~CParentDefClassBase()
{
     ++g_main_dtor;
}
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return true; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { }
CParentDefClassBase::CInfoMap* CParentDefClassBase::GetPSubDefInfoMap() { return 0; }

class COpinionDeedReactionDef : public CParentDefClassBase {
public:
    COpinionDeedReactionDef(const COpinionDeedReactionDef&);   // 0x00471F60, in the row's object: it sets the class table
    virtual ~COpinionDeedReactionDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> > Attitudes;   // +0x3C
    unsigned long Animation;
    unsigned long DialogueTag;
};
void COpinionDeedReactionDef::Transfer(CPersistContext&) { }
void COpinionDeedReactionDef::Copy(const CDefClassBase*) { }
unsigned long COpinionDeedReactionDef::GetSizeofClass() { return 0x50; }
static unsigned long g_source[0x20], g_storage[0x20];
void* __cdecl operator new(size_t) { return g_storage; }
void __cdecl operator delete(void* p)
{ ++g_deleted; g_freed = p; }

int main()
{
    const COpinionDeedReactionDef& source = *(const COpinionDeedReactionDef*)g_source;

    // flags & 1 == 0 : destruct but do NOT free
    COpinionDeedReactionDef* obj = new COpinionDeedReactionDef(source);
    obj->~COpinionDeedReactionDef();
    bool kept = g_member_dtor == 1 && g_main_dtor == 1 && g_deleted == 0 && g_member == (char*)obj + 0x3c;

    // flags & 1 == 1 : destruct AND free
    obj = new COpinionDeedReactionDef(source);
    delete obj;

    if (kept && g_member_dtor == 2 && g_main_dtor == 2 &&
        g_deleted == 1 && g_freed == (void*)obj)
    {
        std::printf("OK_SDD_0047200d\n");
    }
    else
    {
        std::printf("FAIL_0047200d\n");
    }
    return 0;
}
