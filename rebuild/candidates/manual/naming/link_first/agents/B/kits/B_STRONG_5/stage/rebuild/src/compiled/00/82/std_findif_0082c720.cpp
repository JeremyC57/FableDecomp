// Leaf: ??$__find_if@U?$_List_iterator@VCMarkerInfo@CMiniMapDisplay@@U?$_Nonconst_traits@VCMarkerInfo@CMiniMapDisplay@@@std@@@std@@VCIsMarkerBoundToThing@CMiniMapDisplay@@@std@@YI?AU?$_List_iterator@VCMarkerInfo@CMiniMapDisplay@@U?$_Nonconst_traits@VCMarkerInfo@CMiniMapDisplay@@@std@@@0@U10@0VCIsMarkerBoundToThing@CMiniMapDisplay@@ABUinput_iterator_tag@0@@Z
// std::find_if(std::list<CMarkerInfo>::iterator first, std::list<CMarkerInfo>::iterator last, CIsMarkerBoundToThing pred) -- finds the first non-automatic minimap marker bound to a thing
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082C720, 71 bytes, `ret 0Ch`. Callers: CMiniMapDisplay::SetMarkerGraphic 0x0082A369, the
// markers' remove_if 0x0082C880. Callee: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the marker's PThing).
// CMarkerInfo comes from the engine header (PThing is opaque `unsigned char[8]` there, read through the intelligent-pointer view).
// SGI find_if, `__fastcall` with the hidden iterator result in ecx.
// Shape: the marker address is kept in edi (`lea edi,[esi+8]`), `last` is re-read from its slot (no free register).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_SETMARKERGRAPHIC
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CMINIMAPDISPLAY_BOUNDTOTHING_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CMiniMapDisplay.h"

template std::list<CMiniMapDisplay::CMarkerInfo>::iterator FABLE_FASTCALL
std::__find_if<std::list<CMiniMapDisplay::CMarkerInfo>::iterator, CMiniMapDisplay::CIsMarkerBoundToThing>(std::list<CMiniMapDisplay::CMarkerInfo>::iterator, std::list<CMiniMapDisplay::CMarkerInfo>::iterator, CMiniMapDisplay::CIsMarkerBoundToThing, const std::input_iterator_tag&);
