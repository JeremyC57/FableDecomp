// CAIStateGroup_JackOfBladesStage2::Alloc() -- the AI state-group factory: new CAIStateGroup_JackOfBladesStage2 (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x00903095 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_JackOfBladesStage2@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00903280, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_JackOfBladesStage2@@SIPAVCAIStateGroupBase@@XZ; push 0x54 = sizeof(CAIStateGroup_JackOfBladesStage2) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_JackOfBladesStage2@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00903095.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_STAGE2_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE2_ALLOC_DECLS
#include "rebuild_abi.h"
#include "engine/C3DVector.h"      // the JackOfBladesBase update block names C3DVector before the class header declares it
#include "engine/CAIStateGroup_JackOfBladesStage2.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_JackOfBladesStage2::Alloc()
{
    return new CAIStateGroup_JackOfBladesStage2;
}