// Behaviour test for 0x00AE3920 CParticleProgram::RemapBoneIndices, linked with the row's object: the groups whose bone number is a key of the map stay, in their order, with the number the map gives; the others leave the list.
// C3DGroup2::SetBoneIndex is bound here. Every copy of a group has its own copy of the vertex blends.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base*, _Rb_tree_node_base*&) { printf("FAIL: the map must not grow\n"); exit(2); }
template <class T> class allocator; template <class T> struct less; template <class A, class B> struct pair;
template <class K, class V, class C, class A> class map { public: struct Node : _Rb_tree_node_base { K Key; V Value; }; _Rb_tree_node_base* Header; unsigned long Count; };
}
typedef std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > > Map;
template <class T> class CArray { public: T *First, *Last, *End; };
class C3DGroup2 { public: long BoneIndex; char *First, *Last, *End; void SetBoneIndex(long bone_index); };
static int g_sets = 0; void C3DGroup2::SetBoneIndex(long bone_index) { ++g_sets; BoneIndex = bone_index; }                          // 0x00AC4070
class CParticleProgram { public: static void Run(Map& m, CArray<C3DGroup2>& g) { RemapBoneIndices(m, g); } private: static void __fastcall RemapBoneIndices(Map& remap, CArray<C3DGroup2>& groups); };
static Map::Node g_nodes[8], g_header;
static std::_Rb_tree_node_base* Tree(const unsigned long* keys, int from, int to, std::_Rb_tree_node_base* parent)                    // keys in order, a tree of equal halves
{
    if (from >= to) return 0; int m = (from + to) / 2; Map::Node& n = g_nodes[m]; n.Red = false; n.Parent = parent; n.Key = keys[m]; n.Value = keys[m] * 7 % 50; n.Left = Tree(keys, from, m, &n); n.Right = Tree(keys, m + 1, to, &n); return &n;
}
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillRoom() { static void* p[24][16]; char room[0x1800]; int i, k; memset(room, g_fill, sizeof room); for (i = 0; i < 24; ++i) for (k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (i = 0; i < 24; ++i) for (k = 0; k < 16; ++k) free(p[i][k]); }
static void (*Dirty)() = FillRoom;
int main()
{
    static const unsigned long keys[7] = { 0, 2, 5, 7, 11, 40, 0xFFFFFFFF }; static const long bones[10] = { 1, 2, 5, 6, 7, 2, -1, 0, 40, 41 }; int count, groups, i, k;
    const int blend = 8;                                                                   // sizeof(C3DVertexBlend2)
    for (count = 0; count <= 7; ++count) for (groups = 0; groups <= 10; ++groups) {
        Map map; g_header.Red = true; map.Header = &g_header; map.Count = count; g_header.Parent = Tree(keys, 0, count, &g_header); g_header.Left = count ? (std::_Rb_tree_node_base*)&g_nodes[0] : &g_header; g_header.Right = count ? (std::_Rb_tree_node_base*)&g_nodes[count - 1] : &g_header;
        CArray<C3DGroup2> list; list.First = (C3DGroup2*)malloc(groups * sizeof(C3DGroup2) + 1); list.Last = list.End = list.First + groups; char* was[10]; g_sets = 0;
        for (i = 0; i < groups; ++i) { int size = i % 4 * blend; C3DGroup2& g = list.First[i]; g.BoneIndex = bones[i]; was[i] = g.First = (char*)malloc(size + 1); g.Last = g.End = g.First + size; memset(g.First, i + 1, size); }
        static Map::Node nodes[8]; memcpy(nodes, g_nodes, sizeof nodes); Dirty(); CParticleProgram::Run(map, list); CHECK(!memcmp(nodes, g_nodes, sizeof nodes));     // the table does not change
        for (i = k = 0; i < groups; ++i) {
            int at = 0; while (at < count && keys[at] != (unsigned long)bones[i]) ++at; if (at == count) continue;
            CHECK(k < list.Last - list.First); const C3DGroup2& g = list.First[k++]; int size = i % 4 * blend, b; CHECK((unsigned long)g.BoneIndex == keys[at] * 7 % 50 && g.Last - g.First == size && g.End >= g.Last); for (b = 0; b < size; ++b) CHECK(g.First[b] == i + 1);
        }
        CHECK(k == list.Last - list.First && g_sets == k && list.End >= list.Last && map.Header == &g_header && map.Count == (unsigned long)count);
        for (i = 0; i < k; ++i) free(list.First[i].First); if (list.First) free(list.First);
    }
    printf("00ae3920_TEST PASS\n");
    return 0;
}
