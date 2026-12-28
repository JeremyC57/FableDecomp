// Behaviour test for 0x0082E280, CScriptedMapBrush::GetGameArea. It links the row's object.
// The box at +0x38 of the brush is returned by reference: its address, for two brushes, and the brush is not changed.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@GameArea@4=?GetGameArea@CScriptedMapBrush@@QBEABVC2DBoxI@@XZ")

struct Box { long Values[4]; };
extern "C" const Box* __fastcall GameArea(const void* brush);

int main()
{
    static unsigned char brushes[2][0x54], before[2][0x54];
    for (int b = 0; b < 2; ++b) for (int i = 0; i < 0x54; ++i) brushes[b][i] = before[b][i] = (unsigned char)(i * 3 + 91 * b + 1);
    for (int b = 0; b < 2; ++b) if ((const unsigned char*)GameArea(brushes[b]) != brushes[b] + 0x38) { std::printf("0082e280_TEST FAIL\n"); return 1; }
    long box[4] = { -5, 17, 40, 1000000 }; std::memcpy(brushes[1] + 0x38, box, sizeof box); std::memcpy(before[1] + 0x38, box, sizeof box);
    const Box* area = GameArea(brushes[1]); for (int i = 0; i < 4; ++i) if (area->Values[i] != box[i]) { std::printf("0082e280_TEST FAIL\n"); return 1; }
    if (std::memcmp(brushes, before, sizeof before)) { std::printf("0082e280_TEST FAIL\n"); return 1; }
    std::printf("0082e280_TEST PASS\n");
    return 0;
}
