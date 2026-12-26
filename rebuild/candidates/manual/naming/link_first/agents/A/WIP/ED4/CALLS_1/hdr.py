import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
H='rebuild/include/engine/'
edf(H+'CTCVillage.h','''    template<class T> void RemoveThingFromTaskList(const CThing&,std::list<CCountedPointer<T> >&) const;
#endif
''','''    template<class T> void RemoveThingFromTaskList(const CThing&,std::list<CCountedPointer<T> >&) const;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS
    // Opt-in (kit E4_CALLS_1, rows 0x0065BE32 and 0x0066106D..0x006610B5): Ego_r.pdb / FableWin.pdb ?ClearOutInvalidTasks@CTCVillage@@AAEXXZ and
    // FableWin.pdb ??$ClearOutInvalidTasks@V<task class>@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@...@Z, one per task list. Private;
    // declarations only, no layout change.
    void ClearOutInvalidTasks();                                         // 0x0065BE32
    template<class T> void ClearOutInvalidTasks(std::list<CCountedPointer<T> >& tasks) const;
#endif
''')
edf(H+'CDefendingCombatantInfo.h','''  void Update();                                                                 // 0x006E8560
#endif
''','''  void Update();                                                                 // 0x006E8560
#endif
#ifdef FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
  // Opt-in (kit E4_CALLS_1, rows 0x006E84A0, 0x006E9680, 0x006E9700, 0x006E9D10): the CCombatWheel members of Ego_r.pdb + FableWin.pdb that these
  // rows call or define, all public and out of line in retail. Declarations only.
  bool IsCombatRingOuterRing(const CCombatTypeDef& def, long ring) const;  // 0x006E84A0
  void SetAttackerProngAsBlocked(const CThingCreatureBase& attacker, CAttackingCombatantInfo& attacker_info);   // 0x006E9200
#endif
''')
edf(H+'CTCHeroExperience.h','''    long GetExperienceSpentOnStat(EHeroTrainableStatType)const;                // 0x006D64A0
#endif
''','''    long GetExperienceSpentOnStat(EHeroTrainableStatType)const;                // 0x006D64A0
#endif
#ifdef FABLE_RETAIL_CTCHEROEXPERIENCE_SETSPENTONSTAT
    // Opt-in (kit E4_CALLS_1, rows 0x006D65C0 self, 0x00572672 UpdateExternalExperienceSpendStat): the PDB name
    // ?SetExperienceSpentOnStat@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z (public). Declaration only.
    void SetExperienceSpentOnStat(EHeroTrainableStatType stat, long amount);   // 0x006D65C0
#endif
''')
edf(H+'CTCInventoryExperience.h','''    long          PointsWill;                                // +0x26c
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
''','''    long          PointsWill;                                // +0x26c
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_EXTERNALSPEND_DECL
    // Opt-in (kit E4_CALLS_1, row 0x00572672): Ego_r.pdb ?UpdateExternalExperienceSpendStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@J@Z
    // (public) and ?GetTCHeroExperience@CTCInventoryExperience@@AAEPAVCTCHeroExperience@@XZ (private). Declarations only.
public:
    void UpdateExternalExperienceSpendStat(enum EHeroTrainableStatType stat, long amount);   // 0x00572672
private:
    class CTCHeroExperience* GetTCHeroExperience();          // 0x0056FF3D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
''')
edf(H+'CDefendingCombatantInfo.h','class CDefendingCombatantInfo {\npublic:','#ifdef FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES\nclass CCombatTypeDef;class CAttackingCombatantInfo; // parameter types of the CCombatWheel members (opt-in below)\n#endif\nclass CDefendingCombatantInfo {\npublic:')
