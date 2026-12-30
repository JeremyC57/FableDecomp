// std::list<CMiniMapDisplay::CMarkerInfo>::insert(position, x) -- a new node with a copy of the marker, in front of the position
// Leaf: ?insert@?$list@VCMarkerInfo@CMiniMapDisplay@@V?$allocator@VCMarkerInfo@CMiniMapDisplay@@@std@@@std@@QAE?AU?$_List_iterator@VCMarkerInfo@CMiniMapDisplay@@U?$_Nonconst_traits@VCMarkerInfo@CMiniMapDisplay@@@std@@@2@U32@ABVCMarkerInfo@CMiniMapDisplay@@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0082C920, 95 bytes.
// Callers: CMiniMapDisplay::AddAutoMarker 0x0082A54C, AddMarker 0x0082B3DC, 0x0082CA71.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CMiniMapDisplay.h"

template std::list<CMiniMapDisplay::CMarkerInfo>::iterator std::list<CMiniMapDisplay::CMarkerInfo>::insert(std::list<CMiniMapDisplay::CMarkerInfo>::iterator, const CMiniMapDisplay::CMarkerInfo&);
