// NCreatureMode::CModeScorpionKingTailPlunge::Spike() -- the tail plunge lands: create the spike thing at the target position for the scorpion's player, trigger its type-0x7D component, and spawn the def's spike special effect there
// Leaf: ?Spike@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Shape: the real body of GetDef<CThingObjectDef> (0x0042B040) is visible (engine/CDefinitionManager.h, size mode as its home): the out slot does not escape, so VC7.1 packs the name/temporaries at +10h/+14h and the GetDef out at +18h
//   and releases the def from one load (`dec [ecx+4] ; jne`) as retail.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DA0F0, 0x1E7 bytes (padded to 496), `ret`.
// Callees: CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0 (static
//   __fastcall), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CDefinitionManager::GetDef(long, CDefPointer*)
//   0x0042B040, CThingObject::Create 0x00703210 (static __fastcall), CVectorMap::LowerBound 0x0040F020 (inline lookup 0x7D),
//   the 0x7D component's 0x00788388 (no arguments), CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30, CreateEffectThing 0x006E0880 (__fastcall); def release slot 1.
// Layout: Ego_r.pdb CModeScorpionKingTailPlunge (packed): PCreature +0x84, bRecovering +0x88, TargetPos +0x89 (matches
//   retail); CModeBase ParentThing +4; the creature's player byte +0x90 (signed). The 0x1C-byte record built and dropped at the
//   top {0, 0, CCharString x2, false, true, true, false, 0, 0} is a default CThingAICreatureInit (engine/CThingAICreatureInit.h).
// Shape: as the landed StrikeResponseScorpionKing::Initialise 0x008C4B80 and ScorpionTailPlunge::PerformAction 0x008C4810 (def index from a scoped name).
#include "fable_compiler.h"
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its
// shared body visible and out of line, so VC7.1 knows that the effect index's address does not escape the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26   // bitset<274>::test 0x00410DE0 likewise
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33   // GetTC tests UsingComponents itself, as its copies in Fable.exe do
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSPECIALEFFECTSDEF_SPEED_BODY   // 0x00669580 is speed code
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_thing_bitset.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CTCTrapBase.h"
#include "engine/CTCDParticleEmitter.h"
#define FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_SPIKE
#include "engine/NCreatureMode_CModeScorpionKingTailPlunge.h"
// The definition lookup 0x0042B040 with the text and the settings of its own row; a strong definition there, as at HEAD here.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

namespace NCreatureMode {
void CModeScorpionKingTailPlunge::Spike()
{
    long spikeIndex;
    {
        CCharString name("OBJECT_SCORPION_KING_TAIL_TRAP");
        spikeIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    }
    CThingAICreatureInit init;
    CDefPointer<const CThingObjectDef> spikeDef;
    CGameDefinitionManager::Get().GetDef(spikeIndex, &spikeDef);
    C3DVector position = TargetPos;
    CThing* spike = CThingObject::Create(spikeIndex, position, PCreature->GetPlayerNumber(), 0, 0, "");
    CTCTrapBase* trap = 0;
    spike->GetTC(&trap);
    trap->ManualTrigger();
    CDefPointer<const CSpecialEffectsDef> effectsSlot;
    long effectType = 0;
    ParentThing.PeekBaseDef().GetSubDef(&effectsSlot);
    const CSpecialEffectsDef* effects = effectsSlot.Get();
    if (effects) {
        bool found = effects->GetEffectFromString("TAIL_DUST_EFFECT", effectType);
        if (found)
            CTCDParticleEmitter::Create(effectType, position, false);
    }
}
}

// The mode at the end of the file is the mode of the template copies: size, as the home of GetTC<CTCTrapBase> 0x007BEA08.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
