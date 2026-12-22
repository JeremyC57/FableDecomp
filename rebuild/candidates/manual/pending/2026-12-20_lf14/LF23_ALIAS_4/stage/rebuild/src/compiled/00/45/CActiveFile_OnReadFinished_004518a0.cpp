// public: __thiscall std::_Rb_tree<enum ECombatCreatureType, struct std::pair<enum ECombatCreatureType const, long>, struct std::_Select1st<struct std::pair<enum ECombatCreatureType const, long>>, struc
// Leaf: ??1?$_Rb_tree@W4ECombatCreatureType@@U?$pair@$$CBW4ECombatCreatureType@@J@std@@U?$_Select1st@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@U?$less@W4ECombatCreatureType@@@3@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004518A0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x00455DFF (CCombatTypeDef::~CCombatTypeDef) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z.
// Model: the caller 0x00455DFF's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 90f6d1f654).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/ECombatCreatureType.h"
#include "engine/ECombatStrikeRecoilStyle.h"
class CPersistContext;
class CCombatTypeDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CCombatTypeDef();                                    
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<long> DefenderCombatRingOccupationNumbers;
    long DefenderWheelOuterRingStartIndex;
    bool DefenderWheelAllowAttackerStrafing;
    std::vector<CCharString> CombatSequence;
    std::vector<long> CombatSequenceDef;
    bool PreferOuterRing;
    float FrontFarLimit;
    float FrontMiddleLimit;
    float FrontNearLimit;
    float SideLimit;
    float RearLimit;
    float PreferredCombatDistance;
    std::map<ECombatCreatureType, long> AttackPatterns;
    ECombatCreatureType CombatCreatureType;
    bool AlwaysAttackIfNearest;
    bool KnockdownCausesStun;
    ECombatStrikeRecoilStyle RecoilStyle;
    bool CanBeKnockedDown;
    float ComboContinueSpeed;
    float CombatFOV;
    bool StartsAsReadyForMelee;
};

#pragma optimize("s", on)
template  std::_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long> >, std::less<ECombatCreatureType>, std::allocator<std::pair<ECombatCreatureType const, long> > >::~_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long> >, std::less<ECombatCreatureType>, std::allocator<std::pair<ECombatCreatureType const, long> > >();
