// Behaviour test for 0x00D83350: the implicit destructor of NScript::CQ_HeroSoulsBriarScript -- the two timers, the map of the arguments, the handle, then the base
// A map of 0 to 3 entries; the handle without a count, with a shared and with a last one; the order of everything; each node is freed once, the head last and as the head of an empty tree; nothing else is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; }
static void __fastcall DestroyData(void* data) { CHECK(data != 0); LogF("destroy%d", *(int*)data); }

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CQ_HeroSoulsBriarScript@NScript@@UAE@XZ")
extern "C" { void* g_game; }
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_game")
static void* g_slots[918]; static void* g_object; static char g_self[0x100], g_old[0x100];
static long __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); return 0; }
static void __fastcall Deregister(void* game, void*, long timer) { CHECK(game == &g_object); LogF("timer%d", timer); }
extern "C" void __fastcall EndString(const long* self) { LogF("string%d", *self); }
extern "C" void __fastcall EndScript(void* self) { CHECK(self == g_self); Log("script"); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=@EndScript@4")
static void Start() { for (int i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[88] = (void*)Deregister; g_object = g_slots; g_game = &g_object; memset(g_self, 0x5A, sizeof g_self); g_gone = 0; }

extern "C" void __fastcall EndObject(const char* self) { LogF("object%x", self - g_self); }
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@EndObject@4")
struct Node { long Color; Node* Parent; Node* Left; Node* Right; long Key, Value; };
static Node* Make(Node* parent, int key) { Node* node = (Node*)malloc(sizeof(Node)); node->Color = 0; node->Parent = parent; node->Left = node->Right = 0; node->Key = key; node->Value = key + 1; return node; }
static Node* g_header;
static int g_frees, g_nulls; static bool g_counting; static void* g_freed;
void __cdecl free(void* memory) { if (!g_counting) return; if (memory == g_header) CHECK(!g_header->Parent && g_header->Left == g_header && g_header->Right == g_header); if (memory) { ++g_frees; g_freed = memory; } else ++g_nulls; }      // notes what is given back and keeps it
int main()
{
    static Block block; static int data = 5; static const char* const names[] = { "", "string11 string10 ", "string31 string30 string11 string10 ", "string31 string30 string11 string10 string21 string20 " };
    for (int k = 0; k < 12; ++k) {
        Start(); int entries = k % 4, users = k / 4; Node* header = (Node*)malloc(sizeof(Node)); memset(header, 0, sizeof(Node)); header->Left = header->Right = header; if (entries) { Node* root = Make(header, 10); header->Parent = root; if (entries > 1) root->Right = Make(root, 30); if (entries > 2) root->Left = Make(root, 20); header->Left = root->Left ? root->Left : root; header->Right = root->Right ? root->Right : root; }
        At<Node*>(g_self, 0x5C) = header; At<long>(g_self, 0x60) = entries; At<long>(g_self, 0x68) = 7; At<long>(g_self, 0x6C) = 8; block.Count = users; block.Destroy = DestroyData; block.Data = &data; At<void*>(g_self, 0x54) = &data; At<Block*>(g_self, 0x58) = users ? &block : 0;
        memcpy(g_old, g_self, sizeof g_old); g_header = header; g_frees = g_nulls = 0; g_counting = true; (FillStack(), Function)(g_self); g_counting = false; CHECK(g_frees == entries + 1 && g_freed == header && !g_nulls);
        char want[300]; sprintf(want, "timer8 timer7 %s%sobject4c script ", names[entries], users == 1 ? "destroy5 " : ""); EXPECT(want); CHECK(g_gone == (users == 1) && block.Count == (unsigned long)(users == 2) && At<long>(g_self, 0x54) == 0 && At<long>(g_self, 0x58) == 0 && At<long>(g_self, 0x60) == 0);
        memcpy(g_old + 0x4C, g_self + 0x4C, 0x18); CHECK(!memcmp(g_self, g_old, sizeof g_self));
    }
    printf(g_fails ? "00d83350_TEST FAIL\n" : "00d83350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
