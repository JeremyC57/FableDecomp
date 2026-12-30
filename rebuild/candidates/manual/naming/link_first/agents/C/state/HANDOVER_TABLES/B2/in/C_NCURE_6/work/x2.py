N='SCRATCH/lanes/CB3/nc6/'
open(N+'hdr.py','a').write("""go('CThingBodyReorienter.h',[('''    enum ERotationDirection {''','''#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_FILL
    // Opt-in (row 0x00863CA0): ?FillBodyReorientationPossibleIntersecting@CThingBodyReorienter@@AAEXXZ (private) and the accessor GetThingSearchTools, which
    // Fable.exe expands: both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No layout change.
    @ACC@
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
""")
