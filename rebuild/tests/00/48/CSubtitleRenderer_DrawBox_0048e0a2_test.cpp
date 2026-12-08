// Behaviour test for CSubtitleRenderer::DrawBox (0x0048E0A2; B12B run 8, mirrors the matched source): a copy of the nine-sprite
// layout over local models (graphic sizes by graphic id, render-target width, a handle-indexed sprite record); checks the 1.25%
// growth of the text box, every corner / edge / back rectangle, the handle index each sprite is set on, the back sprite's layer + 1,
// and that the middle-left, middle-right and back sprites are skipped when the text box is no taller than its corners.
#include <cstdio>
#include <cmath>

class C2DVector { public: float X, Y; C2DVector(float x, float y) : X(x), Y(y) {} C2DVector operator+(const C2DVector& o) const { return C2DVector(X + o.X, Y + o.Y); } };
class C2DExtentsF { public: float X, Y; C2DExtentsF(float x, float y) : X(x), Y(y) {} };
class C2DBoxF { public:
    float TLX, TLY, BRX, BRY;
    C2DBoxF(float a, float b, float c, float d) : TLX(a), TLY(b), BRX(c), BRY(d) {}
    C2DBoxF(const C2DVector& tl, const C2DExtentsF& e) : TLX(tl.X), TLY(tl.Y), BRX(tl.X + e.X), BRY(tl.Y + e.Y) {}
    float GetWidth() const { return BRX - TLX; }
    float GetHeight() const { return BRY - TLY; }
    C2DVector GetTLPos() const { return C2DVector(TLX, TLY); }
};
enum { TL, TM, TR, ML, MR, BL, BM, BR, BACK };
struct Sprite { int set; int graphic; int layer; float x0, y0, x1, y1; bool is_box; };
static Sprite g_handles[9];
static unsigned long g_w[9], g_h[9];
static int g_target_width;
static unsigned long GetGraphicMaxWidth(int g) { return g_w[g]; }
static unsigned long GetGraphicMaxHeight(int g) { return g_h[g]; }
static void SetPos(int handle, const C2DVector& p, int layer, int g) { Sprite s = { 1, g, layer, p.X, p.Y, 0, 0, false }; g_handles[handle] = s; }
static void SetBox(int handle, const C2DBoxF& b, int layer, int g) { Sprite s = { 1, g, layer, b.TLX, b.TLY, b.BRX, b.BRY, true }; g_handles[handle] = s; }

static void DrawBox(const C2DBoxF& original_text_box, int layer)
{
    C2DBoxF text_box = original_text_box;
    float offset = g_target_width * 0.0125f;
    text_box.TLX -= offset; text_box.TLY -= offset; text_box.BRX += offset; text_box.BRY += offset;
    float text_box_width = (text_box.GetWidth());
    float text_box_height = (text_box.GetHeight());
    C2DVector tl_pos = text_box.GetTLPos();
    SetPos(0, tl_pos, layer, TL);
    float tl_width = (float)GetGraphicMaxWidth(TL);
    float tr_width = (float)GetGraphicMaxWidth(TR);
    float tm_width = text_box_width - tr_width - tl_width;
    float tm_height = (float)GetGraphicMaxHeight(TM);
    SetBox(1, C2DBoxF(C2DVector(tl_pos.X + tl_width, tl_pos.Y), C2DExtentsF(tm_width, tm_height)), layer, TM);
    float tr_height = (float)GetGraphicMaxHeight(TR); (void)tr_height;
    float br_height = (float)GetGraphicMaxHeight(BR);
    SetPos(2, tl_pos + C2DVector(tl_width + tm_width, 0.0f), layer, TR);
    float tl_height = (float)GetGraphicMaxHeight(TL);
    float bl_height = (float)GetGraphicMaxHeight(BL);
    float ml_width = (float)GetGraphicMaxWidth(ML);
    float ml_height = text_box_height - tl_height - bl_height;
    C2DVector ml_pos = tl_pos + C2DVector(0.0f, tl_height);
    if (ml_height > 0.0f) SetBox(3, C2DBoxF(ml_pos, C2DExtentsF(ml_width, ml_height)), layer, ML);
    float mr_width = (float)GetGraphicMaxWidth(MR);
    float mr_coord_x = tl_pos.X + text_box_width - mr_width;
    if (ml_height > 0.0f) SetBox(5, C2DBoxF(C2DVector(mr_coord_x, ml_pos.Y), C2DExtentsF(mr_width, ml_height)), layer, MR);
    SetPos(6, C2DVector(tl_pos.X, tl_pos.Y + tl_height + ml_height), layer, BL);
    float bm_height = (float)GetGraphicMaxHeight(BM);
    float bm_coord_y = tl_pos.Y + text_box_height - bm_height;
    SetBox(7, C2DBoxF(C2DVector(tl_pos.X + tl_width, bm_coord_y), C2DExtentsF(tm_width, bm_height)), layer, BM);
    float br_width = (float)GetGraphicMaxWidth(BR);
    SetPos(8, C2DVector(tl_pos.X + text_box_width - br_width, tl_pos.Y + text_box_height - br_height), layer, BR);
    if (ml_height > 0.0f)
        SetBox(4, C2DBoxF(tl_pos + C2DVector(tl_width, tl_height), C2DExtentsF(text_box_width - (tl_width * 2.0f), text_box_height - (tl_height * 2.0f))), layer + 1, BACK);
}

