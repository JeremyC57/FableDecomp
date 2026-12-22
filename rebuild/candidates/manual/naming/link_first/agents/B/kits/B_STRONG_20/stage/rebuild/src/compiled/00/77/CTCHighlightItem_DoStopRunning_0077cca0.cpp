// CTCHighlightItem::DoStopRunning() -- kills the particle emitter, spawns the def's end effect at the thing and clears Running
// Leaf: ?DoStopRunning@CTCHighlightItem@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CCA0, 117 bytes; default /O2 TU, no frame.
// Callees: CBaseIntelligentPointer::GetPItem() @ 0x00A01B50 (twice), CThing::Kill(bool) @ 0x004C9B80,
//          CThingDef::GetSubDef<CHighlightItemDef> @ 0x0077D080, CThing::GetPos() @ 0x004C73D0,
//          the __fastcall thing factory @ 0x006E0880 (def index in ecx, position in edx, flags pushed).
// Shape: the emitter is null-tested through one GetPItem call and killed through a second; the def is used without
// a null test; the factory's trailing 0 is pushed before GetPos (right-to-left).
// Layout: CTCHighlightItem (PDB, matches retail): StartRunning +0x0C, Running +0x0D, LifeTimer +0x10, StartPos +0x14,
// PParticleEmitter +0x20 (CIntelligentPointer<CThing>); CTCBase ParentThing +0x04; retail CThing def object +0x70.
// The def pointer is read once into edi after GetSubDef and released by hand (`dec [edi+4] ; jne ; call [vtbl+4]`).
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHighlightItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHighlightItem.h"
#include "engine/CTCDParticleEmitter.h"

void CTCHighlightItem::DoStopRunning()
{
    if (Running) {
        if (PParticleEmitter.Get())
            PParticleEmitter->Kill(true);
        CDefPointer<const CHighlightItemDef> def;
        ParentThing->PeekBaseDef().GetSubDef(&def);
        if (def->PickupParticleEmitter)
            CTCDParticleEmitter::Create(def->PickupParticleEmitter, ParentThing->GetPos(), false);
        Running = false;
    }
}
