// Behaviour test for 0x004AE2A0 CSkeletalMorphResourceManager::CSkeletalMorphResourceManager(), linked with the row's object: the class table of the manager itself is in place and CachedMorphs (+0x04) is an
// empty map: one red header node without a root, leftmost and rightmost on itself, count 0.
// The object also holds its caller CTBaseSingleton<CSkeletalMorphResourceManager>::Get() 0x004AE360: the first call builds the manager and hands it to PClass, a later one returns it.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

class CCharString { public: ~CCharString(); };
CCharString::~CCharString() { }
void __cdecl operator delete(void*) { Word("delete? "); }
class CSkeletalMorphResourceManager { public: CSkeletalMorphResourceManager(); unsigned char Raw[0x10]; };
extern "C" void* g_table[];
template <class T> class CCountedPointer { public: void Reset(T* data); T* Data; void* Info; };
template <class T> class CTBaseSingleton { static CCountedPointer<T> PClass; public: static T& __fastcall Get(); };
template <class T> CCountedPointer<T> CTBaseSingleton<T>::PClass;
template CCountedPointer<CSkeletalMorphResourceManager> CTBaseSingleton<CSkeletalMorphResourceManager>::PClass;
static void* g_pointer;                                                 // the address of PClass, seen by Reset
void CCountedPointer<CSkeletalMorphResourceManager>::Reset(CSkeletalMorphResourceManager* data) { Word(data ? "Reset " : "Reset(0) "); g_pointer = this; Data = data; }
static bool g_noMemory;
void* __cdecl operator new(size_t size) { Word("new "); Number((long)size); Word(" "); if (g_noMemory) return 0; void* p = malloc(size + 8); memset(p, 0x5a, size + 8); return p; }
#pragma comment(linker, "/alternatename:_g_table=??_7CSkeletalMorphResourceManager@@6B@")
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; };
static char g_storage[0x18];
inline void* __cdecl operator new(size_t, void* at) { return at; }

int main()
{
    memset(g_storage, 0x5a, sizeof g_storage);
    CSkeletalMorphResourceManager* manager = new (g_storage) CSkeletalMorphResourceManager;
    CHECK(manager && AT(void*, g_storage, 0) == g_table);
    Node* header = AT(Node*, g_storage, 4);
    CHECK(header && !header->Black && header->Parent == 0 && header->Left == header && header->Right == header && AT(long, g_storage, 8) == 0);
    CHECK(AT(long, g_storage, 0x10) == 0x5a5a5a5a && AT(long, g_storage, 0x14) == 0x5a5a5a5a && !*g_words);                          // nothing behind the object

    typedef CTBaseSingleton<CSkeletalMorphResourceManager> Singleton;
    g_noMemory = true;
    CHECK(&Singleton::Get() == 0 && !strcmp(g_words, "new 16 Reset(0) "));                                                          // no memory: nothing is built
    g_noMemory = false; *g_words = 0;
    CSkeletalMorphResourceManager* first = &Singleton::Get();
    CHECK(first && !strcmp(g_words, "new 16 Reset ") && *(void**)g_pointer == first && AT(void*, first, 0) == g_table);
    header = AT(Node*, first, 4);
    CHECK(header && !header->Black && header->Parent == 0 && header->Left == header && header->Right == header && AT(long, first, 8) == 0 && AT(long, first, 0x10) == 0x5a5a5a5a);
    *g_words = 0;
    CHECK(&Singleton::Get() == first && !*g_words);
    *(void**)g_pointer = g_storage;
    CHECK((void*)&Singleton::Get() == g_storage && !*g_words);
    puts("004ae2a0_TEST PASS");
    return 0;
}
