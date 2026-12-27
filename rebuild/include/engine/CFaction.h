#ifndef FABLE_ENGINE_CFACTION_H
#define FABLE_ENGINE_CFACTION_H
#include "fable_string.h"
#include "stlport/fable_map.h"
// Both original PDBs: class key V, private Name/AlliedFactions/EnemyFactions.
// Layout: native006B9510/006B9530 sets are12bytes, so offsets00/04/10 and size1C.
#ifdef FABLE_RETAIL_CFACTION_PERSIST
template<class T> class CPersistTraits;
#endif
class CFaction {
#ifdef FABLE_RETAIL_CFACTION_PERSIST
    // The original text reader transfers Name and the two private faction sets directly.
    friend class CPersistTraits<CFaction>;
#endif
public:
#ifdef FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE
    // NF59 opt-in (row 0x006BAED0 CPersistContext::Transfer<CFaction>): Ego_r.pdb 0x006F64E0 ??0CFaction@@QAE@XZ is out of line, and
    // retail calls it as 0x006BA420 (`call 0x006BA420` building GetDefaultVal's traits local). Declaration only.
    CFaction();                                                      // 0x006BA420
#else
    CFaction() {}
#endif
    ~CFaction(); // original006BA6D0; FableWin02444350.
#ifdef FABLE_RETAIL_CFACTION_ASSIGN_OUTOFLINE
    // Opt-in (row 0x006BABD0, off by default): the copy assignment is compiler-generated in both PDBs and stands out of line at 0x006BA0D0. Declaration only,
    // for a caller that calls it (0x006BABFD and 0x006BAC9A).
    CFaction& operator=(const CFaction& other);                         // 0x006BA0D0
#endif
    CCharString GetName() const { return Name; }
    void InitialiseFromFaction(const CFaction& faction) {
        Name=faction.Name;
        EnemyFactions=faction.EnemyFactions;
        AlliedFactions=faction.AlliedFactions;
    }
#ifdef FABLE_RETAIL_CFACTION_SCRIPTRELATIONS
    // Opt-in (NF433, rows 0x00890870 / 0x008908C0 / 0x00890910 CGameScriptInterface::SetFactionAsAlliedToFaction / AsNeutralToFaction /
    // AsEnemyToFaction): Ego_r.pdb / FableWin.pdb ?SetAsAlliedWithFaction@ / ?SetAsNeutralToFaction@ / ?SetAsEnemyOfFaction@CFaction@@QAEXABV1@@Z,
    // out of line in retail at 0x006B94E0 / 0x006B9510 / 0x006B9530 (each row calls its one twice). Declarations only.
    void SetAsAlliedWithFaction(const CFaction& faction);               // 0x006B94E0
    void SetAsNeutralToFaction(const CFaction& faction);                // 0x006B9510
    void SetAsEnemyOfFaction(const CFaction& faction);                  // 0x006B9530
#endif
#ifdef FABLE_RETAIL_CFACTION_CTOR_NAME
    // Add-only opt-in (B12B run 4, row 0x006B97E0 CFactionManager::CFactionManager): FableWin.pdb ??0CFaction@@QAE@ABVCCharString@@@Z
    // (FableWin 0x02442E5E call), out of line in retail at 0x006BA3B0 (landed row; `push <name> ; mov ecx,<new block> ; call 0x006BA3B0`
    // at 0x006B98CC). Declaration only.
    CFaction(const CCharString& name);                                 // 0x006BA3B0
#endif
#if defined(FABLE_RETAIL_CFACTION_SETRELATIONS_INLINE) && !defined(FABLE_RETAIL_CFACTION_SCRIPTRELATIONS)
    // Add-only opt-in (B12B run 4, row 0x006B97E0 CFactionManager::CFactionManager): the bodies of the landed rows 0x006B94E0 /
    // 0x006B9530 (Ego_r.pdb / FableWin.pdb ?SetAsAlliedWithFaction@ / ?SetAsEnemyOfFaction@CFaction@@QAEXABV1@@Z), plain inline: that
    // TU expands them (set erase(key) = _M_upper_bound 0x004B9D50 / _M_lower_bound 0x004B9D00 / erase(first, last) 0x004B9C10, then
    // insert_unique 0x004AC380, at 0x006B9BCA..0x006B9BFC) and never calls 0x006B94E0 / 0x006B9530.
    void SetAsAlliedWithFaction(const CFaction& faction)
    {
        EnemyFactions.erase(faction.Name);
        AlliedFactions.insert(faction.Name);
    }
    void SetAsEnemyOfFaction(const CFaction& faction)
    {
        AlliedFactions.erase(faction.Name);
        EnemyFactions.insert(faction.Name);
    }
#endif
#ifdef FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
    bool IsEnemyOfFaction(const CFaction&) const;
#endif
#ifdef FABLE_RETAIL_CFACTION_ISALLIEDWITHFACTION
    // NF37 opt-in (row 0x0076C7F0 CTCEnemy::IsAlliedWithFaction): Ego_r.pdb ?IsAlliedWithFaction@CFaction@@QBE_NABV1@@Z (Ego_r 0x006F4EC0;
    // retail 0x006B9460, the catalog's CFaction::IsAlliedWithFaction). Declaration only.
    bool IsAlliedWithFaction(const CFaction& faction) const;   // 0x006B9460
#endif
private:
    CCharString Name;
    typedef std::set<CCharString> TStringSet;
    TStringSet AlliedFactions;
    TStringSet EnemyFactions;
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CFaction)==0x1c);
#endif
