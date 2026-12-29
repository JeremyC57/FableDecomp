// Behaviour test of 0x00476024, run on the object of the row: saving writes the number and lets every element transfer itself; loading takes the number from the stream, sizes the list with a default element and does the same
#define ROW "00476024"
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
#include <setjmp.h>
typedef void (__fastcall* FElement)(const void*, int, void*);
static void __fastcall Element(const void* self, int, void* ctx) { Did('e', (long)self, (long)ctx); }
static void __fastcall Wrong(const void* self, int, void*) { Did('!', (long)self); }
static FElement g_table[0x14] = { Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Wrong, Element, Wrong };    // Transfer is slot 18 (+0x48)
static long g_made, g_count, g_size; static void* g_room; static bool g_leave; static jmp_buf g_back;
class CPersistContext;
class CQuickAccessItemButtonGuiDef;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CDataInputStream;
class CParentDefClassBase;
class CDefClassBase;
template <class, class> class CKeyPairCompareLess;
template <class, class, class> class CVectorMap;
class CValidateDefinitionInitBase;
class CCharString;
class CDataOutputStream;
class CDefString;
class CResource;
class CIVCountedPointeeBase;
class CDefClassBase { public: class CSubDefInfo; public: virtual void Validate(CValidateDefinitionInitBase const & a0, CCharString const & a1) const; public: virtual void PostTransfer(); public: virtual bool UnloadResource();  friend int __cdecl ::main(); };
class CPersistContext { public: template <class A0> void TransferVectorOfSubComponents(std::vector<CQuickAccessItemButtonGuiDef, std::allocator<CQuickAccessItemButtonGuiDef> > & a0); protected: void CheckCRC(char const * a0);  friend int __cdecl ::main(); };
class CQuickAccessItemButtonGuiDef { public: virtual unsigned long GetSizeofClass(); public: virtual void Copy(CDefClassBase const * a0); public: virtual void Transfer(CPersistContext & a0);  friend int __cdecl ::main(); };
namespace std { template<> class vector<CQuickAccessItemButtonGuiDef, std::allocator<CQuickAccessItemButtonGuiDef> > { public: void resize(unsigned int a0, CQuickAccessItemButtonGuiDef const & a1);  friend int __cdecl ::main(); }; }
class CDataInputStream { private: void ReadWithSrcChunkOverflow(unsigned char * a0, long a1);  friend int __cdecl ::main(); };
class CParentDefClassBase { public: virtual CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > * GetPSubDefInfoMap(); public: virtual void InternalLoadBinary(CDataInputStream & a0); public: virtual void InternalSaveBinary(CDataOutputStream & a0); public: virtual bool IsParentDef() const; public: virtual CDefClassBase::CSubDefInfo * GetPSubDefInfo(CCharString const & a0); public: virtual CDefClassBase::CSubDefInfo const * GetPSubDefInfo(CCharString const & a0) const; public: virtual void RemoveSubDef(CCharString const & a0); public: virtual void AddSubDef(CCharString const & a0, long a1, long a2); public: virtual void SetInstantiationName(CDefString a0); public: virtual CDefString GetInstantiationName() const; public: CParentDefClassBase(); public: virtual ~CParentDefClassBase();  friend int __cdecl ::main(); };
class CDefClassBase::CSubDefInfo { public: long v; };
class CDataOutputStream { public: void WriteSLONG(long a0);  friend int __cdecl ::main(); };
class CDefString { public: long v; };
class CResource { public: virtual void ResetDebugMemoryInUse(); public: virtual unsigned long GetDebugMemoryInUse() const; public: virtual void OnResourceLoadAborted(); public: virtual bool CanAbortResourceLoad(long a0) const; public: virtual void OnResourceLoaded(); public: virtual bool IsResourceLoaded() const; public: virtual unsigned long GetUnloadableMemory() const;  friend int __cdecl ::main(); };
class CIVCountedPointeeBase { public: virtual void Delete() const;  friend int __cdecl ::main(); };
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char * a0, long a1) { Did('s', (long)this, a1); *(long*)a0 = g_count; }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() { return (CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > *)0; }
void CDefClassBase::Validate(CValidateDefinitionInitBase const & a0, CCharString const & a1) const { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream & a0) { }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream & a0) { }
unsigned long CQuickAccessItemButtonGuiDef::GetSizeofClass() { return (unsigned long)0; }
void CQuickAccessItemButtonGuiDef::Copy(CDefClassBase const * a0) { }
void CQuickAccessItemButtonGuiDef::Transfer(CPersistContext & a0) { Did('t', (long)this, (long)&a0); }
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
CParentDefClassBase::CParentDefClassBase() { g_made = (long)this; Did('k', (long)this); }
CParentDefClassBase::~CParentDefClassBase() { Did('x', (long)this); }
void __cdecl operator delete(void * a0) { }
void std::vector<CQuickAccessItemButtonGuiDef, std::allocator<CQuickAccessItemButtonGuiDef> >::resize(unsigned int a0, CQuickAccessItemButtonGuiDef const & a1) { if (g_leave) { Did('R', (long)this); longjmp(g_back, 1); } Did('r', (long)this, a0); const void* x = &a1; (*(FElement**)x)[0x12](x, 0, (void*)0x77); ((long*)this)[0] = (long)g_room; ((long*)this)[1] = (long)g_room + a0 * g_size; }
void CDataOutputStream::WriteSLONG(long a0) { Did('w', (long)this, a0); }
void CPersistContext::CheckCRC(char const * a0) { Did('c', (long)this, *a0); }
int main()
{
    static long ctx[0x20], in[0x10], out[4], room[4][20]; long data[3]; int count, i, left; W(ctx, 0x24) = (long)in; W(ctx, 0x28) = (long)out; void* v[3];
#define GO ((CPersistContext*)ctx)->TransferVectorOfSubComponents<CQuickAccessItemButtonGuiDef>(*(std::vector<CQuickAccessItemButtonGuiDef>*)v)
    for (i = 0; i < 4; ++i) room[i][0] = (long)g_table; g_room = room[0]; g_size = 80;
    for (count = 0; count < 4; ++count) {
        for (long mode = 0; mode < 4; ++mode) if (mode != 2) { v[0] = room[0]; v[1] = room[count]; v[2] = (void*)0x55; W(ctx, 0x18) = mode; GO; WAS 'c', (long)ctx, 0); WAS 'w', (long)out, count); for (i = 0; i < count; ++i) WAS 'e', (long)room[i], (long)ctx); END; CHECK(v[0] == room[0] && v[1] == room[count]); }
        for (left = 3; left < 6; ++left) for (long at = 100; at; at = at == 100 ? 0x7ffffffb : 0) {
            v[0] = v[1] = v[2] = 0; W(ctx, 0x18) = 2; data[0] = data[1] = 0x55555555; *(long*)((char*)data + 1) = count; W(in, 4) = at; W(in, 0xc) = (long)data + 1; W(in, 0x14) = left; g_count = count; GO;
            WAS 'c', (long)ctx, 0); if (left < 4) WAS 's', (long)in, 4); WAS 'k', g_made); WAS 'r', (long)v, count); WAS 't', g_made, 0x77); WAS 'x', g_made); for (i = 0; i < count; ++i) WAS 'e', (long)room[i], (long)ctx); END;
            CHECK(left < 4 ? W(in, 4) == at && W(in, 0xc) == (long)data + 1 && W(in, 0x14) == left : W(in, 4) == at + 4 && W(in, 0xc) == (long)data + 5 && W(in, 0x14) == left - 4);
        }
    }
    // From a place past 0x7fffffff nothing is read, not even through the overflow path. The number is not set then, so the test leaves the function at resize.
    for (left = 3; left < 6; ++left) for (long at = 0x7ffffffc; at != 0x7fffffff; ++at) {
        v[0] = v[1] = v[2] = 0; W(ctx, 0x18) = 2; data[0] = data[1] = 0x55555555; W(in, 4) = at; W(in, 0xc) = (long)data + 1; W(in, 0x14) = left; g_leave = true; if (setjmp(g_back) == 0) { GO; CHECK(!"resize"); } g_leave = false;
        WAS 'c', (long)ctx, 0); WAS 'k', g_made); WAS 'R', (long)v); END; CHECK(W(in, 4) == at && W(in, 0xc) == (long)data + 1 && W(in, 0x14) == left && data[0] == 0x55555555 && data[1] == 0x55555555);
    }
    if (g_bad) { printf("00476024 FAIL\n"); return 1; }
    printf("00476024_TEST PASS\n");
    return 0;
}
