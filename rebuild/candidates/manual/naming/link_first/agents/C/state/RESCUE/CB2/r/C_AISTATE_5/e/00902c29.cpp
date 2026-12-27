// CAIStateGroup_WhisperRetreat::Alloc() -- the AI state-group factory: new CAIStateGroup_WhisperRetreat (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x00901867 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_WhisperRetreat@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902C29, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WhisperRetreat@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_WhisperRetreat) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_WhisperRetreat@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901867.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_WhisperRetreat.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WhisperRetreat::Alloc()
{
    return new CAIStateGroup_WhisperRetreat;
}