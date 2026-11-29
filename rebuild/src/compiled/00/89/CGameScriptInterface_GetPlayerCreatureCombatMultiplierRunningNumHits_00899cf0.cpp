// Leaf: ?GetPlayerCreatureCombatMultiplierRunningNumHits@CGameScriptInterface@@UBEJXZ
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
enum ETCInterfaceType { ETC_DUMMY = 0 };

class CTCBase;
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> CKeyPair;

template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    CKeyPair* m_pBegin; // 0x00
    CKeyPair* m_pEnd;   // 0x04

    const CKeyPair* LowerBound(const ETCInterfaceType& pKey) const;
};

struct CThingOverlay
{
    unsigned char m_Pad00[0x2c];
    unsigned int  m_Flags2C;         // 0x2c
    unsigned char m_Pad30[0x14];
    CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >    m_InterfaceMap44;   // 0x44
    unsigned char m_Pad4C[0x45];
    unsigned char m_Flags91;          // 0x91
};
class CThingPlayerCreature : public CThingOverlay { };
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };   // 0x00487DC0


// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
 /* 0x00449970 CPlayerManager::GetMainPlayer (Ego_r 0x004450F0) */
// Naming (NF481 gen): 0x006D63A0 ?GetRunningNumHits@CTCHeroExperience@@QBEJXZ (was @Sub_InvokeTarget@4, MEMBER)
class CTCHeroExperience { public: long GetRunningNumHits(void) const; };  /* NF481: PDB declaration (bodiless, r3) */

const ETCInterfaceType kTargetType = (ETCInterfaceType)0x68;

long CGameScriptInterface::GetPlayerCreatureCombatMultiplierRunningNumHits() const
{
    const CGameScriptInterface* self = this;
    CPlayer* a = (&((CPlayerManager*)self->PlayerManager)->GetMainPlayer());
    CThingOverlay* pThing = a->GetPControlledCreature();
    if (pThing != 0 &&
        (pThing->m_Flags91 & 0x01) == 0 &&
        (pThing->m_Flags2C & 0x100) != 0)
    {
        CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >* pMap = &pThing->m_InterfaceMap44;
        ETCInterfaceType key = kTargetType;
        const CKeyPair* pEntry = pMap->LowerBound(key);
        CKeyPair* pEnd = pMap->m_pEnd;
        if (pEntry == pEnd || (int)pEntry->first > 0x68)
            pEntry = pEnd;

        return reinterpret_cast<const CTCHeroExperience*>(((void*)pEntry->second))->GetRunningNumHits();
    }
    return 0;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_GetPlayerCreatureCombatMultiplierRunningNumHits -> CGameScriptInterface::GetPlayerCreatureCombatMultiplierRunningNumHits, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
