// CMiniMapDisplay::CMarkerInfo::IsRotatedOnMap() const -- true unless the marker's graphic (+8) is one of the numbers 6 to 10 of the marker graphics in the GUI definition (+0x958, offsets +0x18 to +0x28)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082A230, length 49 bytes.
// Leaf: ?IsRotatedOnMap@CMarkerInfo@CMiniMapDisplay@@QBE_NXZ
// Callees: PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments). Shape: five compares with one shared false exit, `ret`.
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF_DECL
#define FABLE_RETAIL_CPLAYERGUIDEF_MINIMAPMARKERGRAPHICS
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_MARKER_DRAW_PASS26
#include "engine/CMiniMapDisplay.h"
class CPlayerGuiDef;
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"

bool CMiniMapDisplay::CMarkerInfo::IsRotatedOnMap() const
{
    const CPlayerGuiDef& def = CPlayerGui::PeekGuiDef();
    if (GraphicIndex == def.MiniMapMarkerGraphics[10] || GraphicIndex == def.MiniMapMarkerGraphics[6] || GraphicIndex == def.MiniMapMarkerGraphics[7] || GraphicIndex == def.MiniMapMarkerGraphics[8] || GraphicIndex == def.MiniMapMarkerGraphics[9])
        return false;
    return true;
}
