// Behaviour test for 0x00550DC0 NUISystem::CTable::Draw, linked with the row's object: a table that is a bastard child takes position, zoom and colour from its parent, hands them on to every child sprite (with
// the parent's state choosing the child's graphic) and draws as a component; in the other cases it only draws.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
struct Entry : Node { unsigned long Key, Value; };
struct RGBA { unsigned char B, G, R, A; };
class C2DVector { public: C2DVector(float x, float y) : X(x), Y(y) { } float X, Y; };
static char g_table[0x1a0], g_parent[0x140], g_child[2][0x1a0]; static bool g_bastard = true;
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
// slots of the table (T), of the parent (P) and of the children
static bool __fastcall IsBastardChild(void* self) { return self == g_table && g_bastard; }
static C2DVector& __fastcall GetRenderPosition(void* self) { return *(C2DVector*)((char*)self + 0x54); }
static C2DVector& __fastcall GetRenderZoom(void* self) { return *(C2DVector*)((char*)self + 0x7c); }
static RGBA& __fastcall GetRenderColour(void* self) { return *(RGBA*)((char*)self + 0x94); }
static void* __fastcall GetRelativeRenderPosition(void* self, int, void* result) { return memcpy(result, (char*)self + 0xf8, 8); }
static void* __fastcall GetRelativeRenderZoom(void* self, int, void* result) { return memcpy(result, (char*)self + 0x108, 8); }
static void* __fastcall GetColour(void* self, int, void* result) { return memcpy(result, (char*)self + 0x84, 4); }
static void* __fastcall GetPosition(void* self, int, void* result) { return memcpy(result, (char*)self + 0x34, 8); }
static void* __fastcall GetZoom(void* self, int, void* result) { return memcpy(result, (char*)self + 0x5c, 8); }
static void __fastcall SetRenderColour(void* self, int, const RGBA& colour) { memcpy((char*)self + 0x94, &colour, 4); }
static void __fastcall SetRenderPosition(void* self, int, const C2DVector& v) { memcpy((char*)self + 0x54, &v, 8); }
static void __fastcall SetRenderZoom(void* self, int, const C2DVector& v) { memcpy((char*)self + 0x7c, &v, 8); }
static void __fastcall SetRelativeRenderPosition(void* self, int, float x, float y) { Put(self, 0xf8, x); Put(self, 0xfc, y); }
static void* __fastcall SetRelativeRenderZoom(void* self, int, void* result, float x, float y) { Put(self, 0x108, x); Put(self, 0x10c, y); return result; }   // gives a vector back that nobody reads
static unsigned long __fastcall GetCurrentStateIndex(void* self) { return self == g_parent ? 2 : 99; }
static void* __fastcall GetGraphicIndices(void* self) { return (char*)self + 0x18c; }
static void __fastcall SetGraphicIndex(void* self, int, unsigned long graphic) { Put(self, 0x198, graphic); Word("graphic "); Number((long)graphic); Word("; "); }
static char g_manager[4];
class CIEngine; class CEnginePrimitiveHandle;
namespace NUISystem {
class CManager { public: static CManager* __fastcall GetInstance(); C2DVector GetUIScale() const; };
CManager* __fastcall CManager::GetInstance() { return (CManager*)g_manager; }                              // 0x0041E5F2
C2DVector CManager::GetUIScale() const { return C2DVector(2.0f, 0.5f); }                                  // 0x0041CF47
class CComponent { public: virtual void Draw(CIEngine& engine, CEnginePrimitiveHandle* handle, long layer, long* count, CComponent* parent); };
class CTable { public: virtual void Draw(CIEngine& engine, CEnginePrimitiveHandle* handle, long layer, long* count, CComponent* parent); };
void CComponent::Draw(CIEngine& engine, CEnginePrimitiveHandle* handle, long layer, long* count, CComponent* parent)   // 0x00530260
{
    Word((char*)this == g_table && &engine == (CIEngine*)11 && handle == (CEnginePrimitiveHandle*)12 && layer == 13 && count == (long*)14 ? "component " : "component? ");
    Word((char*)parent == g_parent ? "parent; " : parent ? "?; " : "none; ");
}
}
static void Draw(void* parent) { g_words[0] = 0; ((NUISystem::CTable*)g_table)->NUISystem::CTable::Draw(*(CIEngine*)11, (CEnginePrimitiveHandle*)12, 13, (long*)14, (NUISystem::CComponent*)parent); }
static void Two(void* o, int at, float x, float y) { Put(o, at, x); Put(o, at + 4, y); }
static void Colour(void* o, int at, int r, int g, int b, int a) { RGBA c; c.R = (unsigned char)r; c.G = (unsigned char)g; c.B = (unsigned char)b; c.A = (unsigned char)a; memcpy((char*)o + at, &c, 4); }
static bool Is(void* o, int at, float x, float y) { return Near(AT(float, o, at), x) && Near(AT(float, o, at + 4), y); }
static bool IsColour(void* o, int at, int r, int g, int b, int a) { RGBA c; memcpy(&c, (char*)o + at, 4); return c.R == r && c.G == g && c.B == b && c.A == a; }

