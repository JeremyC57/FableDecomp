// CAIStateGroup_JackOfBladesStage1::Alloc() -- the AI state-group factory: new CAIStateGroup_JackOfBladesStage1 (operator new 0x00BFEA1A, 0x64 bytes), then a tail jump to the out-of-line default constructor 0x00903216 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_JackOfBladesStage1@@SIPAVCAIStateGroupBase@@XZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
template std::vector<CIntelligentPointer<CThing> >::~vector();
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009034D9, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_JackOfBladesStage1@@SIPAVCAIStateGroupBase@@XZ; push 0x64 = sizeof(CAIStateGroup_JackOfBladesStage1) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_JackOfBladesStage1@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00903216.
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_IMPLICIT_CTOR   // R1
#include "rebuild_abi.h"
#include "engine/C3DVector.h"      // the JackOfBladesBase update block names C3DVector before the class header declares it
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_OVERRIDES
#define FABLE_RETAIL_JACK_STAGE1_ONACTIVATE
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_JackOfBladesStage1::Alloc()
{
    return new CAIStateGroup_JackOfBladesStage1;
}