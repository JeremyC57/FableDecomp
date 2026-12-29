// CMiniMapDisplay::AddAutoMarker(const CThing& thing, long graphic_index) -- puts a marker for the thing behind the others, if it has a graphic
// Leaf: ?AddAutoMarker@CMiniMapDisplay@@IAEXABVCThing@@J@Z
// Name: all three PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082A500, 98 bytes.
// Callees: the constructor 0x00A01B10, SetPItem 0x00A01B90 and the destructor 0x00A01C10 of the pointer base, std::list<CMarkerInfo>::insert 0x0082C920.
// Callers: the ten functions Initialise..Markers, 0x0082A9A7 to 0x0082B9F0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::AddAutoMarker(const CThing& thing, long graphic_index)
{
    if (graphic_index > 0)
        Markers.push_back(CMarkerInfo(thing, graphic_index, true));
}