int main()
{
    static void* slots[0xa0]; int i; for (i = 0; i < 0xa0; ++i) slots[i] = (void*)UnusedSlot;
#define SLOT(at, f) slots[at / 4] = (void*)f
    SLOT(0x190, IsBastardChild); SLOT(0x64, GetRenderPosition); SLOT(0x68, GetRenderZoom); SLOT(0x6c, GetRenderColour); SLOT(0x1d8, GetRelativeRenderPosition); SLOT(0x1dc, GetRelativeRenderZoom);
    SLOT(0x38, GetColour); SLOT(0x40, GetPosition); SLOT(0x30, GetZoom); SLOT(0x78, SetRenderColour); SLOT(0x70, SetRenderPosition); SLOT(0x74, SetRenderZoom);
    SLOT(0x1e0, SetRelativeRenderPosition); SLOT(0x1e4, SetRelativeRenderZoom); SLOT(0x158, GetCurrentStateIndex); SLOT(0x254, GetGraphicIndices); SLOT(0x244, SetGraphicIndex);
    Put(g_table, 0, (void*)slots); Put(g_parent, 0, (void*)slots); Put(g_child[0], 0, (void*)slots); Put(g_child[1], 0, (void*)slots);
    Two(g_parent, 0x54, 100, 50); Two(g_parent, 0xf8, 10, 5); Two(g_parent, 0x7c, 2, 3); Two(g_parent, 0x108, 0.5f, 0.25f); Colour(g_parent, 0x94, 255, 255, 255, 255);
    Two(g_table, 0x34, 4, 6); Two(g_table, 0x5c, 1.5f, 2); Colour(g_table, 0x84, 255, 255, 0, 255);
    Two(g_child[0], 0x34, 1, 2); Two(g_child[0], 0x5c, 2, 0.5f); Colour(g_child[0], 0x84, 255, 255, 255, 255); Two(g_child[1], 0x34, -3, 4); Two(g_child[1], 0x5c, 1, 1); Colour(g_child[1], 0x84, 255, 0, 255, 255);
    static Node headers[2]; static Entry entry; entry.Parent = &headers[0]; entry.Key = 2; entry.Value = 12;               // child 0 has a graphic for state 2, child 1 has none
    headers[0].Parent = headers[0].Left = headers[0].Right = &entry; headers[1].Left = headers[1].Right = &headers[1];
    Put(g_child[0], 0x18c, &headers[0]); Put(g_child[0], 0x190, 1L); Put(g_child[1], 0x18c, &headers[1]);
    static void* children[4]; children[0] = g_child[0]; children[2] = g_child[1]; Put(g_table, 0xb0, (void*)children); Put(g_table, 0xb4, (void*)(children + 4));
    Draw(g_parent);
    CHECK(strcmp(g_words, "graphic 12; graphic 0; component parent; ") == 0 && AT(long, g_child[1], 0x190) == 1 && ((Entry*)headers[1].Parent)->Key == 2);
    CHECK(Is(g_table, 0x54, 104, 56) && Is(g_table, 0xf8, 14, 11) && Is(g_table, 0x7c, 3, 6) && Is(g_table, 0x108, 0.75f, 0.5f) && IsColour(g_table, 0x94, 255, 255, 0, 255));
    CHECK(Is(g_child[0], 0x54, 105, 58) && Is(g_child[0], 0xf8, 16, 12) && Is(g_child[0], 0x7c, 6, 3) && Is(g_child[0], 0x108, 1.5f, 0.25f) && IsColour(g_child[0], 0x94, 255, 255, 0, 255));
    CHECK(Is(g_child[1], 0x54, 101, 60) && Is(g_child[1], 0xf8, 8, 13) && Is(g_child[1], 0x7c, 3, 6) && Is(g_child[1], 0x108, 0.75f, 0.5f) && IsColour(g_child[1], 0x94, 255, 0, 0, 255));
    Colour(g_parent, 0x94, 128, 128, 128, 128); Colour(g_table, 0x84, 128, 255, 255, 64);
    Draw(g_parent);
    CHECK(IsColour(g_table, 0x94, 64, 128, 128, 32) && IsColour(g_child[0], 0x94, 64, 128, 128, 32) && IsColour(g_child[1], 0x94, 64, 0, 128, 32));       // half of half, cut off
    Two(g_table, 0x54, 1, 1); g_bastard = false; Draw(g_parent); CHECK(strcmp(g_words, "component parent; ") == 0 && Is(g_table, 0x54, 1, 1));
    g_bastard = true; Draw(0); CHECK(strcmp(g_words, "component none; ") == 0 && Is(g_table, 0x54, 1, 1));
    puts("00550dc0_TEST PASS");
    return 0;
}
