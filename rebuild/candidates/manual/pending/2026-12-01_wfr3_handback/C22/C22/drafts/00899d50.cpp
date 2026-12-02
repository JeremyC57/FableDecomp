// Leaf: ?ResetPlayerCreatureCombatMultiplier@CGameScriptInterface@@UBEXXZ
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
// wfr3 C22 (u2): the free __fastcall stand-in Sub_ResetExperiencePickUpMultiplier is the PDB member
//   ?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ (Ego_r / FableWin; retail 0x006D8770, its own landed self), declared by
//   engine/CTCHeroExperience.h (retail branch, FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29, as the landed 0x007EC710 / 0x006D8770); the
//   interface-0x68 component is TCI_HERO_EXPERIENCE (engine/ETCInterfaceType.h, which replaces the row-local empty enum).
#include "engine/ETCInterfaceType.h"

// agentNF16: the stand-in key-pair and map structs (CKeyPair, a non-template CVectorMap) are the explicit specialisation CVectorMap<ETCInterfaceType, CTCBase*> (the
//   landed 0x0074EE90 idiom) and its std::pair value_type; 0x0040F020 is its LowerBound (NF14 / established spelling).
class CTCBase;
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CThingOverlay
{
    unsigned char m_Pad00[0x2c];
    unsigned int  m_Flags2C;       // 0x2c
    unsigned char m_Pad30[0x14];
    CInterfaceMap m_InterfaceMap44; // 0x44
    unsigned char m_Pad4C[0x45];
    unsigned char m_Flags91;        // 0x91
};
class CThingPlayerCreature : public CThingOverlay { };
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };   // 0x00487DC0


// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
// wfr3 C22: the component opt-ins come after the shared includes above, so their preprocessed text is unchanged.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
#include "engine/CTCHeroExperience.h"
 /* 0x00449970 CPlayerManager::GetMainPlayer (Ego_r 0x004450F0) */

const ETCInterfaceType kTargetType = (ETCInterfaceType)0x68;

void CGameScriptInterface::ResetPlayerCreatureCombatMultiplier() const
{
    const CGameScriptInterface* self = this;
    CPlayer* a = (&((CPlayerManager*)self->PlayerManager)->GetMainPlayer());
    CThingOverlay* pThing = a->GetPControlledCreature();
    if (pThing != 0 &&
        (pThing->m_Flags91 & 0x01) == 0 &&
        (pThing->m_Flags2C & 0x100) != 0)
    {
        CInterfaceMap* pMap = &pThing->m_InterfaceMap44;
        ETCInterfaceType key = kTargetType;
        CInterfaceMap::value_type* pEntry = pMap->LowerBound(key);
        CInterfaceMap::value_type* pEnd = pMap->_M_finish;
        if (pEntry == pEnd || (int)pEntry->first > 0x68)
            pEntry = pEnd;

        static_cast<CTCHeroExperience*>(pEntry->second)->ResetExperiencePickUpMultiplier();
    }
}
// Flatten route (flatten_pilot v6, NF335): CGameScriptInterface_ResetPlayerCreatureCombatMultiplier -> CGameScriptInterface::ResetPlayerCreatureCombatMultiplier, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
