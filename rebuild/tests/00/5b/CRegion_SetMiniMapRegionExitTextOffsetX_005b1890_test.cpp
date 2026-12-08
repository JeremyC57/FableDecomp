// Behaviour test for 0x005B1890: an STLport map iterator's post-increment (the row's model): it hands back the old node and steps `this` to the
// in-order successor through std::_Rb_global<bool>::_M_increment (0x004292C0; the shared stlport/fable_map.h body, emitted here). A
// three-node tree (b root, a left, c right; header rightmost c) is walked a -> b -> c -> header.
// Pass: 005b1890_TEST PASS
#include <cstdio>
#include "stlport/fable_map.h"
class CRegion { public: int m0; };
class CCharString { public: int h0; };
void __fastcall CRegion_SetMiniMapRegionExitTextOffsetX(CRegion* self, int edx, CCharString* out, float x);
static std::_Rb_tree_node_base* (__cdecl* volatile g_inc)(std::_Rb_tree_node_base*) = &std::_Rb_global<bool>::_M_increment;   // emits the COMDAT the row calls
int main()
{
    std::_Rb_tree_node_base H, a, b, c;
    H._M_color = false; H._M_parent = &b; H._M_left = &a; H._M_right = &c;
    b._M_color = true; b._M_parent = &H; b._M_left = &a; b._M_right = &c;
    a._M_color = true; a._M_parent = &b; a._M_left = 0; a._M_right = 0;
    c._M_color = true; c._M_parent = &b; c._M_left = 0; c._M_right = 0;
    std::_Rb_tree_node_base* seq[4] = { &a, &b, &c, &H };
    CCharString out; out.h0 = 0;
    CRegion r; r.m0 = (int)&a;
    for (int i = 0; i < 3; ++i) {
        CRegion_SetMiniMapRegionExitTextOffsetX(&r, 0, &out, 1.0f);
        if ((void*)(out.h0) != (void*)seq[i] || (void*)(r.m0) != (void*)seq[i + 1]) { std::printf("005b1890_TEST FAIL\n"); return 1; }
    }
    if (g_inc(&a) != &b) { std::printf("005b1890_TEST FAIL\n"); return 1; }
    std::printf("005b1890_TEST PASS\n");
    return 0;
}
