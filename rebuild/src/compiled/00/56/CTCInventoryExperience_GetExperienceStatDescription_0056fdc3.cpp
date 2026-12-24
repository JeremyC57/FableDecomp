// Leaf: ?GetExperienceStatDescription@CTCInventoryExperience@@QAE?AVCWideString@@JJ@Z
// CTCInventoryExperience::GetExperienceStatDescription(long stat, long level) -- the description text of a trainable stat at `level`: the maxed-out description when `level` is one past the stat's maximum level, else the level's own description from the hero stats def's StatLevels track; the empty wide string when the text id is 0
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056FDC3, length 185 bytes. Frame-pointer size TU: optimize("y",off) + ("s",on).
// Callees: std::bitset::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (the inlined
// CThing::GetInterface for interface 0x68 = CTCHeroExperience; the result is NOT checked, so the absent arm reads the never-written
// out pointer), CTCBase::GetDefinitionManager() @ 0x006869D0 (+0xDC its CDefPointer<CHeroStatsDef>), CTCHeroExperience::
// GetTrainableStatMaxLevel(EHeroTrainableStatType) @ 0x006D6770, CTCInventoryBase::GetInventoryText(long) @ 0x005BD273 (inherited,
// CWideString by hidden pointer), CWideString::CWideString(const CWideString&) @ 0x0099B720 on the empty wide string 0x013BCA24.
// Twin of the landed GetExperienceAbilityDescription 0x0056FE7C (same TU, the abilities component and its def instead).
// Layout: retail CHeroStatsDef::StatLevels at +0xFC (PDB +0x114: 0x3C-byte def base and five 16-byte vectors before it);
// CAbilityTrackDef is 0x50 bytes in retail (PDB 0x58) with Abilities at +0x40 and MaxedOutDescription at +0x4C;
// CAbilityTrackLevelDef is 0x48 bytes (PDB 0x4C) with Description at +0x44.
// Shape: `this` is spilled to [ebp-4] (the lookup key takes [ebp-8]) because the component (ebx), the stat (esi) and the
// def (edi) occupy the callee-saved registers; the maximum level is fetched before `level` is loaded and compared as
// `level == max + 1`; the text id is a named local tested after the register pops.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013BCA24 is CWideString::NullString (?NullString@CWideString@@2V1@A, public static;
//   Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CWideString::NullString'', initializer 0x01223DA0 landed by agentFAM09); was g_EmptyWideString.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
class CWideString { public: void* PStringData; CWideString(const CWideString&); ~CWideString(); 
public:
    static CWideString NullString;                  // 0x013BCA24 ?NullString@CWideString@@2V1@A
};   // 0x0099B720 / 0x0099B510
enum EHeroTrainableStatType { EHeroTrainableStatType_Force32 = 0x7fffffff };
class CAbilityTrackLevelDef { public:                          // retail 0x48 bytes
    unsigned char _pad00[0x44];
    long Description;                                   // +0x44
};
class CAbilityTrackDef { public:                               // retail 0x50 bytes
    unsigned char _pad00[0x40];
    CAbilityTrackLevelDef* Abilities_first;             // +0x40 std::vector<CAbilityTrackLevelDef>
    CAbilityTrackLevelDef* Abilities_last;
    CAbilityTrackLevelDef* Abilities_end;
    long MaxedOutDescription;                           // +0x4c
};
class CHeroStatsDef { public:
    unsigned char _pad00[0xfc];
    CAbilityTrackDef* StatLevels_first;                 // +0xfc std::vector<CAbilityTrackDef>
    CAbilityTrackDef* StatLevels_last;
    CAbilityTrackDef* StatLevels_end;
};
class CGameDefinitionManager { public:
    unsigned char  _pad_0x00[0xDC];
    CHeroStatsDef* PHeroStatsDef;                       // +0xDC CDefPointer<const CHeroStatsDef>::Object
};
class CTCHeroExperience { public:                              // interface type 0x68
public:
    long GetTrainableStatMaxLevel(EHeroTrainableStatType) const;   // 0x006D6770
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:                                  // CVectorMap<ETCInterfaceType,CTCBase*>
    typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
    Entry* first; Entry* last;
    Entry* LowerBound(const ETCInterfaceType& key);                     // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
namespace std {                                                       // STLport 4.6 <bitset>: _Base_bitset<9> words + bitset<274>
template <unsigned int _Nb> class bitset { public:
    // the row lays the 9 words (36 bytes) out itself: the stand-in was an empty class
    bool test(unsigned int __pos) const;                            // 0x00410DE0 ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
};
}
class CThing { public:
    unsigned char _pad00[0x20]; std::bitset<274> present; unsigned char _pad21[0x23]; CInterfaceMap interfaces;
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long kind) {
        if (present.test(kind)) {
            ETCInterfaceType key = (ETCInterfaceType)(kind); CInterfaceMap* map = &interfaces; CInterfaceMap::Entry* it = map->LowerBound(key);
            if (it == map->last || kind < it->first) it = map->last;
            *out = (T*)((void*)it->second); return true;
        }
        return false;
    }
};
class CTCBase
{
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

namespace NInventory {
struct CTCInventoryBase : public CTCBase {
    void* __vftable; CThing* ParentThing;
    CWideString GetInventoryText(long) const;         // 0x005BD273
};
}
class CTCInventoryExperience : public NInventory::CTCInventoryBase { public:
    CWideString GetExperienceStatDescription(long stat, long level);
};
CWideString CTCInventoryExperience::GetExperienceStatDescription(long stat, long level)
{
    CTCHeroExperience* experience;
    ParentThing->GetInterface(&experience, 0x68);
    const CHeroStatsDef* statsDef = GetDefinitionManager().PHeroStatsDef;
    long textId;
    if (level == experience->GetTrainableStatMaxLevel((EHeroTrainableStatType)stat) + 1)
        textId = statsDef->StatLevels_first[stat].MaxedOutDescription;
    else
        textId = statsDef->StatLevels_first[stat].Abilities_first[level].Description;
    if (textId)
        return GetInventoryText(textId);
    return CWideString::NullString;
}