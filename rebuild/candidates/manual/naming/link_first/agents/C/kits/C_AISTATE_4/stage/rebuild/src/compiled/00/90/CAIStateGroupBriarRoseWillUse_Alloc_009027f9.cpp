// CAIStateGroup_BriarRoseWillUse::Alloc() -- the AI state-group factory: new CAIStateGroup_BriarRoseWillUse (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x0090090F when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BriarRoseWillUse@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009027F9, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BriarRoseWillUse@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_BriarRoseWillUse) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BriarRoseWillUse@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090090F.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroupBase.h"      // the class header needs it (and CIntelligentPointer.h) included first
#include "engine/CIntelligentPointer.h"
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_OVERRIDES
#include "engine/CAIStateGroup_BriarRoseWillUse.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BriarRoseWillUse::Alloc()
{
    return new CAIStateGroup_BriarRoseWillUse;
}