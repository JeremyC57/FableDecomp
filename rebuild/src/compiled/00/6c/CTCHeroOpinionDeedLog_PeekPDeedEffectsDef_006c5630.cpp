// CTCHeroOpinionDeedLog::PeekPDeedEffectsDef(EOpinionDeedType type) const -- the effects def of a deed type: its global index from the ushort table DeedEffectsDefIndices, fetched from the definition manager into a counted pointer returned by value
// Leaf: ?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C5630, 78 bytes, thiscall `ret 8` (hidden result + the deed type).
// Identity (sweep3; was the descriptive COpinionDeedDefTable::GetDeedDef, earlier labels CDeedLog::GetEffectsDef /
//   CTCHeroOpinionDeedLog::GetDeedEffectsDef (FINDINGS chunk 478) -- no PDB has GetDeedEffectsDef): Ego_r.pdb / FableWin.pdb
//   ?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z; the
//   word table at +0x2E is DeedEffectsDefIndices; the callee 0x006C76B0 is GetDef<COpinionDeedEffectsDef> (sweep3 rename).
//   44 call sites (CTCHeroStats::UpdateOutstandingCrimes through TC interface 0x51, CTCVillage, CTCCreatureOpinionOfHero, the
//   deed log itself).
// Layout (retail, from Ego_r CTCHeroOpinionDeedLog with STLport containers): CTCBase 0xC, OpinionDeedMap +0x0C (12-byte map),
//   OpinionDeedsSearchingForWitnesses +0x18 (4-byte list), NextHandle +0x1C, VillageForCrimes +0x20, WeaponOutDeedHandle +0x28,
//   WeaponOutCrimeEnabled +0x2C, GuardsIgnoreCrimes +0x2D, DeedEffectsDefIndices (ushort[92]) +0x2E (Ego_r +0x3A).
// Order: Ego_r SetVillageForCrimes 0x006FCB00, PeekPDeedEffectsDef 0x006FCB50, OnInitialActivate 0x006FCB80 = retail
//   0x006C55E0, 0x006C5630, OnInitialActivate 0x006C5680.
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0, CDefinitionManager::GetDef<COpinionDeedEffectsDef> 0x006C76B0 (a same-TU stand-in body, see below),
//   the def's Destroy (vtable slot 1) when the local copy's release drops the last reference.
// Copy fix (PLAN3 S2_FC1, family (c)): HEAD's same-TU stand-in explicit specialisation defined the PDB-named pick-any COMDAT
//   ??$GetDef@VCOpinionDeedEffectsDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@@Z with fake bytes (25 B, over a
//   made-up FindDef callee), referenced by the graded call (the home 0x006C76B0 precedes this object in catalog order, so the
//   link keeps the home's copy; an open copy defect of the 2026-12-15 ruling). The def side moves
//   onto the shared engine/COpinionDeedEffectsDef.h, CDefPointer.h and CDefinitionManager.h, whose visible noinline
//   FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY is the real body: the copy is object-identical to the home's.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD     // the 108-byte copy (CDefinitionManager.h NF349 note)
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CDefinitionManager.h"
class CGameDefinitionManager : public CDefinitionManager { };

class CTCBase {
public:
    virtual ~CTCBase();
protected:
    void* ParentThing;                                 // +0x04
    bool  ToBeRemoved;                                 // +0x08
    bool  IsInGlobalUpdateTCs;                         // +0x09
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

enum EOpinionDeedType { };

class CTCHeroOpinionDeedLog : public CTCBase {
public:
    unsigned char  _pad0c[0x2E - 0x0C];                // OpinionDeedMap .. GuardsIgnoreCrimes
    unsigned short DeedEffectsDefIndices[92];          // +0x2E
    CDefPointer<const COpinionDeedEffectsDef> PeekPDeedEffectsDef(EOpinionDeedType type) const;
};

CDefPointer<const COpinionDeedEffectsDef> CTCHeroOpinionDeedLog::PeekPDeedEffectsDef(EOpinionDeedType type) const
{
    CDefPointer<const COpinionDeedEffectsDef> def;
    GetDefinitionManager().GetDef(DeedEffectsDefIndices[type], &def);
    return def;
}
