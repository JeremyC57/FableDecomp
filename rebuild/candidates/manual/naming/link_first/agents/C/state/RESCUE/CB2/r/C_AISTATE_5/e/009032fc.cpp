// CAIStateGroup_Guildmaster::Alloc() -- the AI state-group factory: new CAIStateGroup_Guildmaster (operator new 0x00BFEA1A, 0x3c bytes), then a tail jump to the out-of-line default constructor 0x009030CB when the block is not null
// Leaf: ?Alloc@CAIStateGroup_Guildmaster@@SIPAVCAIStateGroupBase@@XZ
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector<CIntelligentPointer<CThing> > is a call of its home 0x004406D0
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009032FC, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_Guildmaster@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_Guildmaster) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_Guildmaster@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009030CB.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_Guildmaster.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_Guildmaster::Alloc()
{
    return new CAIStateGroup_Guildmaster;
}