// CMarkerInfo::IsRotatedOnMap() -- true unless the marker's icon (+8) is one of the five fixed (non-rotating) gui icons of the gui def (PeekGuiDef @ 0x00438570 -> +0x958: the dwords +0x28, +0x18, +0x1c, +0x20, +0x24)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082A230, length 64 bytes.
// Leaf: IsRotatedOnMap
// Callees: PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments). Shape: five compares with one shared false exit, `ret`.
struct SGuiMarkerIcons_0082a230 {
    unsigned char _pad00[0x18];
    long m_iconA;                                  // +0x18
    long m_iconB;                                  // +0x1c
    long m_iconC;                                  // +0x20
    long m_iconD;                                  // +0x24
    long m_iconE;                                  // +0x28
};
class CPlayerGuiDef { public:
    unsigned char           _pad00[0x958];
    SGuiMarkerIcons_0082a230* m_pMarkerIcons;      // +0x958
};
class CPlayerGui {
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();   // 0x00438570
};   // 0x00438570

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_MARKER_DRAW_PASS26
#include "engine/CMiniMapDisplay.h"

bool CMiniMapDisplay::CMarkerInfo::IsRotatedOnMap() const
{
    SGuiMarkerIcons_0082a230* icons = CPlayerGui::PeekGuiDef().m_pMarkerIcons;
    if (GraphicIndex == icons->m_iconE || GraphicIndex == icons->m_iconA || GraphicIndex == icons->m_iconB || GraphicIndex == icons->m_iconC || GraphicIndex == icons->m_iconD)
        return false;
    return true;
}