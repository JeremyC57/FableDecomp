// Leaf: ?SetMarkerGraphic@CMiniMapDisplay@@QAEXABVCThing@@J@Z
// CMiniMapDisplay::SetMarkerGraphic(const CThing* thing, long graphicIndex) -- for a positive index, find the marker bound to the thing in the marker list (+0x20; SGI __find_if @ 0x0082C720 with the CIsMarkerBoundToThing predicate) and set its GraphicIndex (+8 of the marker)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082A340, length 62 bytes.
// Callees: __find_if @ 0x0082C720 (`__fastcall`: the hidden iterator result in ecx, the iterator-category tag by const reference in edx, first / last / predicate on the stack; the two iterators have a user copy constructor and are built in their slots, the predicate is a plain word). The result temporary and the empty tag share the dead `graphicIndex` slot (the index lives in ebx). The retail list sentinel is at +0x20 (engine/CMiniMapDisplay.h places Markers at +0x28 behind a 0x10-byte MarkerPrimitiveHandles that retail does not have at that offset), so the layout is local. Shape: `this` in esi, the thing in edi, `ret 8`.
// Naming (NF491 sr491): self ?SetMarkerGraphic@CMiniMapDisplay@@QAEXPBVCThing@@J@Z -> ?SetMarkerGraphic@CMiniMapDisplay@@QAEXABVCThing@@J@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_SETMARKERGRAPHIC
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CMINIMAPDISPLAY_BOUNDTOTHING_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::SetMarkerGraphic(const CThing& thing, long graphicIndex)
{
    if (graphicIndex > 0) {
        std::list<CMiniMapDisplay::CMarkerInfo>::iterator it = std::find_if(Markers.begin(), Markers.end(), CIsMarkerBoundToThing(thing));
        if (it != Markers.end())
            it->GraphicIndex = graphicIndex;
    }
}
