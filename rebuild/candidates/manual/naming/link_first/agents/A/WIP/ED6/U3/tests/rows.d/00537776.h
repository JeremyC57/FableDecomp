//T NUISystem::CList::CanMove asks CUIScreenUnitConverter::ConvertY: a height of the 480 line layout in lines of the screen, unchanged without relative coordinates
extern "C" { bool g_relative; float g_default_width = 640.0f, g_default_height = 480.0f, g_width, g_height; }
//A 013b8768 _g_relative
//A 01375cd8 _g_default_height
//A 013b8770 _g_height
extern "C" float __fastcall Y(float value);
//X 0052e4d0 Y 4
int main()
{
    for (int turn = 0; turn < 20000; ++turn) {
        g_relative = Random(3) != 0; g_width = (float)(320 + Random(2000)); g_height = (float)(200 + Random(1400)); float v = (float)(Random(20000) - 10000) / 16.0f;
        float y = Y(v), want = g_relative ? (float)((double)v / 480.0 * g_height) : v; CHECK(y == want);
    }
