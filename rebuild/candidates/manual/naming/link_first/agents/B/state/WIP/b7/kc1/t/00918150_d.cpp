// CAIStateGroup_Gaze::~CAIStateGroup_Gaze() -- the implicit destructor: GazeMarker (CIntelligentPointer<CThingGameObject> +0x14), then the base
//   ~CAIStateGroupBase expanded (Name CCharString +0x0C, tail jump to ~CBaseClass 0x0099A2E0); no vtable store.
// Leaf: ??1CAIStateGroup_Gaze@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00918150, 27 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+14h] ; call 0x00A01C10 ; lea ecx,[esi+0Ch] ;
//   call 0x0099EAE0 ; mov ecx,esi ; pop esi ; jmp 0x0099A2E0.
// Identity: its only callers are the deleting destructors 0x00918F30 (GazeOutside), 0x00918F70 (GazeAtHome) and 0x00918F90 (GazeAtWork), whose
//   base is CAIStateGroup_Gaze (RTTI); Gaze's own deleting destructor 0x00918EE0 has the same three calls expanded. FableWin.pdb
//   ??1CAIStateGroup_Gaze@@UAE@XZ (ai_state_group_gaze_out_of_window.obj); the class declares no destructor. Was a _Dest_val stand-in on a
//   {CCharString, SubB, SubA} pair, whose first destructor bound the name of 0x0099EAE0 to 0x0099A2E0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing; class CWorld; class CThingAICreature;
#include "engine/CAIStateGroupBase.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_Gaze.h"
#pragma inline_depth(1)
namespace {
void DestroyGaze(CAIStateGroup_Gaze& stateGroup)
{
    stateGroup.CAIStateGroup_Gaze::~CAIStateGroup_Gaze();
}
}
