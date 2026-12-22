// NCreatureMode::CModeScorpionKingTailPlunge::Spike() -- the tail plunge lands: create the spike thing at the target position for the scorpion's player, trigger its type-0x7D component, and spawn the def's spike special effect there
// Leaf: ?Spike@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Shape: a same-TU out-only stand-in for GetDef<CThingObjectDef> (0x0042B040): the out slot does not escape, so VC7.1 packs the name/temporaries at +10h/+14h and the GetDef out at +18h
//   and releases the def from one load (`dec [ecx+4] ; jne`) as retail.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DA0F0, 0x1E7 bytes (padded to 496), `ret`.
// Callees: CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0 (static
//   __fastcall), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CDefinitionManager::GetDef(long, CDefPointer*)
//   0x0042B040, CThingObject::Create 0x00703210 (static __fastcall), CVectorMap::LowerBound 0x0040F020 (inline lookup 0x7D),
//   the 0x7D component's 0x00788388 (no arguments), CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30, CreateEffectThing 0x006E0880 (__fastcall); def release slot 1.
// Layout: Ego_r.pdb CModeScorpionKingTailPlunge (packed): PCreature +0x84, bRecovering +0x88, TargetPos +0x89 (matches
//   retail); CModeBase ParentThing +4; the creature's player byte +0x90 (signed). The 0x1C-byte creation record built and
//   dropped at the top {0, 0, CCharString x2, false, true, true, false, 0, 0} is a local model (no PDB match pinned).
// Shape: as the landed StrikeResponseScorpionKing::Initialise 0x008C4B80 and ScorpionTailPlunge::PerformAction 0x008C4810 (def index from a scoped name).
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CRightHandedSet;
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its
// shared body visible and out of line, so VC7.1 knows that the effect index's address does not escape the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CThingObjectDef;

class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();                    // 0x0044C6B0
};
void* FindDef_CDefinitionManager_GetDef(const void* manager, long globalIndex);   // stand-in callee
// Same-TU stand-in for the GetDef<CThingObjectDef> instantiation (0x0042B040, a template member compiled in the caller's
// TU): it writes the out slot only, so the def pointer's address does not escape.
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>(long globalIndex, CDefPointer<const CThingObjectDef>* out) const
{
    void* def = FindDef_CDefinitionManager_GetDef(this, globalIndex);
    if (!def)
        return false;
    *(void**)out = def;
    return true;
}
#pragma auto_inline(on)
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTrapBase { public:                               // interface type 0x7D
public:
    void ManualTrigger();   // 0x00788388
};
class CThing { public:
    unsigned char  _pad0[0x20];
    unsigned long  m_presentBits[9];            // +0x20
    CInterfaceMap  m_interfaces;                // +0x44
    unsigned char  _pad54[0x1c];
    CDefClassBase* PDef;                        // +0x70
    unsigned char  _pad74[0x90 - 0x74];
    signed char    Player;                      // +0x90
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        long type = interfaceType;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE T* GetTCIfPresent(long interfaceType)
    {
        T* component = 0;
        if (HasTC(interfaceType))
            component = GetTC<T>(interfaceType);
        return component;
    }
};
class CThingCreatureBase : public CThing { public: };
class CThingObject : public CThing { public:
    static CThingObject* __fastcall Create(long defIndex, const C3DVector& position, long player,
                                           const CRightHandedSet* orientation, unsigned long uid,
                                           const CCharString& scriptName);   // 0x00703210
};
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

struct SCreationRecord {                        // 0x1c bytes
    long        A;
    long        B;
    CCharString Name1;
    CCharString Name2;
    bool        F0, F1, F2, F3;
    long        C;
    long        D;
    SCreationRecord(const CCharString& name1, const CCharString& name2)
        : A(0), B(0), Name1(name1), Name2(name2), F0(false), F1(true), F2(true), F3(false), C(0), D(0) { }
};

struct CModeBase {
    virtual ~CModeBase();
    CThing* ParentThing;                        // +0x04
};
namespace NCreatureMode {
#pragma pack(push, 1)
class CModeScorpionKingTailPlunge : public CModeBase { public:
    unsigned char       _pad08[0x84 - 0x08];
    CThingCreatureBase* PCreature;              // +0x84
    bool                bRecovering;            // +0x88
    C3DVector           TargetPos;              // +0x89
    private:
    void Spike();
    public:
};
#pragma pack(pop)

void CModeScorpionKingTailPlunge::Spike()
{
    long spikeIndex;
    {
        CCharString name("OBJECT_SCORPION_KING_TAIL_TRAP");
        spikeIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    }
    SCreationRecord record("", "");
    CDefPointer<const CThingObjectDef> spikeDef;
    CGameDefinitionManager::Get().GetDef(spikeIndex, &spikeDef);
    C3DVector position = TargetPos;
    CThing* spike = CThingObject::Create(spikeIndex, position, PCreature->Player, 0, 0, "");
    spike->GetTCIfPresent<CTCTrapBase>(0x7d)->ManualTrigger();
    CDefPointer<const CSpecialEffectsDef> effectsSlot;
    long effectType = 0;
    ParentThing->PDef->GetSubDef(&effectsSlot);
    const CSpecialEffectsDef* effects = effectsSlot.Get();
    if (effects) {
        bool found = effects->GetEffectFromString("TAIL_DUST_EFFECT", effectType);
        if (found)
            CTCDParticleEmitter::Create(effectType, *(&position), false);
    }
}
}
