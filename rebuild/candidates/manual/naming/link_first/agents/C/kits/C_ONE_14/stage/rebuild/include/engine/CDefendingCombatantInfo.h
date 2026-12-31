#ifndef FABLE_ENGINE_CDEFENDINGCOMBATANTINFO_H
#define FABLE_ENGINE_CDEFENDINGCOMBATANTINFO_H
// Original PDB type and retail layout evidence: Codex pass 11 row 0x007355F0 NAMING_EVIDENCE.md.
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
class CThingCreatureBase;class CThing;class CAttackPatternDef;
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
class CCombatManager;class CWorldMap;class CCombatTypeDef;class CAttackingCombatantInfo;
#endif
#ifdef FABLE_RETAIL_CCOMBATRING_CTOR
class CCombatTypeDef; // parameter type of the CCombatRing constructor (opt-in below)
#endif
#ifdef FABLE_RETAIL_CCOMBATRING_ISOUTERRING
class CCombatTypeDef; // parameter type of CCombatRing::IsOuterRing (opt-in below)
#endif
#ifdef FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
class CCombatTypeDef;class CAttackingCombatantInfo; // parameter types of the CCombatWheel members (opt-in below)
#endif
class CDefendingCombatantInfo {
public:
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
 // Retail opt-in (chunk 1020, row 0x006E94D0): the complete Ego_r TPI CDefendingCombatantInfo::CProng (28 bytes: Blocked +0, Prong +4,
 // ProngBlockageTimer +0x10, POccupier +0x14) so a TU can take vector<CProng>::size(), and Ego_r.pdb
 // ?GetProngVector@CProng@CDefendingCombatantInfo@@QBE?AVC3DVector@@M@Z (out of line in retail at 0x006E7FD0; declaration only).
 class CProng {public:
#ifdef FABLE_RETAIL_COMBAT_PRONG_OCCUPIER_PASS26
  // FableWin 0240FDD0; native 006F2C0E reads the pointer at +0x14.
  CThingCreatureBase* GetPOccupyingAttacker() const { return POccupier.Get(); }
#endif
  C3DVector GetProngVector(float rotationAngle) const;                           // 0x006E7FD0
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_CTOR
  // Per-TU opt-in (row 0x006EC380; off by default): the user constructor ??0CProng@CDefendingCombatantInfo@@QAE@ABVC3DVector@@@Z of both PDBs'
  // type records, inline in retail (Blocked, the packed vector, the zero timer, then the empty POccupier). The copy constructor stays implicit
  // (compiler-generated in both PDBs; retail 0x006EFF60). Use with FABLE_RETAIL_C3DVECTOR_PACKED: retail and the PDBs have Prong at +1.
  CProng(const C3DVector& prong) : Blocked(false), Prong(prong), ProngBlockageTimer(0) {}
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_SETTERS
  // Opt-in (C_NIPT2_2, rows 0x006E9140 / 0x006F17A0): the two public members of Ego_r.pdb / FableWin.pdb, out of line in retail. Declarations only.
  void SetBlocked(bool blocked);                                                 // 0x006E9140
  void SetPOccupyingAttacker(CThingCreatureBase& attacker);                      // 0x006F17A0
#endif
  bool Blocked;C3DVector Prong;long ProngBlockageTimer;CIntelligentPointer<CThingCreatureBase> POccupier;};
#else
 class CProng;
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
 class CCombatWheel;
#endif
 class CCombatRing {public:
#ifdef FABLE_RETAIL_CCOMBATRING_CTOR
  // Per-TU opt-in (row 0x006EC380; off by default): ??0CCombatRing@CDefendingCombatantInfo@@QAE@JABVCCombatTypeDef@@@Z. Declaration only.
  CCombatRing(long index, const CCombatTypeDef& def);                            // 0x006EC380
#endif
#ifdef FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
 private:
  void AssignAttackerToProng(CProng*,CThingCreatureBase*,CAttackingCombatantInfo*,bool);
 public:
  bool IsRotating() const {return (float)fabs(DeltaRotation)>DELTA_NOTIONAL_ZERO;}
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
  // Ego_r00711D10 / FableWin024113C0, retail006E8B60.
  void Reset();
  // Both PDBs: const world/wheel, mutable attacker map; retail006EBF70.
  void AssignAttackersToRing(const CWorldMap&,const CCombatWheel&,std::map<CThingCreatureBase*,CAttackingCombatantInfo*>&,const CThingCreatureBase&);
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
  // Retail opt-in (chunk 1020, row 0x006E94D0 CCombatManager::IsCreatureInAttackRingSector): Ego_r.pdb / FableWin.pdb
  // ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QBEPBVCProng@2@ABVCThingCreatureBase@@@Z (0x006E87D0),
  // ?GetAttackerProngVector@..@@QBE?AVC3DVector@@ABVCThingCreatureBase@@@Z (0x006E8810) and ?GetProngSeparationHalfAngle@..@@QBEMXZ
  // (0x006E8460), all out of line in retail. Declarations only: no layout change.
  const CProng* GetAttackerProng(const CThingCreatureBase& attacker) const;     // 0x006E87D0
  C3DVector GetAttackerProngVector(const CThingCreatureBase& attacker) const;   // 0x006E8810
  float GetProngSeparationHalfAngle() const;                                    // 0x006E8460
#endif
#ifdef FABLE_RETAIL_CCOMBATRING_ISOUTERRING
  // Opt-in (hand2a, row 0x006E89B0): Ego_r.pdb ?IsOuterRing@CCombatRing@CDefendingCombatantInfo@@QBE_NABVCCombatTypeDef@@@Z (0x00711110,
  // 16 bytes) / FableWin 0x024103D0 (33 bytes), parameter defender_combat_type_def (Ego_d); defined in combat_manager.cpp and expanded
  // in retail. Declaration only: no layout change.
  bool IsOuterRing(const CCombatTypeDef& defender_combat_type_def) const;
#endif
#ifdef FABLE_RETAIL_CCOMBATRING_GETTERS
  // Opt-in (p25K, row 0x006F2DE0 CGetBestAttackerForProng::operator()): Ego_d.pdb / FableWin.pdb (0x0243A9D0 / 0x0243A9F0)
  // ?GetIndex@CCombatRing@CDefendingCombatantInfo@@QBEJXZ and ?GetRotationAngle@CCombatRing@CDefendingCombatantInfo@@QBEMXZ, expanded in
  // retail (0x006F2E38 `mov ecx,[ebp+8]`, 0x006F2E4F `mov eax,[ebp]`). Inferred bodies (each returns its member).
  long GetIndex() const { return Index; }
  float GetRotationAngle() const { return RotationAngle; }
#endif
#ifdef FABLE_RETAIL_CCOMBATRING_DEBUGPRONGVECTORS
  // Opt-in (row 0x006EB8A0): Ego_r.pdb (0x00714F00) + FableWin.pdb (0x0240E4F0) ?DebugGetAllProngVectors@CCombatRing@CDefendingCombatantInfo@@QBEX
  // AAV?$vector@U?$pair@VC3DVector@@_N@std@@..@std@@M@Z, out of line in retail (landed). Declaration only: no layout change.
  void DebugGetAllProngVectors(std::vector<std::pair<C3DVector,bool> >& prong_vectors, float scale) const;   // 0x006EB8A0
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETATTACKERPRONG_ONE
  // Opt-in (row 0x006E8790): the non-const getter, 0x006E8790 ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QAEPAVCProng@2@ABVCThingCreatureBase@@@Z. Declaration only.
  CProng* GetAttackerProng(const CThingCreatureBase& attacker);
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETALLPRONGS_ONE
  // Opt-in (row 0x006EAB00), off by default: ?GetAllProngs@CCombatRing@CDefendingCombatantInfo@@QAEX.. of Ego_r.pdb. Declaration only.
  void GetAllProngs(std::vector<CProng*>& prongs);
#endif
  float RotationAngle;float DeltaRotation;long Index;float RingThickness;std::vector<CProng> Prongs;};
 class CCombatWheel {public:
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
  // Ego_r007115A0 / FableWin024111A0; expanded in retail006EC850.
  CCombatRing* GetRing(long index){if(index>=0 && (unsigned long)index<CombatRings.size())return &CombatRings[index];return 0;}
  CCombatRing& AddRing(const CCombatTypeDef&); //006EC7D0
  void Init(CCombatManager&,CWorldMap&,const std::map<CThingCreatureBase*,CAttackingCombatantInfo*>&,const CThingCreatureBase&);
#endif
#ifdef FABLE_RETAIL_CCOMBATWHEEL_RESETRINGS
  // Opt-in (C_NIPT2_2, row 0x006E8BD0): ?ResetRings@CCombatWheel@CDefendingCombatantInfo@@QAEXXZ of all three PDBs. Declaration only.
  void ResetRings();                                                             // 0x006E8BD0
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
  // (same opt-in) ?GetRing@CCombatWheel@CDefendingCombatantInfo@@QBEPBVCCombatRing@2@J@Z (0x006E8520) and
  // ?GetRingRadius@..@@QBEMJ@Z (0x006E8850), out of line in retail. Declarations only.
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_GETRING_BODY
  // Per-TU opt-in (row 0x006E8520): the body of the FableWin.pdb debug copy 0x024111E0, a pick-any copy in every TU that uses it.
  const CCombatRing* GetRing(long index) const { if (index >= 0 && (unsigned long)index < CombatRings.size()) return &CombatRings[index]; return 0; }
#else
  const CCombatRing* GetRing(long index) const;                                  // 0x006E8520
#endif
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PLACEMENTVECTOR
  // Retail opt-in (Codex pass 24). Both PDBs and the hidden result at
  // 0x006E89B0 identify this const method.
  C3DVector GetAttackerPlacementVector(const CThingCreatureBase&, const CThingCreatureBase&, long) const;
#endif
  float GetRingRadius(long ring) const;                                          // 0x006E8850
#endif
#ifdef FABLE_RETAIL_CCOMBATWHEEL_UPDATE
  // Opt-in (hand4a, row 0x006ECEA0): Ego_r.pdb + FableWin.pdb ?Update@CCombatWheel@CDefendingCombatantInfo@@QAEXXZ (FableWin
  // 0x02411220), out of line in retail at 0x006E8560 (landed). Declaration only.
  void Update();                                                                 // 0x006E8560
#endif
#ifdef FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
  // Opt-in (kit E4_CALLS_1, rows 0x006E84A0, 0x006E9680, 0x006E9700, 0x006E9D10): the CCombatWheel members of Ego_r.pdb + FableWin.pdb that these
  // rows call or define, all public and out of line in retail. Declarations only.
  bool IsCombatRingOuterRing(const CCombatTypeDef& def, long ring) const;  // 0x006E84A0
  void SetAttackerProngAsBlocked(const CThingCreatureBase& attacker, CAttackingCombatantInfo& attacker_info);   // 0x006E9200
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
  // Ego_r.pdb / FableWin.pdb ?GetWheelRadius@CCombatWheel@CDefendingCombatantInfo@@QBEMXZ, inline in retail (0x006E9680 expands it).
  float GetWheelRadius() const { return GetRingRadius(CombatRings.size() - 1); }
#endif
#endif
  std::vector<CCombatRing> CombatRings;};
#ifdef FABLE_RETAIL_CCOMBATANTINFO_COPIES_OUTOFLINE
 // Opt-in (row 0x006ED270, see engine/CCombatantInfo.h): the implicit destructor, out of line in retail at 0x006F48A0 (landed).
 ~CDefendingCombatantInfo();                                // 0x006F48A0
#endif
 std::map<unsigned __int64,CThingCreatureBase*> Attackers;CCombatWheel CombatWheel;
 C3DVector LastVictimWheelUpdatePos;long LastWheelUpdateWorldFrame;CIntelligentPointer<CThing> PLastAttacker;
 CDefPointer<const CAttackPatternDef> PAttackPattern;long AttackPatternIndex;long FrameForNextInstruction;
};
FABLE_STATIC_ASSERT_AT(44, sizeof(CDefendingCombatantInfo)==0x3c);
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
FABLE_STATIC_ASSERT_AT(46, sizeof(CDefendingCombatantInfo::CProng)==0x1c);
#endif
#endif
