// Behaviour test for CStateBlockFunctionSold::Apply (0x009DF060), compiled from the row itself over the shared headers: through
// GFGetSystemManager -> display manager (+0x60) -> render manager (+0x08), each render / texture-stage state the solid block sets gets the
// D3D value of its mode (looked up in CRenderStateManager's translation tables), is recorded once on the capture stack (with the stale
// value it replaced) and queued once
// for realisation; states already at the wanted value (alpha blend / alpha test off on a cleared manager) are left alone, and applying
// the block again changes nothing. Raw buffers carry the retail layouts (tracked state: requested value +4, capture mask +8, queued +0x10;
// manager: capture stack +0x8, dirty list +0x2008, capture count +0x2808, dirty count +0x280C, active capture mask +0x2814).
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/9d/CStateBlockFunctionSold_Apply_009df060.cpp"

// The engine-enum -> D3D tables (D3D9 constants: D3DBLEND_ZERO.., D3DCMP_NEVER.., D3DTEXF_POINT.., D3DTOP_DISABLE.., D3DTA_CURRENT..).
unsigned long CRenderStateManager::D3DAlphaBlendModeTable[13] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };
unsigned long CRenderStateManager::D3DZBufferFuncModeTable[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
unsigned long CRenderStateManager::D3DTextureFilterModeTable[3] = { 1, 2, 3 };
unsigned long CRenderStateManager::D3DTextureOperationModeTable[24] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
unsigned long CRenderStateManager::D3DTextureArgumentModeTable[20] = { 1, 0, 2, 3, 4, 0x11, 0x10, 0x12, 0x13, 0x14, 0x21, 0x20, 0x22, 0x23, 0x24, 0x31, 0x30, 0x32, 0x33, 0x34 };

static unsigned g_system[0x80 / 4], g_display[0x10 / 4], g_manager[0x3600 / 4];
CSystemManager* FABLE_FASTCALL GFGetSystemManager() { return (CSystemManager*)g_system; }

template<class T> static T& At(void* base, unsigned off) { return *(T*)((char*)base + off); }
static int Fail(int n) { printf("FABLETLC_STATE_BLOCK_SOLD_BEHAVIOR FAIL %d\n", n); return 1; }

struct Expect { unsigned offset; unsigned long value; };

int main()
{
    At<void*>(g_system, 0x60) = g_display; At<void*>(g_display, 0x08) = g_manager;
    const Expect changed[] = {
        { 0x291C, 2 }, { 0x2930, 1 }, { 0x2868, 1 }, { 0x2854, 1 },
        { 0x287C, 4 },
        { 0x3344, 2 }, { 0x33E4, 0 }, { 0x3484, 2 },
        { 0x3524, 0 },
        { 0x3204, 4 }, { 0x32A4, 4 }, { 0x3218, 1 },
        { 0x32B8, 1 },
        { 0x30C4, 2 }, { 0x3164, 2 },
    };
    const unsigned count = sizeof(changed) / sizeof(changed[0]);
    for (unsigned i = 0; i < count; ++i) At<unsigned long>(g_manager, changed[i].offset + 4) = 0xEEEE;   // stale values
    CStateBlockFunctionSold block;
    CStateBlockFunctionBase* base = &block;
    base->Apply();                                       // through the vtable, as the engine calls it
    for (unsigned i = 0; i < count; ++i) {
        void* state = (char*)g_manager + changed[i].offset;
        if (At<unsigned long>(state, 4) != changed[i].value || At<unsigned long>(state, 0x10) != 1) return Fail(10 + i);
        if (At<void*>(g_manager, 0x8 + 8 * i) != state || At<unsigned long>(g_manager, 0xC + 8 * i) != 0xEEEE) return Fail(30 + i);
        if (At<void*>(g_manager, 0x2008 + 4 * i) != state) return Fail(50 + i);
    }
    if (At<unsigned long>(g_manager, 0x28B8 + 4) || At<unsigned long>(g_manager, 0x28B8 + 0x10)) return Fail(2);   // alpha blend: off already
    if (At<unsigned long>(g_manager, 0x28CC + 4) || At<unsigned long>(g_manager, 0x28CC + 0x10)) return Fail(3);   // alpha test: off already
    if (At<unsigned long>(g_manager, 0x2808) != count || At<unsigned long>(g_manager, 0x280C) != count) return Fail(4);
    base->Apply();                                       // again: nothing changes, nothing captured or queued twice
    if (At<unsigned long>(g_manager, 0x2808) != count || At<unsigned long>(g_manager, 0x280C) != count) return Fail(5);
    printf("FABLETLC_STATE_BLOCK_SOLD_BEHAVIOR PASS\n");
    return 0;
}
