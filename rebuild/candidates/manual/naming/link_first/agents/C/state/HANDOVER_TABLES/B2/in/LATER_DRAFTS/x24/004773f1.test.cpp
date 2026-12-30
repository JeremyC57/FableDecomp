// Behaviour test of 0x004773F1, run on the object of the row: the base, the class table, then the two vectors at +0x3C and +0x48 are copied
#define ROW "004773f1"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static long g_base;
class CEngineLocalDetailLayerDef;
class CParentDefClassBase;
class CDefClassBase;
template <class, class> class CKeyPairCompareLess;
template <class, class, class> class CVectorMap;
class CValidateDefinitionInitBase;
class CCharString;
class CDataInputStream;
class CDataOutputStream;
class CPersistContext;
class CDefString;
class CResource;
class CIVCountedPointeeBase;
class CEngineLocalDetailObjectDef;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CDefClassBase { public: class CSubDefInfo; public: virtual void Validate(CValidateDefinitionInitBase const & a0, CCharString const & a1) const; public: virtual void PostTransfer(); public: virtual bool UnloadResource();  friend int __cdecl ::main(); };
class CParentDefClassBase { public: virtual CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > * GetPSubDefInfoMap(); public: virtual void InternalLoadBinary(CDataInputStream & a0); public: virtual void InternalSaveBinary(CDataOutputStream & a0); public: virtual bool IsParentDef() const; public: virtual CDefClassBase::CSubDefInfo * GetPSubDefInfo(CCharString const & a0); public: virtual CDefClassBase::CSubDefInfo const * GetPSubDefInfo(CCharString const & a0) const; public: virtual void RemoveSubDef(CCharString const & a0); public: virtual void AddSubDef(CCharString const & a0, long a1, long a2); public: virtual void SetInstantiationName(CDefString a0); public: virtual CDefString GetInstantiationName() const; public: CParentDefClassBase(CParentDefClassBase const & a0);  friend int __cdecl ::main(); };
class CEngineLocalDetailLayerDef { public: CEngineLocalDetailLayerDef(CEngineLocalDetailLayerDef const & a0); public: virtual unsigned long GetSizeofClass(); public: virtual void Copy(CDefClassBase const * a0); public: virtual void Transfer(CPersistContext & a0); public: virtual ~CEngineLocalDetailLayerDef();  friend int __cdecl ::main(); };
class CDefClassBase::CSubDefInfo { public: long v; };
class CDefString { public: long v; };
class CResource { public: virtual void ResetDebugMemoryInUse(); public: virtual unsigned long GetDebugMemoryInUse() const; public: virtual void OnResourceLoadAborted(); public: virtual bool CanAbortResourceLoad(long a0) const; public: virtual void OnResourceLoaded(); public: virtual bool IsResourceLoaded() const; public: virtual unsigned long GetUnloadableMemory() const;  friend int __cdecl ::main(); };
class CIVCountedPointeeBase { public: virtual void Delete() const;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CEngineLocalDetailObjectDef, std::allocator<CEngineLocalDetailObjectDef> > { public: vector(std::vector<CEngineLocalDetailObjectDef, std::allocator<CEngineLocalDetailObjectDef> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<float, std::allocator<float> > { public: vector(std::vector<float, std::allocator<float> > const & a0);  friend int __cdecl ::main(); }; }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() { return (CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > *)0; }
void CDefClassBase::Validate(CValidateDefinitionInitBase const & a0, CCharString const & a1) const { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream & a0) { }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream & a0) { }
unsigned long CEngineLocalDetailLayerDef::GetSizeofClass() { return (unsigned long)0; }
void CEngineLocalDetailLayerDef::Copy(CDefClassBase const * a0) { }
void CEngineLocalDetailLayerDef::Transfer(CPersistContext & a0) { }
void CDefClassBase::PostTransfer() { }
bool CParentDefClassBase::IsParentDef() const { return (bool)0; }
CDefClassBase::CSubDefInfo * CParentDefClassBase::GetPSubDefInfo(CCharString const & a0) { return (CDefClassBase::CSubDefInfo *)0; }
CDefClassBase::CSubDefInfo const * CParentDefClassBase::GetPSubDefInfo(CCharString const & a0) const { return (CDefClassBase::CSubDefInfo const *)0; }
void CParentDefClassBase::RemoveSubDef(CCharString const & a0) { }
void CParentDefClassBase::AddSubDef(CCharString const & a0, long a1, long a2) { }
void CParentDefClassBase::SetInstantiationName(CDefString a0) { }
CDefString CParentDefClassBase::GetInstantiationName() const { return *(CDefString*)0; }
void CResource::ResetDebugMemoryInUse() { }
unsigned long CResource::GetDebugMemoryInUse() const { return (unsigned long)0; }
void CResource::OnResourceLoadAborted() { }
bool CResource::CanAbortResourceLoad(long a0) const { return (bool)0; }
void CResource::OnResourceLoaded() { }
bool CResource::IsResourceLoaded() const { return (bool)0; }
unsigned long CResource::GetUnloadableMemory() const { return (unsigned long)0; }
bool CDefClassBase::UnloadResource() { return (bool)0; }
void CIVCountedPointeeBase::Delete() const { }
std::vector<CEngineLocalDetailObjectDef, std::allocator<CEngineLocalDetailObjectDef> >::vector(std::vector<CEngineLocalDetailObjectDef, std::allocator<CEngineLocalDetailObjectDef> > const & a0) { Did('o', (long)this, (long)&a0); }
std::vector<float, std::allocator<float> >::vector(std::vector<float, std::allocator<float> > const & a0) { Did('f', (long)this, (long)&a0); }
CParentDefClassBase::CParentDefClassBase(CParentDefClassBase const & a0) { Did('b', (long)this, (long)&a0); g_base = *(long*)this; }
void __cdecl operator delete(void * a0) { }
CEngineLocalDetailLayerDef::~CEngineLocalDetailLayerDef() { }
int main()
{
    long to[0x54 / 4], from[0x54 / 4]; memset(to, 0x55, sizeof to); memset(from, 0, sizeof from);
    CHECK((void*)new (to) CEngineLocalDetailLayerDef(*(CEngineLocalDetailLayerDef*)from) == to); WAS 'b', (long)to, (long)from); WAS 'f', (long)to + 0x3c, (long)from + 0x3c); WAS 'o', (long)to + 0x48, (long)from + 0x48); END;
    CHECK(to[0] != 0x55555555 && to[0] != g_base && to[1] == 0x55555555 && to[0xe] == 0x55555555);
    if (g_bad) { printf("004773f1 FAIL\n"); return 1; }
    printf("004773f1_TEST PASS\n");
    return 0;
}
