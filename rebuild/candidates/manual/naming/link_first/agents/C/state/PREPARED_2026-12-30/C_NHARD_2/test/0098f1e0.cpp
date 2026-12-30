// Links the row's object: CThreadedFileManager::WaitForObjectToFinish(uid). Expected: an unknown or finished object is not waited for; else it gets priority 6 once, and until it is finished or gone the lock is let go, the loader is woken and the thread pauses, open to calls of the system.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
typedef struct { void* Debug; long LockCount, RecursionCount; void* Owner; void* Semaphore; unsigned long Spin; } Section;                            // the real KERNEL32 is linked: the lock, the event and the pause are real
extern "C" { __declspec(dllimport) void __stdcall InitializeCriticalSection(void*); __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*); __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long); __declspec(dllimport) unsigned long __stdcall QueueUserAPC(void (__stdcall*)(unsigned long), void*, unsigned long); __declspec(dllimport) void* __stdcall GetCurrentThread(); __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned long); __declspec(dllimport) unsigned int __stdcall GlobalFlags(void*); }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Uid; char* Object; }; struct Tree { Node* Header; long Count; };
static char g_manager[0x180]; static bool Locked() { return At<Section>(g_manager, 0x14C).RecursionCount == 1; }
static bool Free() { return At<Section>(g_manager, 0x14C).RecursionCount == 0; }
static int g_pauses, g_left;
static Node g_node, g_header; static bool g_known, g_goes; static char g_object[0x40]; static int g_finds, g_raised;
extern "C" void __fastcall Row(void* self, int, unsigned long uid);
#pragma comment(linker, "/alternatename:@Row@12=?WaitForObjectToFinish@CThreadedFileManager@@QAEXK@Z")
extern "C" void __stdcall Pause(unsigned long) { ++g_pauses; CHECK(Free()); CHECK(WaitForSingleObject(At<void*>(g_manager, 0x164), 0) == 0); if (--g_left <= 0) { if (g_goes) g_known = false; else At<int>(g_object, 0x1C) = 4; } }
// The callee is a template: its name is spelled by the compiler.
class CThreadedFileManager { public: class CFileObject; };
namespace std {
template <class A, class B> struct pair { A first; B second; }; template <class P> struct _Select1st { }; template <class T> struct less { }; template <class T> class allocator { }; template <class T> struct _Nonconst_traits { };
template <class V, class T> struct _Rb_tree_iterator { void* At; _Rb_tree_iterator(void* p) : At(p) { } };
template <class K, class V, class S, class C, class A> class _Rb_tree { public: template <class Q> _Rb_tree_iterator<V, _Nonconst_traits<V> > find(const Q& key); };
template <class K, class V, class S, class C, class A> template <class Q> _Rb_tree_iterator<V, _Nonconst_traits<V> > _Rb_tree<K, V, S, C, A>::find(const Q& key) { if (++g_finds > 2 && g_left > 0) QueueUserAPC(Pause, GetCurrentThread(), 0); CHECK((void*)this == g_manager + 0x13C && key == 0x80000007u && Locked()); return g_known ? &g_node : &g_header; }
typedef pair<const unsigned long, CThreadedFileManager::CFileObject*> Value; typedef _Rb_tree<unsigned long, Value, _Select1st<Value>, less<unsigned long>, allocator<Value> > Objects;
template _Rb_tree_iterator<Value, _Nonconst_traits<Value> > Objects::find<unsigned long>(const unsigned long&);
}
#pragma comment(linker, "/alternatename:?SetObjectPriority@CThreadedFileManager@@QAEXKW4EThreadedFilePriority@@@Z=@Raise@16")
extern "C" void __fastcall Raise(void* self, int, unsigned long uid, int priority) { ++g_raised; CHECK(self == g_manager && uid == 0x80000007u && priority == 6 && Locked()); }
int main()
{
    int status, wait, goes; std::memset(g_manager, 0, sizeof g_manager); InitializeCriticalSection(g_manager + 0x14C); At<void*>(g_manager, 0x164) = CreateEventA(0, 0, 0, 0); At<void*>(g_manager, 0x13C) = &g_header; g_node.Object = g_object; g_header.Object = (char*)8;
    for (status = -1; status < 7; ++status) for (wait = 1; wait < 4; ++wait) for (goes = 0; goes < 2; ++goes) {
        g_known = status >= 0; At<int>(g_object, 0x1C) = status; g_goes = goes != 0; g_left = wait; g_pauses = g_finds = g_raised = 0; bool waits = g_known && status != 4; if (waits) QueueUserAPC(Pause, GetCurrentThread(), 0);
        Row(g_manager, 0, 0x80000007u); CHECK(Free()); CHECK(g_raised == waits); CHECK(g_pauses == (waits ? wait : 0)); CHECK(g_finds == (waits ? 2 + wait : 1)); CHECK(WaitForSingleObject(At<void*>(g_manager, 0x164), 0) != 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0098f1e0_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