static int g_fail = 0;
static void Near(float a, float b, const char* what) { if (std::fabs(a - b) > 0.001f) { std::printf("FAIL %s: %f v %f\n", what, a, b); g_fail = 1; } }
static void Check(int handle, int graphic, int layer, float x0, float y0, float x1, float y1, bool is_box)
{
    const Sprite& s = g_handles[handle];
    if (!s.set || s.graphic != graphic || s.layer != layer || s.is_box != is_box) { std::printf("FAIL handle %d\n", handle); g_fail = 1; return; }
    Near(s.x0, x0, "x0"); Near(s.y0, y0, "y0");
    if (is_box) { Near(s.x1, x1, "x1"); Near(s.y1, y1, "y1"); }
}

int main()
{
    // corners 10x8, edges: TM height 6, BM height 5, ML / MR width 4 / 3, BR 12x9, BL height 7, TR width 11
    for (int i = 0; i < 9; ++i) { g_w[i] = 10; g_h[i] = 8; }
    g_w[TR] = 11; g_h[TM] = 6; g_h[BM] = 5; g_w[ML] = 4; g_w[MR] = 3; g_w[BR] = 12; g_h[BR] = 9; g_h[BL] = 7;
    g_target_width = 800;                       // offset 10
    DrawBox(C2DBoxF(100, 50, 300, 150), 3);     // grown to (90,40)-(310,160): 220 x 120
    // tm_width = 220 - 11 - 10 = 199; ml_height = 120 - 8 - 7 = 105
    Check(0, TL, 3, 90, 40, 0, 0, false);
    Check(1, TM, 3, 100, 40, 299, 46, true);
    Check(2, TR, 3, 299, 40, 0, 0, false);
    Check(3, ML, 3, 90, 48, 94, 153, true);
    Check(5, MR, 3, 307, 48, 310, 153, true);
    Check(6, BL, 3, 90, 153, 0, 0, false);
    Check(7, BM, 3, 100, 155, 299, 160, true);
    Check(8, BR, 3, 298, 151, 0, 0, false);
    Check(4, BACK, 4, 100, 48, 300, 152, true);  // back: 220-20 x 120-16 at tl + (10,8)
    // a box no taller than its corners: ML / MR / back are not set
    for (int i = 0; i < 9; ++i) g_handles[i].set = 0;
    DrawBox(C2DBoxF(0, 0, 100, -5), 0);         // grown to (-10,-10)-(110,5): height 15 - 8 - 7 = 0
    if (g_handles[3].set || g_handles[5].set || g_handles[4].set) { std::printf("FAIL skipped sprites\n"); g_fail = 1; }
    if (!g_handles[0].set || !g_handles[1].set || !g_handles[2].set || !g_handles[6].set || !g_handles[7].set || !g_handles[8].set) { std::printf("FAIL always-set sprites\n"); g_fail = 1; }
    if (!g_fail) std::printf("0048e0a2_TEST PASS\n");
    return g_fail;
}