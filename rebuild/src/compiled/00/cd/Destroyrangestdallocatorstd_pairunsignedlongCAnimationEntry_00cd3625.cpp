// std::__destroy_aux<CScreenFilterSThingByPass*>(first, last, const __false_type&) -- STLport 4.6 range destructor: run the CScriptThing destructor of each 16-byte element
// Leaf: ??$__destroy_aux@PAUCScreenFilterSThingByPass@@@std@@YIXPAUCScreenFilterSThingByPass@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3625, size TU, `__fastcall`, `ret 4`.
// Identity: called by ~vector<CScreenFilterSThingByPass> 0x00CD3C8B; stride 16 is that struct (CScriptThing +0x00, bool +0x0c), and the element destructor called is ~CScriptThing 0x004AA840.
//   STLport template name: in no PDB (those builds use Dinkumware), so descriptive.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x00CD2725.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
#pragma optimize("s", on)

template void __fastcall std::__destroy_aux<CScreenFilterSThingByPass*>(CScreenFilterSThingByPass* first, CScreenFilterSThingByPass* last, const std::__false_type&);
