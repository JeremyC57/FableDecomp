//T NUISystem::CList::ComputeChildrenVisibility: its three helpers: ConvertX and ConvertY (the 640 * 480 layout on the screen) and C2DBoxF::ContainsPoint (left and top edge inside, right and bottom edge outside)
extern "C" { bool g_relative; float g_default_width = 640.0f, g_default_height = 480.0f, g_width, g_height; }
//A 013b8768 _g_relative
//A 01375cd8 _g_default_height
//A 013b8770 _g_height
//A 01375cd4 _g_default_width
//A 013b876c _g_width
extern "C" float __fastcall X(float value); extern "C" int __fastcall Contains(const float* box, void*, const float* point);
//X 0052e470 X 4
//X 00535cd0 Contains 12
extern "C" float __fastcall Y(float value);
//X 0052e4d0 Y 4
int main()
{
    for (int turn = 0; turn < 20000; ++turn) {
        g_relative = Random(3) != 0; g_width = (float)(320 + Random(2000)); g_height = (float)(200 + Random(1400)); float v = (float)(Random(20000) - 10000) / 16.0f;
        float y = Y(v), want = g_relative ? (float)((double)v / 480.0 * g_height) : v; CHECK(y == want);
        float x = X(v), want_x = g_relative ? (float)((double)v / 640.0 * g_width) : v; CHECK(x == want_x);
        float b[4], p[2]; for (int i = 0; i < 4; ++i) b[i] = (float)Random(8); p[0] = (float)Random(8); p[1] = (float)Random(8); CHECK(((Contains(b, 0, p) & 0xFF) != 0) == (p[0] >= b[0] && p[0] < b[2] && p[1] >= b[1] && p[1] < b[3]));
    }
