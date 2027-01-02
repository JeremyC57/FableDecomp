T='; new test on the object'; M='best-evidence:header-template-instance'; A='no PDB has STLport; '
CALLERS=[('00497740','00496ee0')]
MODEL={
'004b77a0':'class is the pair of quest_manager.obj, not SQuestPersistEntry'+T,
'004b86b0':'std::_Destroy of the same pair, not the destructor of a pair of another object'+T,
'006fb730':'class is the pair of CSymbolMap, not SSymbolMapEntry'+T,
'004cbb80':'second type is CTCBase* (FableWin.pdb), not int'+T,
'00765cc0':'the inline constructor of the shared header; strong to pick-any (MAY line of main)'+T,
'007688e0':'std::__default_constructed_aux, not the copy constructor; flag /Gr'+T,
'00768fa0':'std::__default_constructed, not the constructor 0x00765CC0; flag /Gr'+T,
'00623c10':'template function std::__median, not a plain function outside std'+T,
'00a45a10':'element type C3DSkeletalBoneMorph, in std'+T,
'00ad0750':'element type COptimisedVertex::CGroup, in std'+T,
'00496ee0':'template function std::__median, not a plain function outside std'+T,
'00497740':'its call of std::__median; the name of this row waits for C_NAMES2_5'+T}
BASIS={
'004cbb80':(M,A+'pair<CIntelligentPointer<CThing>, CTCBase*> is in thing.obj of FableWin.pdb (element of CThing::TCsToBeRemoved), no other pair of a CThing pointer; the constructor is that of STLport _pair.h'),
'007688e0':(M,A+'result in ecx, null pointer in edx, tag on the stack, the constructor expanded: the helper that operator[] of map<EObjectAugmentationType, CObjectAugmentationSoundSet> 0x0076AFF0 makes, as the landed pairs 0x00A606C0/0x00A60860 and 0x005BB32E/0x005BB9E4'),
'00768fa0':(M,A+'as 0x007688E0, one level above: result in ecx, null pointer in edx, nothing on the stack'),
'00623c10':(M,A+'median of three test quests by CTestQuestNameCompare 0x006238A0; same sort as the landed std functions 0x00623C80 and 0x00623E90'),
'00a45a10':(M,A+'element from its place among the landed sort helpers 0x00A45B00 to 0x00A46E00 of C3DSkeletalBoneMorph in lib_3d_skeletal_morph.obj'),
'00ad0750':(M,A+'element from its place before the landed sort helpers 0x00AD08B0 to 0x00AD1DD0 of COptimisedVertex::CGroup in lib_3d_quadric_optimiser_internals.obj'),
'00496ee0':(M,A+'median of three wide strings by CCaseInsensitiveStringCompare; called by the introsort loop 0x00497740; in std as 0x00496FD0 of the same sort')}
HOMES={'??0?$pair@V?$CIntelligentPointer@VCThing@@@@H@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABH@Z':'0080def0','??0CObjectAugmentationSoundSet@@QAE@XZ':'00765cc0','??0CObjectAugmentationSoundSet@@QAE@ABV0@@Z':'007685d0','?__introsort_loop@@YIXPAVCWideString@@00HVCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z':'00497740','??1?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@QAE@XZ':'006fb460'}
CAND=r'CObjectAugmentationSoundSet|SQuestPersistEntry|SSymbolMapEntry|CRuntimeQuestPersistence|CTestQuestNameCompare|CCaseInsensitiveStringCompare|COptimisedVertex|C3DSkeletalBoneMorph|CSymbolInfo|pair<\s*CIntelligentPointer<\s*CThing'
RELABEL={'004cbb80':('std::pair<CIntelligentPointer<CThing>,CTCBase*>','pair'),'007688e0':('std','__default_constructed_aux<CObjectAugmentationSoundSet>'),'00768fa0':('std','__default_constructed<CObjectAugmentationSoundSet>'),
'00623c10':('std','__median<CTestQuest,CTestQuestNameCompare>'),'00a45a10':('std','__median<C3DSkeletalBoneMorph>'),'00ad0750':('std','__median<QuadricOptimiserInternals::COptimisedVertex::CGroup>'),'00496ee0':('std','__median<CWideString,NGameComponentHelpers::CCaseInsensitiveStringCompare>')}
