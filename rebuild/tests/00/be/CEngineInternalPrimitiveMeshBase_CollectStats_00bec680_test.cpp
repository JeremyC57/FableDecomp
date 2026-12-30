// Behaviour test for 0x00BEC680 CEngineInternalPrimitiveMeshBase::CollectStats(const C3DMeshInfo&, map&, EEnginePrimitiveStatIndex, unsigned long), linked with the row's object: vertices and triangles go in under
// the mesh, texture sizes under each texture's index (four maps a material, 0 is no map); any other index and a mesh that is not there add nothing.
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
namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
struct Entry : Node { unsigned long Key, Value; };
struct Map { Node* Header; long Count; long Compare; };
template <class T> class CCountedPointer { public: T* Data; long* Info; };
class C3DMesh2 { public: unsigned long GetVertexCount() const; unsigned long GetTriangleCount() const; char Raw[0xec]; };
class C3DMeshInfo { public: bool GetMesh(CCountedPointer<const C3DMesh2>& mesh, unsigned long lod, unsigned long flags) const; char Raw[8]; };
class CBankFile { public: unsigned long GetEntryDataSize(unsigned long index) const; char Raw[0x3e0]; };
static C3DMesh2 g_mesh; static C3DMeshInfo g_info; static CBankFile g_bank, g_textures; static long g_counted[3]; static bool g_there = true;
bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& mesh, unsigned long lod, unsigned long flags) const                                                                   // 0x00A25E70
{
    Word(this == &g_info && lod == 0 && flags == 4 && !mesh.Data ? "mesh; " : "mesh? "); if (g_there) { mesh.Data = &g_mesh; mesh.Info = g_counted; ++g_counted[0]; } return g_there;
}
unsigned long C3DMesh2::GetVertexCount() const { Word(this == &g_mesh ? "vertices; " : "vertices? "); return 111; }
unsigned long C3DMesh2::GetTriangleCount() const { Word(this == &g_mesh ? "triangles; " : "triangles? "); return 222; }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { Word(this == &g_textures ? "size " : "size? "); Number((long)index); Word("; "); return index * 10; }     // 0x009CC240
void __cdecl operator delete(void*) { Word("delete? "); }
extern "C" void __fastcall Collect(const C3DMeshInfo& info, Map& stats, long index, unsigned long);
#pragma comment(linker, "/alternatename:@Collect@16=?CollectStats@CEngineInternalPrimitiveMeshBase@@SIXABVC3DMeshInfo@@AAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z")
static Node g_header; static Map g_map;
static void Run(long index) { g_header.Red = false; g_header.Parent = 0; g_header.Left = g_header.Right = &g_header; g_map.Header = &g_header; g_map.Count = 0; g_words[0] = 0; Collect(g_info, g_map, index, 5); }
static unsigned long Find(unsigned long key) { Node* n = g_header.Parent; while (n && ((Entry*)n)->Key != key) n = key < ((Entry*)n)->Key ? n->Left : n->Right; return n ? ((Entry*)n)->Value : 0xffffffff; }

int main()
{
    static long materials[3][12]; Put(&g_mesh, 0x88, 3L); Put(&g_mesh, 0x8c, (void*)materials); g_counted[0] = 7;
    materials[0][4] = 5; materials[0][5] = 6; materials[0][7] = 8; materials[2][4] = 6; materials[2][6] = 1;  // material 1 has no map at all, map 6 is used twice
    Put(&g_info, 4, &g_bank); Put(&g_bank, 0x3d4, &g_textures);
    Run(0); CHECK(strcmp(g_words, "mesh; vertices; ") == 0 && g_map.Count == 1 && Find((unsigned long)&g_info) == 111 && g_counted[0] == 7);
    Run(1); CHECK(strcmp(g_words, "mesh; triangles; ") == 0 && g_map.Count == 1 && Find((unsigned long)&g_info) == 222 && g_counted[0] == 7);
    Run(2); CHECK(strcmp(g_words, "mesh; size 5; size 6; size 8; size 6; size 1; ") == 0 && g_map.Count == 4 && Find(5) == 50 && Find(6) == 60 && Find(8) == 80 && Find(1) == 10 && g_counted[0] == 7);
    Run(3); CHECK(strcmp(g_words, "mesh; ") == 0 && g_map.Count == 0 && g_counted[0] == 7);
    g_there = false; Run(0); CHECK(strcmp(g_words, "mesh; ") == 0 && g_map.Count == 0 && g_counted[0] == 7);
    puts("00bec680_TEST PASS");
    return 0;
}
