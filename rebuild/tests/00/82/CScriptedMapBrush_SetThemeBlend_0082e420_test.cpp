// behaviour test for 0x0082E420 CScriptedMapBrush::SetThemeBlend(x, y, blend, layer): inside the game area [TLX, BRX) x [TLY, BRY) the blend is
// stored in Cells[(y - TLY) * width - TLX + x].ThemeBlend[layer]; a point on or past any edge leaves every cell untouched.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/82/CScriptedMapBrush_SetThemeBlend_0082e420.cpp"

struct BrushFixture { unsigned char object[sizeof(CScriptedMapBrush)]; CScriptedMapBrush::CScriptedMapCell cells[12]; };

static void SetBox(BrushFixture& f, long tlx, long tly, long brx, long bry)
{
    long box[4] = { tlx, tly, brx, bry };
    memcpy(f.object + 0x38, box, sizeof(box));
}

int main()
{
    static BrushFixture f;
    memset(&f, 0, sizeof(f));
    CScriptedMapBrush::CScriptedMapCell* cells = f.cells;
    memcpy(f.object + 0x08, &cells, sizeof(cells));             // Cells._M_start
    SetBox(f, 10, 20, 13, 23);                                  // 3 x 3
    CScriptedMapBrush* brush = reinterpret_cast<CScriptedMapBrush*>(f.object);
    brush->SetThemeBlend(11, 21, 0xB6, 1);
    if (f.cells[4].ThemeBlend[1] != 0xB6 || f.cells[4].ThemeBlend[0] != 0) { printf("SCRIPTED_BRUSH_SET_BLEND_TEST FAIL 1\n"); return 1; }
    brush->SetThemeBlend(12, 22, 0x11, 0);
    if (f.cells[8].ThemeBlend[0] != 0x11) { printf("SCRIPTED_BRUSH_SET_BLEND_TEST FAIL 2\n"); return 2; }
    brush->SetThemeBlend(10, 20, 0x22, 0);
    if (f.cells[0].ThemeBlend[0] != 0x22) { printf("SCRIPTED_BRUSH_SET_BLEND_TEST FAIL 3\n"); return 3; }
    BrushFixture before; memcpy(&before, &f, sizeof(f));
    brush->SetThemeBlend(13, 21, 0xCC, 0);                      // x == BRX
    brush->SetThemeBlend(9, 21, 0xCC, 0);                       // x < TLX
    brush->SetThemeBlend(11, 23, 0xCC, 0);                      // y == BRY
    brush->SetThemeBlend(11, 19, 0xCC, 0);                      // y < TLY
    if (memcmp(&before, &f, sizeof(f)) != 0) { printf("SCRIPTED_BRUSH_SET_BLEND_TEST FAIL 4\n"); return 4; }
    printf("SCRIPTED_BRUSH_SET_BLEND_TEST PASS\n");
    return 0;
}
