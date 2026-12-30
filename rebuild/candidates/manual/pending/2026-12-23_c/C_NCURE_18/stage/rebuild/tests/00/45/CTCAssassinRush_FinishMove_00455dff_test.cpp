// Behaviour test for 0x00455DFF CCombatTypeDef::~CCombatTypeDef(), linked with the row's object: the map's nodes and header (+0x84), the long buffer (+0x5c), the string vector (+0x50) and the long buffer
// (+0x3c) go in this order, then the base destructor runs; missing buffers free nothing.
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
static void* g_freed[64]; static int g_frees = 0;
extern "C" void __cdecl free(void* p) { if (p && g_frees < 64) g_freed[g_frees++] = p; }      // records only: nothing is given back, nothing freed is read
static int FreedAt(void* p) { int at = 0, n = 0; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) { at = i + 1; ++n; } return n == 1 ? at : n ? -1 : 0; }   // place in the order, 0 never, -1 twice
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

class CCharString;
static char g_def[0xac];
namespace std { template <class T> class allocator; template <class T, class A> class vector { public: ~vector(); }; }
template <> std::vector<CCharString, std::allocator<CCharString> >::~vector() { Word((char*)this == g_def + 0x50 ? "strings" : "strings?"); Number(g_frees); Word("; "); }
class CParentDefClassBase { public: virtual ~CParentDefClassBase(); };
CParentDefClassBase::~CParentDefClassBase() { Word((char*)this == g_def ? "base" : "base?"); Number(g_frees); Word("; "); }
void __cdecl operator delete(void*) { Word("delete? "); }
extern "C" void __fastcall Destroy(void* self);
#pragma comment(linker, "/alternatename:@Destroy@4=??1CCombatTypeDef@@UAE@XZ")
struct Node { long Colour; Node* Parent; Node* Left; Node* Right; long Key, Value; };
static Node* Make(Node* parent) { Node* n = (Node*)malloc(sizeof(Node)); memset(n, 0, sizeof *n); n->Parent = parent; return n; }

int main()
{
    // three nodes under the header, two buffers
    memset(g_def, 0x5a, sizeof g_def);
    Node* header = Make(0); Node* root = Make(header); Node* left = Make(root); Node* right = Make(root);
    header->Parent = root; header->Left = left; header->Right = right; root->Left = left; root->Right = right;
    long* rings = (long*)malloc(8); long* sequence = (long*)malloc(8); g_frees = 0;
    Put(g_def, 0x84, header); Put(g_def, 0x88, 3L);
    Put(g_def, 0x3c, rings); Put(g_def, 0x40, rings + 2); Put(g_def, 0x44, rings + 2);
    Put(g_def, 0x5c, sequence); Put(g_def, 0x60, sequence + 1); Put(g_def, 0x64, sequence + 2);
    Destroy(g_def);
    CHECK(g_frees == 6 && FreedAt(root) > 0 && FreedAt(left) > 0 && FreedAt(right) > 0 && FreedAt(root) < 4 && FreedAt(left) < 4 && FreedAt(right) < 4);
    CHECK(FreedAt(header) == 4 && FreedAt(sequence) == 5 && FreedAt(rings) == 6);
    CHECK(strcmp(g_words, "strings5; base6; ") == 0);
    // an empty map, no buffers
    header = Make(0); header->Left = header->Right = header;
    Put(g_def, 0x84, header); Put(g_def, 0x88, 0L); Put(g_def, 0x3c, 0L); Put(g_def, 0x40, 0L); Put(g_def, 0x44, 0L); Put(g_def, 0x5c, 0L); Put(g_def, 0x60, 0L); Put(g_def, 0x64, 0L);
    g_words[0] = 0; g_frees = 0;
    Destroy(g_def);
    CHECK(g_frees == 1 && FreedAt(header) == 1 && strcmp(g_words, "strings1; base1; ") == 0);
    puts("CTCAssassinRush_00455dff_TEST PASS");
    return 0;
}
