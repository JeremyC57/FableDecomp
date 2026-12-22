// std::vector<CScreenFilterSThingByPass>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3C8B, 35 bytes, thiscall, size TU.
// Name: Ego_r.pdb and FableWin.pdb; RunCutsceneMacro 0x00CBFB7D binds it here for its screen filter list.
// Callees: the range destructor std::__destroy_aux<CScreenFilterSThingByPass*> 0x00CD3625, free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x00CD319B.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
#pragma optimize("s", on)

template std::vector<CScreenFilterSThingByPass>::~vector();
