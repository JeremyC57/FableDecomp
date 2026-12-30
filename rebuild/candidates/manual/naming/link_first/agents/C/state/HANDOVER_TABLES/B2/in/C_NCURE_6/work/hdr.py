# hdr.py: header texts of the kit from the reading tree's head -> inc/engine and in/C_NCURE_6/hdr (declaration switches, off by default)
import os
S='SCRATCH/';H=os.environ.get('HROOT',S+'wt_cb3_t/rebuild/include/engine/');O=S+'lanes/CB3/nc6/inc/engine/';K=S+'lanes/CB3/in/C_NCURE_6/hdr/';os.makedirs(O,exist_ok=True);os.makedirs(K,exist_ok=True)
def go(n,ed):
    t=open(H+n,newline='').read()
    if n=='CTCTavernGame.h' and 'FABLE_RETAIL_CTCTAVERNGAME_VECTORS' in t:   # C_NTEXT_8 has landed with the same switch: the kit does not carry the header any more
        [os.remove(d+n) for d in(O,K) if os.path.exists(d+n)];return
    for a,b,*k in ed:                                                      # third value: how often the text stands there; the first place (the retail class) is meant
        assert t.count(a)==(k[0] if k else 1),(n,t.count(a),a);t=t.replace(a,b,1)
    for d in(O,K):open(d+n,'w',newline='').write(t)
go('CTCFineDialogue.h',[('''    CTCFineDialogue(CThing& thing);                         // 0x007E2730, ??0CTCFineDialogue@@QAE@AAVCThing@@@Z
''','''    CTCFineDialogue(CThing& thing);                         // 0x007E2730, ??0CTCFineDialogue@@QAE@AAVCThing@@@Z
#ifdef FABLE_RETAIL_CTCFINEDIALOGUE_RESET
    // Opt-in (rows 0x007E2780, 0x0065B0B4): ?Reset@CTCFineDialogue@@QAEXXZ. Declaration only: no layout change.
    void Reset();                                           // 0x007E2780
#endif
''')])
go('CTCVillage.h',[('''#ifdef FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE
    // Retail opt-in (wf17, row 0x007E2A60''','''#ifdef FABLE_RETAIL_CTCVILLAGE_TOGGLETORCHTYPES
    // Opt-in (row 0x00659295): ?InitialiseToggleTorchTypes@CTCVillage@@AAEXAAVCThingObject@@@Z, private. Declaration only: no layout change.
private:
    void InitialiseToggleTorchTypes(CThingObject& object);   // 0x00659295
public:
#endif
#if defined(FABLE_RETAIL_CTCVILLAGE_ONKILL) && !defined(FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS)
    // Opt-in (row 0x0065B0B4): ?OnKill@CTCVillage@@UAEXXZ, class table slot 14; FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS has it too. Declaration only: no layout change.
    virtual void OnKill();                                   // 0x0065B0B4
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_RESETCRIER
    // Opt-in (row 0x0065935E): ?ResetCrier@CTCVillage@@QAEXXZ. Declaration only: no layout change.
    void ResetCrier();                                       // 0x00658E73
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE
    // Retail opt-in (wf17, row 0x007E2A60''')])
