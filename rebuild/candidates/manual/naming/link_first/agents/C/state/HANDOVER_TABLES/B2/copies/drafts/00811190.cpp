// NEntityEvents::CEventKilledCreature::CEventKilledCreature(const CThing& killer, const CThing& killed) -- a killed-creature event recording the killed thing's creature group (0 when it has no creature def)
// Leaf: ??0CEventKilledCreature@NEntityEvents@@QAE@ABVCThing@@0@Z
// Retail: Fable.exe @ 0x00811190, 87 bytes, thiscall `ret 8`.
// Identity (proven): it stores vtable 0x012723A8 (RTTI .?AVCEventKilledCreature@NEntityEvents@@) and is the only
//   constructor shape of that class; FableWin.pdb ??0CEventKilledCreature@NEntityEvents@@QAE@ABVCThing@@0@Z (two const
//   CThing&). The body reads only the second argument; the parameter names (killer, killed) are descriptive.
// Layout: Ego_r.pdb CEventBase (vptr, WorldFrame +4), CEventKilledCreature CreatureGroupOfKilledThing +8; CThing
//   PBaseDef +0x70; CCreatureDef CreatureGroup +0xAC (Ego_r +0xBC, four Dinkumware containers 4 bytes smaller each).
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) const 0x00485815 (the
//   shared body, as in 0x00864B30 / AddWound 0x00757B30); the def's slot 1 on the last release.
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingBaseDef.h"
class CThing {
public:
    unsigned char _pad0[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;              // +0x70
};
// Event classes (kit LF12_EVTCTOR_1): the shared engine/NEntityEvents_CEventKilledCreature.h (its canonical-base opt-in: the five-slot CEventBase with
//   the inline empty destructor, the class's GetType slot 0x00811EB0 and no declared destructor), in place of a local model whose out-of-line
//   ~CEventKilledCreature made this unit's ??_GCEventKilledCreature call ??1 (retail's 0x00811EC0 stores only the CEventBase vtable).
#define FABLE_RETAIL_CEVENTKILLEDCREATURE_CANONICAL_BASE
#include "engine/NEntityEvents_CEventKilledCreature.h"
NEntityEvents::CEventKilledCreature::CEventKilledCreature(const CThing& killer, const CThing& killed)
    : CreatureGroupOfKilledThing(0)
{
    CDefPointer<const CCreatureDef> def;
    if (killed.PBaseDef->GetSubDef(&def))
        CreatureGroupOfKilledThing = def->CreatureGroup;
}