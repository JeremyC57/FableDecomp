// behaviour test for 0x0082E3D0 CScriptedMapBrush::GetThemeBlend(x, y, layer): inside the game area [TLX, BRX) x [TLY, BRY) it returns
// Cells[(y - TLY) * width - TLX + x].ThemeBlend[layer]; on or past any edge it returns 0.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/82/CScriptedMapBrush_GetThemeBlend_0082e3d0.cpp"

struct BrushFixture { unsigned char object[sizeof(CScriptedMapBrush)]; CScriptedMapBrush::CScriptedMapCell cells[12]; };

int main()
{
    static BrushFixture f;
    memset(&f, 0, sizeof(f));
    CScriptedMapBrush::CScriptedMapCell* cells = f.cells;
    memcpy(f.object + 0x08, &cells, sizeof(cells));             // Cells._M_start
    long box[4] = { -2, 5, 2, 8 };                              // 4 x 3
    memcpy(f.object + 0x38, box, sizeof(box));
    for (int i = 0; i < 12; ++i) { f.cells[i].ThemeBlend[0] = (unsigned char)(0x40 + i); f.cells[i].ThemeBlend[1] = (unsigned char)(0x80 + i); }
    const CScriptedMapBrush* brush = reinterpret_cast<const CScriptedMapBrush*>(f.object);
    if (brush->GetThemeBlend(-2, 5, 0) != 0x40 || brush->GetThemeBlend(1, 7, 1) != 0x80 + 11 || brush->GetThemeBlend(0, 6, 0) != 0x40 + 6)
    { printf("SCRIPTED_BRUSH_GET_BLEND_TEST FAIL 1\n"); return 1; }
    if (brush->GetThemeBlend(2, 6, 0) != 0 || brush->GetThemeBlend(-3, 6, 0) != 0 || brush->GetThemeBlend(0, 8, 1) != 0 || brush->GetThemeBlend(0, 4, 1) != 0)
    { printf("SCRIPTED_BRUSH_GET_BLEND_TEST FAIL 2\n"); return 2; }
    printf("SCRIPTED_BRUSH_GET_BLEND_TEST PASS\n");
    return 0;
}
