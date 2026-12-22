// CTCHighlightItem::OnInitialActivate() -- remembers the start position and, for defs that wait for the camera, holds the start until it is idle
// Leaf: ?OnInitialActivate@CTCHighlightItem@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CB60, 116 bytes (+12 int3); default /O2 TU, no frame.
// Catalog label "CTCHighlightItem::vfunc_6" = CTCBase::OnInitialActivate slot.
// Callees: CThingDef::GetSubDef<CHighlightItemDef> @ 0x0077D080 (manifest name is a byte-twin instantiation),
//          CThing::GetPos() @ 0x004C73D0, CTCBase::&PeekComponent() @ 0x00686D60 and its slot 9 (+0x24).
// Shape: the zeroed CDefPointer local is the `push ecx` frame word (zero stored after the push); the position copy
// goes through the member address (`lea edx,[esi+14h]`); a busy camera sets StartRunning and clears LifeTimer.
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
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHighlightItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHighlightItem.h"
#include "engine/CMainGameComponent.h"

void CTCHighlightItem::OnInitialActivate()
{
    CDefPointer<const CHighlightItemDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    if (def.Get()) {
        StartPos = ParentThing->GetPos();
        if (def->StartAsRunning && !PeekComponent().IsEditorActive()) {
            StartRunning = true;
            LifeTimer = 0;
        }
    }
}
