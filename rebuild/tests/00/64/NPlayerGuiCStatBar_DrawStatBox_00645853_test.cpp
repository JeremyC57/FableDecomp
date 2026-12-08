// Behaviour test for NPlayerGui::CStatBar::DrawStatBox (0x00645853; B12B run 9, mirrors the matched source): a copy of the stat-box layout
// over local models (graphic sizes by graphic id, render-target width, string width, a handle-indexed sprite record, the GUI alpha scale);
// checks the text-width growth of the middle, the mirrored / fudged / centred positions, the start-or-icon choice for handle 0, the middle
// box rectangle on handle 1, the end-or-mirrored-icon on handle 2 (with the right offset) and the scaled alpha on every sprite.
#include <cstdio>
#include <cmath>

class C2DVector { public: float X, Y; C2DVector() {} C2DVector(float x, float y) : X(x), Y(y) {}
    C2DVector& operator+=(const C2DVector& o) { X += o.X; Y += o.Y; return *this; }
    C2DVector operator+(const C2DVector& o) const { return C2DVector(X + o.X, Y + o.Y); } };
class C2DExtentsF { public: float X, Y; C2DExtentsF(float x, float y) : X(x), Y(y) {} };
class C2DBoxF { public: float TLX, TLY, BRX, BRY;
    C2DBoxF(const C2DVector& tl, const C2DExtentsF& e) : TLX(tl.X), TLY(tl.Y), BRX(tl.X + e.X), BRY(tl.Y + e.Y) {}
    C2DVector GetTRPos() const { return C2DVector(BRX, TLY); } };
struct Def { float StatBoxMaxWidth; long StatBoxMiddleGraphic; C2DVector StatBoxLeftOffset, StatBoxRightOffset; long StatBoxStartGraphic, StatBoxEndGraphic; };
struct Sprite { int set, graphic, layer, alpha; float x0, y0, x1, y1; bool box; };
enum { LAYER_2 = 69, LAYER_3 = 70 };
static Sprite g_h[3];
static unsigned long g_w[16], g_hgt[16];
static int g_target_width;
static float g_text_width, g_alpha_scale;
static Def g_def;
static unsigned char ScaleAlpha(unsigned char a) { return (unsigned char)(a * g_alpha_scale); }
static void SetPos(int h, const C2DVector& p, int layer, int g, int a) { Sprite s = { 1, g, layer, a, p.X, p.Y, 0, 0, false }; g_h[h] = s; }
static void SetBox(int h, const C2DBoxF& b, int layer, int g, int a) { Sprite s = { 1, g, layer, a, b.TLX, b.TLY, b.BRX, b.BRY, true }; g_h[h] = s; }

static void DrawStatBox(const C2DVector& tl_pos, long icon_graphic, unsigned char alpha, bool mirror, bool centre, bool fudge)
{
    const Def& gui_def = g_def;
    C2DVector draw_pos(tl_pos);
    if (mirror) draw_pos.X = g_target_width - draw_pos.X;
    C2DVector mid_pos;
    float mid_width = gui_def.StatBoxMaxWidth;
    float text_width = g_text_width;
    if (!mirror && text_width > 33.0f) mid_width += text_width - 33.0f;
    else if (mirror && fudge) mid_width += text_width - 37.0f;
    if (mirror && fudge) draw_pos.X -= g_w[gui_def.StatBoxStartGraphic] + mid_width + 6.0f;
    if (centre) draw_pos.X = (g_target_width - 16.0f - mid_width) / 2.0f;
    if (mirror || icon_graphic == 0) {
        draw_pos += gui_def.StatBoxLeftOffset; mid_pos = draw_pos;
        SetPos(0, draw_pos, LAYER_3, gui_def.StatBoxStartGraphic, ScaleAlpha(alpha));
    } else {
        mid_pos = draw_pos; mid_pos += gui_def.StatBoxLeftOffset;
        SetPos(0, draw_pos, LAYER_2, icon_graphic, ScaleAlpha(alpha));
    }
    float icon_width = 0;
    if (icon_graphic > 0) icon_width = (float)g_w[icon_graphic]; else icon_width = (float)g_w[gui_def.StatBoxStartGraphic];
    float mid_height = (float)g_hgt[gui_def.StatBoxMiddleGraphic];
    float mid_coord_x = mid_pos.X + icon_width / 2.0f;
    if (icon_graphic == 0) mid_coord_x += icon_width / 2.0f;
    float end_width = (float)g_w[gui_def.StatBoxEndGraphic];
    C2DBoxF middle_box(C2DVector(mid_coord_x, mid_pos.Y), C2DExtentsF(mid_width - end_width, mid_height));
    SetBox(1, middle_box, LAYER_3, gui_def.StatBoxMiddleGraphic, ScaleAlpha(alpha));
    if (mirror && icon_graphic > 0) SetPos(2, middle_box.GetTRPos() + gui_def.StatBoxRightOffset, LAYER_2, icon_graphic, ScaleAlpha(alpha));
    else SetPos(2, middle_box.GetTRPos(), LAYER_3, gui_def.StatBoxEndGraphic, ScaleAlpha(alpha));
}

