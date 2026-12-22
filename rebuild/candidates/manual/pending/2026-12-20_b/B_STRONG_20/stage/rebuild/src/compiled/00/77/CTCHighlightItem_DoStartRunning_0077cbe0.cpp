// CTCHighlightItem::DoStartRunning() -- spawns the item's highlight particle emitter just above the thing, keeps it, and switches the highlight to running
// Leaf: ?DoStartRunning@CTCHighlightItem@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CBE0, 186 bytes.
// Callees: CDefClassBase::GetSubDef<CHighlightItemDef>(CDefPointer&) @ 0x0077D080 (same TU; see the stand-in
//          below), CThing::GetPos() const @ 0x004C73D0, CreateEffectThing(long, const C3DVector*, bool)
//          @ 0x006E0880 (__fastcall), CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, ::SetPItem
//          @ 0x00A01B90 (x2), ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10; CIntelligentPointer
//          <CThing> vtable 0x01238C6C.
// Shape: the highlight def comes through the owner's def (CThing +0x70) into a CDefPointer local that VC keeps in
// edi for the whole body -- it can, because GetSubDef's body sits earlier in the same TU (it does not leak the
// local's address); the release at the end has no null test (the def was dereferenced). The spawn position is a
// by-value copy of GetPos() raised by DistanceFromGround; the emitter is stored through the landed
// "assign through a stack CIntelligentPointer" shape (construct, SetPItem, member SetPItem(GetPItem()), destroy).
// Layout (Ego_r.pdb, matches retail): CTCHighlightItem StartRunning +0x0C, Running +0x0D, LifeTimer +0x10,
// PParticleEmitter +0x20; CHighlightItemDef ParticleEmitter +0x28, DistanceFromGround +0x34. The class is a local
// model: engine/CTCHighlightItem.h flattens the CTCBase vptr and has the intelligent pointer as raw bytes.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0077D080 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CHIGHLIGHTITEMDEF
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE_GAMEQUERIES
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHighlightItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHighlightItem.h"
#include "engine/CTCDParticleEmitter.h"

void CTCHighlightItem::DoStartRunning()
{
    CDefPointer<const CHighlightItemDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    if (def->ParticleEmitter) {
        C3DVector position = ParentThing->GetPos();
        position.Z += def->DistanceFromGround;
        PParticleEmitter = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(def->ParticleEmitter, position, false));
    }
    LifeTimer = 0;
    StartRunning = false;
    Running = true;
}
