// Behaviour test for 0x00461695: the row's function writes the count, then each key and value in key order (root, then its right child), through the stream.
#include "../src/compiled/00/46/global_GFSerialiseMapBinaryOutfloatEObjectAugmentationT_00461695.cpp"
#include <stdio.h>
#include <string.h>

static long g_log[8]; static int g_n;
void CDataOutputStream::WriteSLONG(long v) { g_log[g_n++] = v; }
void CDataOutputStream::WriteFloat(float v) { g_log[g_n++] = (long)(v * 2.0f) + 1000; }
namespace std {
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_increment(_Rb_tree_node_base* n)
{
    if (n->_M_right != 0) { n = n->_M_right; while (n->_M_left != 0) n = n->_M_left; return n; }
    _Rb_tree_node_base* p = n->_M_parent;
    while (n == p->_M_right) { n = p; p = p->_M_parent; }
    return n->_M_right != p ? p : n;
}
}
typedef std::map<EObjectAugmentationType, float, std::less<EObjectAugmentationType>, std::allocator<std::pair<const EObjectAugmentationType, float> > > TMap;
struct SNode : std::_Rb_tree_node_base { long Key; float Value; };

int main()
{
    std::_Rb_tree_node_base head; SNode a, b;
    memset(&head, 0, sizeof(head)); memset(&a, 0, sizeof(a)); memset(&b, 0, sizeof(b));
    a.Key = 3; a.Value = 2.5f; b.Key = 7; b.Value = 4.5f;
    head._M_parent = &a; head._M_left = &a; head._M_right = &b; a._M_parent = &head; a._M_right = &b; b._M_parent = &a;
    void* tree[3] = { &head, (void*)2, 0 }; int stream[64];
    GFSerialiseMapBinaryOut(*(CDataOutputStream*)stream, *(const TMap*)tree);
    static const long want[5] = { 2, 3, 1005, 7, 1009 }; int full = g_n; bool ok = g_n == 5 && memcmp(g_log, want, sizeof(want)) == 0;
    head._M_parent = 0; head._M_left = head._M_right = &head; tree[1] = 0; g_n = 0;
    GFSerialiseMapBinaryOut(*(CDataOutputStream*)stream, *(const TMap*)tree);   // empty map: the count alone
    ok = ok && g_n == 1 && g_log[0] == 0;
    printf(ok ? "00461695_TEST PASS\n" : "00461695_TEST FAIL %d\n", full);
    return ok ? 0 : 1;
}