static int g_fail;
static void check(bool c, const char* what) { if (!c) { std::printf("FAIL %s\n", what); g_fail = 1; } }
static bool eq(float a, float b) { return std::fabs(a - b) < 1e-3f; }

int main()
{
    g_def.StatBoxMaxWidth = 50.0f; g_def.StatBoxMiddleGraphic = 2; g_def.StatBoxLeftOffset = C2DVector(3.0f, 4.0f);
    g_def.StatBoxRightOffset = C2DVector(-5.0f, 7.0f); g_def.StatBoxStartGraphic = 1; g_def.StatBoxEndGraphic = 3;
    g_w[1] = 10; g_w[2] = 1; g_w[3] = 12; g_w[5] = 20; g_hgt[2] = 9; g_target_width = 640; g_alpha_scale = 0.5f;
    // 1: not mirrored, icon 5, wide text (60 -> middle grows by 27)
    g_text_width = 60.0f; DrawStatBox(C2DVector(100.0f, 200.0f), 5, 200, false, false, false);
    check(g_h[0].graphic == 5 && g_h[0].layer == LAYER_2 && eq(g_h[0].x0, 100.0f) && eq(g_h[0].y0, 200.0f), "icon sprite");
    check(g_h[0].alpha == 100 && g_h[1].alpha == 100 && g_h[2].alpha == 100, "alpha scaled");
    check(g_h[1].box && eq(g_h[1].x0, 113.0f) && eq(g_h[1].y0, 204.0f) && eq(g_h[1].x1, 113.0f + 65.0f) && eq(g_h[1].y1, 213.0f), "middle box 1");
    check(g_h[2].graphic == 3 && g_h[2].layer == LAYER_3 && eq(g_h[2].x0, 178.0f) && eq(g_h[2].y0, 204.0f), "end sprite 1");
    // 2: mirrored + fudge, icon 5, text 40 -> mid 53; x = 640-100 = 540, minus 10+53+6 = 471
    g_text_width = 40.0f; DrawStatBox(C2DVector(100.0f, 200.0f), 5, 255, true, false, true);
    check(g_h[0].graphic == 1 && g_h[0].layer == LAYER_3 && eq(g_h[0].x0, 474.0f) && eq(g_h[0].y0, 204.0f), "start sprite mirrored");
    check(eq(g_h[1].x0, 484.0f) && eq(g_h[1].x1, 484.0f + 41.0f), "middle box mirrored");
    check(g_h[2].graphic == 5 && g_h[2].layer == LAYER_2 && eq(g_h[2].x0, 520.0f) && eq(g_h[2].y0, 211.0f), "mirrored icon on the right");
    // 3: no icon, centred, narrow text: x = (640-16-50)/2 = 287 (+3 left offset); middle starts after a whole start width
    g_text_width = 20.0f; DrawStatBox(C2DVector(100.0f, 50.0f), 0, 10, false, true, false);
    check(g_h[0].graphic == 1 && eq(g_h[0].x0, 290.0f) && eq(g_h[0].y0, 54.0f) && g_h[0].alpha == 5, "start sprite centred");
    check(eq(g_h[1].x0, 300.0f) && eq(g_h[1].x1, 338.0f) && eq(g_h[1].y1, 63.0f), "middle box no icon");
    check(g_h[2].graphic == 3 && eq(g_h[2].x0, 338.0f), "end sprite no icon");
    if (!g_fail) std::printf("00645853_TEST PASS\n");
    return g_fail;
}