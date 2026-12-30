// Behaviour test of 0x00625A20, run on the object of the row: the destructor: off the global list, every item deleted, the manager told three times, the list of selections emptied; then the memory only when the flag asks for it
#define ROW "00625a20"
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
static long* g_this; extern "C" void __cdecl free(void* block) { if (g_this) Did('f', (long)block); }   // the library's free, looked at; nothing is given back
static void* g_table[64]; static void* g_manager[1] = { g_table };
static void __fastcall Item(void* self, int, unsigned flags) { Did('i', (long)self, flags); }
static void __fastcall Six(void* self, int) { Did('6', (long)self, g_this[5] - g_this[4]); }
static void __fastcall Seven(void* self, int) { Did('D', (long)self); }
static void __fastcall Nine(void* self, int) { Did('P', (long)self); }
class CTCQuickAccessMenu;
namespace NUISystem { class CList; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class CTCBase;
namespace NTCMessages { class CMessageBase; }
class CCharString;
enum ETCInterfaceType { };
class CEnginePrimitivePrepareInfo;
class CTCParamsBase;
class CPersistContext;
namespace NUISystem { class CManager; }
namespace std { template<> class list<NUISystem::CList *, std::allocator<NUISystem::CList *> > {  public: long* Head; friend int __cdecl ::main(); }; }
class CTCQuickAccessMenu { public: virtual ~CTCQuickAccessMenu(); public: virtual void GlobalUpdate(bool a0); public: virtual CCharString GetClassTypeName() const; public: virtual ETCInterfaceType GetInterfaceType() const; public: virtual void DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0); public: virtual void OnCreate();  public: CTCQuickAccessMenu() { } friend int __cdecl ::main(); };
namespace NUISystem { class CList { protected: static std::list<NUISystem::CList *, std::allocator<NUISystem::CList *> > GPreviousSelected;  public: static void Set(long* head) { GPreviousSelected.Head = head; } friend int __cdecl ::main(); }; }
class CTCBase { public: virtual void HandleMessage(NTCMessages::CMessageBase const & a0); public: virtual bool IsCopyable() const; public: virtual bool IsDriver() const; public: virtual bool IsComponentSerialisable() const; public: virtual bool IsSerialisableForHeroState() const; public: virtual bool IsSerialiseCreatable() const; public: virtual bool IsFreeForDeletion() const; public: virtual bool Validate(CCharString & a0) const; public: virtual void OnSetInLimbo(bool a0); public: virtual void OnLevelUnload(); public: virtual void OnKill(); public: virtual void OnDie(); public: virtual void Copy(CTCBase const & a0); public: virtual void BulletTimeFrameUpdate(); public: virtual void FrameUpdate(); public: virtual bool HasFrameUpdate() const; public: virtual void RenderUpdate(float a0); public: virtual void OnInitialActivate(); public: virtual void InitialActivate(); public: virtual void ConstructFromParams(CTCParamsBase const & a0); public: virtual void OnRemove(); protected: virtual void OnSerialise(CPersistContext & a0, bool a1); public: virtual ~CTCBase(); public: void RemoveFromGlobalTCs();  friend int __cdecl ::main(); };
class CCharString { public: long v; };
namespace NUISystem { class CManager { public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
std::list<NUISystem::CList *, std::allocator<NUISystem::CList *> > NUISystem::CList::GPreviousSelected;
void CTCBase::HandleMessage(NTCMessages::CMessageBase const & a0) { }
void CTCQuickAccessMenu::GlobalUpdate(bool a0) { }
bool CTCBase::IsCopyable() const { return (bool)0; }
bool CTCBase::IsDriver() const { return (bool)0; }
bool CTCBase::IsComponentSerialisable() const { return (bool)0; }
CCharString CTCQuickAccessMenu::GetClassTypeName() const { return *(CCharString*)0; }
ETCInterfaceType CTCQuickAccessMenu::GetInterfaceType() const { return (ETCInterfaceType)0; }
bool CTCBase::IsSerialisableForHeroState() const { return (bool)0; }
bool CTCBase::IsSerialiseCreatable() const { return (bool)0; }
bool CTCBase::IsFreeForDeletion() const { return (bool)0; }
bool CTCBase::Validate(CCharString & a0) const { return (bool)0; }
void CTCBase::OnSetInLimbo(bool a0) { }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnKill() { }
void CTCBase::OnDie() { }
void CTCBase::Copy(CTCBase const & a0) { }
void CTCQuickAccessMenu::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0) { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCBase::FrameUpdate() { }
bool CTCBase::HasFrameUpdate() const { return (bool)0; }
void CTCBase::RenderUpdate(float a0) { }
void CTCBase::OnInitialActivate() { }
void CTCBase::InitialActivate() { }
void CTCQuickAccessMenu::OnCreate() { }
void CTCBase::ConstructFromParams(CTCParamsBase const & a0) { }
void CTCBase::OnRemove() { }
void CTCBase::OnSerialise(CPersistContext & a0, bool a1) { }
CTCBase::~CTCBase() { Did('b', (long)this); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { return (NUISystem::CManager*)g_manager; }
void CTCBase::RemoveFromGlobalTCs() { Did('r', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    static long memory[0x400]; CTCQuickAccessMenu* p;
    for (int i = 0; i < 2; ++i) {
        memset(memory, 0, sizeof memory); p = new (memory) CTCQuickAccessMenu;
        g_this = memory; static void* items[3]; static void* itemTable[1] = { (void*)Item }; static void* item[1] = { itemTable }; items[0] = item; items[1] = 0; items[2] = item; memory[4] = (long)items; memory[5] = (long)(items + (i ? 1 : 3));
        static long head[2], node[2][3]; node[0][0] = (long)node[1]; node[0][1] = (long)head; node[1][0] = (long)head; node[1][1] = (long)node[0]; head[0] = (long)node[0]; head[1] = (long)node[1]; NUISystem::CList::Set(head); g_table[6] = (void*)Six; g_table[0x74 / 4] = (void*)Seven; g_table[0x94 / 4] = (void*)Nine;
        if (i) delete p; else p->~CTCQuickAccessMenu();
        WAS 'r', (long)memory); WAS 'i', (long)item, 1); if (!i) WAS 'i', (long)item, 1); WAS '6', (long)g_manager, 0); WAS 'D', (long)g_manager); WAS 'f', (long)node[0]); WAS 'f', (long)node[1]); WAS 'P', (long)g_manager); CHECK(head[0] == (long)head && head[1] == (long)head); WAS 'f', (long)items); WAS 'b', (long)memory); if (i) WAS 'd', (long)memory); END;
    }
    if (g_bad) { printf("00625a20 FAIL\n"); return 1; }
    printf("00625a20_TEST PASS\n");
    return 0;
}
