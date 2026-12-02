// Behaviour test for 0x00643CDA NPlayerGui::GFAnchorToBottomLeft (wfm4 STAM: now an Option S thin row of the 0x00652FA4 source, whose object
// needs the whole Draw TU's externals, so the test no longer links it). The row body is pasted verbatim from that source and compiled on the
// engine headers (C2DVector, C2DExtentsI, CDisplayManager, NPlayerGui_Graphics with FABLE_RETAIL_NPLAYERGUI_ANCHORS). The display manager's
// GetRenderTargetDimensions is stubbed here (counts calls, checks the receiver): a 640x480 GUI position is moved by (render-target height - 480)
// in Y, X unchanged, the argument untouched.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_NPLAYERGUI_ANCHORS
#define FABLE_RETAIL_SCOPED_PTR
#include <stdio.h>
#include "engine/C2DVector.h"
#include "engine/NPlayerGui_Graphics.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
static long g_w, g_h; static int g_calls, g_fail; static unsigned char g_obj[0x2cc];
CDisplayManager* GPDisplayManager = (CDisplayManager*)g_obj;
const C2DExtentsI CDisplayManager::GetRenderTargetDimensions()
{
    ++g_calls; if ((void*)this != (void*)g_obj) ++g_fail;
    C2DExtentsI r; r.X = g_w; r.Y = g_h; return r;
}
namespace NPlayerGui {
// ---- row body (rebuild/src/compiled/00/65/NPlayerGuiCDrawQuickAccessIcons_Draw_00652fa4.cpp), verbatim ----
C2DVector __fastcall GFAnchorToBottomLeft(const C2DVector& pos)      // 0x00643CDA (Option S: thin row 0x00643CDA)
{
    return C2DVector(pos.X, (float)GPDisplayManager->GetRenderTargetDimensions().Y + pos.Y - 480.0f);
}
// ---- end of row body ----
}
static void Case(float x, float y, long w, long h)
{
    g_w = w; g_h = h; g_calls = 0;
    C2DVector p(x, y);
    C2DVector r = NPlayerGui::GFAnchorToBottomLeft(p);
    float want = (float)h + y - 480.0f;
    if (r.X != x || r.Y != want || g_calls != 1 || p.X != x || p.Y != y) { ++g_fail; printf("FAIL %g %g %ld %ld -> %g %g (want %g %g) calls %d\n", x, y, w, h, r.X, r.Y, x, want, g_calls); }
}
int main()
{
    Case(100.0f, 50.0f, 1280, 960);     // taller target: Y moves down by 480
    Case(100.0f, 50.0f, 640, 480);      // the layout size: unchanged
    Case(-7.5f, 479.0f, 800, 600);
    Case(3.0f, -20.0f, 1024, 768);
    Case(640.0f, 0.0f, 480, 640);       // width and height differ both ways: only the height is used
    Case(0.25f, 12.5f, 2048, 0);
    printf(g_fail ? "00643cda_TEST FAIL\n" : "00643cda_TEST PASS\n");
    return g_fail ? 1 : 0;
}
