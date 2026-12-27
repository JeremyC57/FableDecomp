// CAIStateGroup_OpinionReactionRoot::CAIStateGroup_OpinionReactionRoot() -- base, own vtable, the ThingReactingTo
// pointer at +0x6b, LastRunWasTryAndLook cleared.
// Leaf: ??0CAIStateGroup_OpinionReactionRoot@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090110E, length 43 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase() @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer()
// @ 0x00A01B10 (the member at +0x6b, vtable 0x01238C6C = CIntelligentPointer<CThing>). Own vtable 0x0128C984
// (rtti-vtables: CAIStateGroup_OpinionReactionRoot).
// Shape: base constructor, the derived vtable store, the member constructor (the CIntelligentPointer's own vtable
// store follows its base call), then the body assignment `LastRunWasTryAndLook = false` (+0x88).
//   The 79 reaction flag bytes start at +0x1c, so the pointer member stands unaligned at +0x6b; the other members are not initialised here.
// Class (account C, 2026-12-27): on engine/CAIStateGroup_OpinionReactionRoot.h; the class table 0x0128C984 has all slots of Fable.exe. Before, a local model with fewer virtual functions.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_ISSTILLVALID
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_ALLOC_DECLS
#include "fable_string.h"
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

CAIStateGroup_OpinionReactionRoot::CAIStateGroup_OpinionReactionRoot()
{
    LastRunWasTryAndLook = false;
}
