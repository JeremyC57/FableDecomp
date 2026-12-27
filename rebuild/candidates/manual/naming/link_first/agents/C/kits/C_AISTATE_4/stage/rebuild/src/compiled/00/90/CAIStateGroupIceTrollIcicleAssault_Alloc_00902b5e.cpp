// CAIStateGroup_IceTrollIcicleAssault::Alloc() -- the AI state-group factory: new CAIStateGroup_IceTrollIcicleAssault (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x009013AC when the block is not null
// Leaf: ?Alloc@CAIStateGroup_IceTrollIcicleAssault@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B5E, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_IceTrollIcicleAssault@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_IceTrollIcicleAssault) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_IceTrollIcicleAssault@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009013AC.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_IceTrollIcicleAssault.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_IceTrollIcicleAssault::Alloc()
{
    return new CAIStateGroup_IceTrollIcicleAssault;
}