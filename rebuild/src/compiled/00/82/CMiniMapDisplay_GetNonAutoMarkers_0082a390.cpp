// Leaf: ?GetNonAutoMarkers@CMiniMapDisplay@@QBEXAAV?$list@PBVCMarkerInfo@CMiniMapDisplay@@V?$allocator@PBVCMarkerInfo@CMiniMapDisplay@@@std@@@std@@@Z
// CMiniMapDisplay::GetNonAutoMarkers(CMarkerPtrList& found) -- append a pointer to every marker of the marker list (+0x20) whose AutoMarker byte (+0xc) is clear to the output pointer list (an STLport list push_back inlined: malloc @ 0x00BFEA0E for the 12-byte node, placement construction of the pointer, the node linked before the sentinel)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082A390, length 75 bytes.
// Callees: malloc @ 0x00BFEA0E (the STLport malloc allocator; `add esp,4`). The retail list sentinel is at +0x20 (engine/CMiniMapDisplay.h places Markers at +0x28), so the layout is local. Shape: `this` in ebp, the node in edi, the output list in ebx and its sentinel in esi (read before the allocation: the insert position is the end() iterator built first), the placement-new null test, `ret 4`.
// NF556 (2026-11-30): onto engine/CMiniMapDisplay.h (FABLE_RETAIL_CMINIMAPDISPLAY: Markers +0x20, the nested CMarkerInfo; _GETNONAUTOMARKERS
//   declares the const member) with the shared STLport list (push_back's node allocation and placement copy are the header's): self Ego_r + FableWin
//   ?GetNonAutoMarkers@CMiniMapDisplay@@QBEXAAV?$list@PBVCMarkerInfo@CMiniMapDisplay@@V?$allocator@PBVCMarkerInfo@CMiniMapDisplay@@@std@@@std@@@Z.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_GETNONAUTOMARKERS
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::GetNonAutoMarkers(std::list<const CMarkerInfo*>& markers) const
{
    for (std::list<CMarkerInfo>::const_iterator it = Markers.begin(); it != Markers.end(); ++it) {
        if (!it->AutoMarker)
            markers.push_back(&*it);
    }
}