go('CThingAICreature.h',[('''#ifdef FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION
''','''#ifdef FABLE_RETAIL_CTHINGAICREATURE_REQUIRESAUTOPLACEMENT
    // Opt-in (row 0x0065935E): ?RequiresAutoPlacement@CThingAICreature@@QAE_NXZ, Ego_r.pdb, FableWin.pdb, Ego_d.pdb. Declaration only: no layout change.
    bool RequiresAutoPlacement();                                        // 0x00833710
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION
''')])
go('CTCSpecialAbilities.h',[('''#ifdef FABLE_RETAIL_CTCSPECIALABILITIES_ISABLETOUSEANYABILITY
''','''#ifdef FABLE_RETAIL_CTCSPECIALABILITIES_TOGGLEUSINGABILITY
// Opt-in (row 0x005EEA9B): ?ToggleUsingAbility@CTCSpecialAbilities@@QAE_NW4EHeroAbility@@@Z, Ego_r.pdb, FableWin.pdb, Ego_d.pdb. Declaration only: no layout change.
public: bool ToggleUsingAbility(EHeroAbility ability);                    // 0x0072AC90
#endif
#ifdef FABLE_RETAIL_CTCSPECIALABILITIES_ISABLETOUSEANYABILITY
''')])
go('CMinimapData.h',[('''#ifdef FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
''','''#ifdef FABLE_RETAIL_CMINIMAPDATA_CTOR_DECL
    // Opt-in (row 0x00642A30): ??0CMinimapData@@QAE@XZ, public. Declaration only: no layout change.
    CMinimapData();                                                     // 0x00642A30
#endif
#ifdef FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
''')])
go('CTCRandomAppearanceMorph.h',[('''#ifdef FABLE_RETAIL_DECAPITATE_PASS29
''','''#ifdef FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED
public:
 // Opt-in (row 0x008BC1A0): ?SetAppearanceSeed@CTCRandomAppearanceMorph@@QAEXK@Z. Declaration only: no layout change.
 void SetAppearanceSeed(unsigned long seed);                                 // 0x00728460
#endif
#ifdef FABLE_RETAIL_DECAPITATE_PASS29
''')])
go('CTCInventoryAbilities.h',[('''#ifdef FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNEDPC
''','''#ifdef FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNED
    // Nested opt-in (row 0x005F694D): ?ResetAssignedAbilities@CTCInventoryAbilities@@QAEXXZ. Declaration only: no layout change.
    void ResetAssignedAbilities();                                                                               // 0x005F694D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNEDPC
''')])
go('NPlayerGui_CDrawQuestInfo.h',[('''class C2DVector; class CEnginePrimitivePrepareInfo;
''','''class C2DVector; class CEnginePrimitivePrepareInfo;
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
class CTimer;
#endif
'''),('''#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE
    // Opt-in (row 0x0064FA0F''','''#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
    // Opt-in (rows 0x0064F93F, 0x0064FA77, 0x0064FADF): ?AddTimer@CDrawQuestInfo@NPlayerGui@@QAEJABVCTimer@@ABVCCharString@@M@Z,
    // ?AddCounterList@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z and ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@_NM@Z, public.
    // Declarations only: no layout change.
public:
    long AddTimer(const CTimer& timer, const CCharString& symbol, float scale);          // 0x0064F93F
    long AddCounterList(const CCharString& symbol, long maximum, float scale);           // 0x0064FA77
    long AddTick(const CCharString& symbol, bool ticked, float scale);                   // 0x0064FADF
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE
    // Opt-in (row 0x0064FA0F'''),('''#if defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE)
''','''#if defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS)
''')])
go('CThingBodyReorienter.h',[('''    enum ERotationDirection {''','''#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_FILL
    // Opt-in (row 0x00863CA0): ?FillBodyReorientationPossibleIntersecting@CThingBodyReorienter@@AAEXXZ (private) and the accessor GetThingSearchTools, which
    // Fable.exe expands (private): both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Needs engine/CMainGameComponent.h and engine/CWorld.h before. No layout change.
    class CThingSearchTools& GetThingSearchTools() const { return CMainGameComponent::Get()->GetWorld().GetThingSearchTools(); }
    void FillBodyReorientationPossibleIntersecting();                   // 0x00863CA0
#endif
    enum ERotationDirection {''')])
go('CTCDExplosion.h',[('''#ifdef FABLE_RETAIL_CTCDEXPLOSION_CONSTRUCT
''','''#ifdef FABLE_RETAIL_CTCDEXPLOSION_SETSPECIFICTHINGS
    // Opt-in (row 0x0080CC40): ?SetSpecificThingsToHit@CTCDExplosion@@QAEXABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z, public.
    // Declaration only: no layout change.
    void SetSpecificThingsToHit(const std::vector<CThing*>& things);     // 0x0080CC40
#endif
#ifdef FABLE_RETAIL_CTCDEXPLOSION_CONSTRUCT
''')])
go('CTCHeroAttachableAppearanceModifiers.h',[('''#ifdef FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
    void GetAppearanceModifierList(''','''#if defined(FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_GETMESHES) && !defined(FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW)
    // Opt-in (row 0x00707B10): ?GetMeshesAndMorphSets@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@
    // VCEngineTextureMorphSet@@@std@@.. (public). Declaration only: no layout change.
    void GetMeshesAndMorphSets(std::vector<std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> >&) const;   // 0x00707B10
#endif
#ifdef FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
    void GetAppearanceModifierList(''')])
T='''    unsigned char       BoxHandles[0xc];                     // +0x50 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       BetHandles[0xc];                     // +0x5c vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       MoneyHandles[0xc];                   // +0x68 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       WinningsHandles[0xc];                // +0x74 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
'''
U='''    unsigned char       UIComponents[0xc];                   // +0x0c vector<NUISystem::CComponent_*,std::allocator<NUISystem::CComponent_*>_>
'''
G='''#ifdef FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27
    CArray<CEnginePrimitiveHandle> Handles;
'''
C='''#ifndef FABLE_ENGINE_CTCTAVERNGAME_H
'''
go('CTCTavernGame.h',[(U,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    // Opt-in (row 0x005EC8A0, the constructor): the six vectors with their Ego_r.pdb types, in STLport's 12 bytes. No layout change. The includer has
    // stlport/fable_containers.h and engine/CEnginePrimitiveHandle.h before; not with FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27.
    std::vector<NUISystem::CComponent*> UIComponents;        // +0x0c
#else
'''+U+'#endif\n',2),(G,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    std::vector<CEnginePrimitiveHandle> Handles;             // +0x44
#elif defined(FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27)
    CArray<CEnginePrimitiveHandle> Handles;
'''),(T,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    std::vector<CEnginePrimitiveHandle> BoxHandles;          // +0x50
    std::vector<CEnginePrimitiveHandle> BetHandles;          // +0x5c
    std::vector<CEnginePrimitiveHandle> MoneyHandles;        // +0x68
    std::vector<CEnginePrimitiveHandle> WinningsHandles;     // +0x74
#else
'''+T+'#endif\n',2)])
# after a run of hdr.py: pin CMinimapData.h again (pin_asserts.py), see nc6/pin
