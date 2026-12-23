G='`scalar deleting destructor\''
def g(a,m,vt,c,pdb): return (a,m,G,'slot 0 of the vftable %s, which the constructor %s stores; %s'%(vt,c,pdb),None)
F='FableWin.pdb (one PDB)'; D='Ego_d.pdb (one PDB)'; T2='Ego_r.pdb and FableWin.pdb'
T=[g('00ce0ec0','NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier','0x012C3434','0x00CDFEB0',F),
g('00d2d900','NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier','0x012CC48C','0x00D2D7B0',T2),
g('00d732c0','NScript::CQ_HangingTreeGoodScript::CHTG_Executioner','0x012D29B8','0x00D73220',D),
g('00e5fcb0','NScript::CV_BodyGuardScript::CHenchmanComment','0x012E70C8','0x00E5F240',D),
g('00e5fce0','NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment','0x012E70E4','0x00E5F640',D),
g('00e5fd10','NScript::CV_BodyGuardScript::CHenchmanRegionExitComment','0x012E7100','0x00E5F880',D),
g('00ee1be0','NScript::CV_TravellingHeroesScript::CTH_SnowTroll','0x012F42B0','0x00EE02C0',T2),
g('00e57a80','NScript::CV_BookCollectingScript','0x012E5EFC','0x00E54310',T2),
g('00e37660','NScript::CV_ArcheryCompetitionScript','0x012E2EE4','0x00E32350',F),
('00d9f1a0','NScript::CQ_MinionCampScript::CMC_Minion','OnPredicateFail','slot 5 of the vftable 0x012D6DAC; '+T2,None),
('00e82940','NScript::CV_FisticuffsClubScript::CFisticuffsClubRing','OnPredicateFail','slot 5 of the vftable 0x012EB02C; '+T2,None),
('0057a253','CTCInventoryExperience','OnItemSelected','slot 33 of the vftable 0x0124F11C; '+F,None),
('00619f30','CTCInventoryMap','OnItemSelected','slot 33 of the vftable 0x01257A9C; '+F,None),
('0072dd10','CTCInventoryMagic','OnItemSelected','slot 33 of the vftable 0x012668EC; '+T2,None)]
WHY={}
T+=[('00cdff50','NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier','OnPredicateFail','slot 5 of the vftable 0x012C3434; '+T2,None),
('00d732a0','NScript::CQ_HangingTreeGoodScript::CHTG_Executioner','OnPredicateFail','slot 5 of the vftable 0x012D29B8; '+T2,None),
('00e54990','NScript::CV_BookCollectingScript','Init','slot 3 of the vftable 0x012E5EFC; '+T2,None)]
