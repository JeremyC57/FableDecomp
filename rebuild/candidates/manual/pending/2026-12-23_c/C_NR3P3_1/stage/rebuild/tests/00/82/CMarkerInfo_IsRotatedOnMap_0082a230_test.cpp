// Behaviour test for 0x0082A230 CMiniMapDisplay::CMarkerInfo::IsRotatedOnMap() const, linked with the row's object (the test only declares the function): a marker
// is not rotated if its graphic (+8) is one of the numbers 6 to 10 of the marker graphics in the GUI definition (+0x958).
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s, %d\n", __LINE__, #c, i); return 1; } } while (0)
class CPlayerGuiDef { public: unsigned char Data[0x958]; const long* First; const long* Last; const long* End; };
static CPlayerGuiDef g_def; static int g_asked = 0;
class CPlayerGui { public: static const CPlayerGuiDef& __fastcall PeekGuiDef(); };
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { ++g_asked; return g_def; }                                // 0x00438570
class CMiniMapDisplay { public: class CMarkerInfo { public: long Pad[2]; long Graphic; long Pad2[5]; bool IsRotatedOnMap() const; }; };
int main()
{
    int i; static long graphics[14]; for (i = 0; i < 14; ++i) graphics[i] = 100 + i * 7;
    memset(&g_def, 0x5A, sizeof(g_def)); g_def.First = graphics; g_def.Last = g_def.End = graphics + 14;
    for (i = 0; i < 300; ++i) {
        CMiniMapDisplay::CMarkerInfo m, before; memset(&m, 0x5A, sizeof(m)); m.Graphic = i; before = m;
        bool fixed = i == 142 || i == 149 || i == 156 || i == 163 || i == 170;                                         // the numbers 6, 7, 8, 9 and 10
        CHECK(m.IsRotatedOnMap() == !fixed && memcmp(&m, &before, sizeof(m)) == 0 && g_asked == i + 1);
    }
    printf("0082a230_TEST PASS\n");
    return 0;
}
