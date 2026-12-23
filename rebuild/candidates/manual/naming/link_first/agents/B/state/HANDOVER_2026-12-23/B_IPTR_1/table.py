P2='Ego_r.pdb and FableWin.pdb'; F1='FableWin.pdb (one PDB)'
IP='CIntelligentPointer<const CThing>'; ip=lambda s: 'CIntelligentPointer<%s>'%s
def I(a,s,why): return (a,IP,ip(s),'converting constructor from %s; %s'%(ip(s),why),None)
T=[('00419352','CNetworkClient','~CNetworkClient',F1+'; compiler-generated in both PDBs; its caller 0x00419365 is slot 0 of the vftable 0x0122EDAC',None),
('00419764','CFrameRateSmoother','~CFrameRateSmoother',F1+'; compiler-generated in both PDBs; its caller 0x0041977D is slot 0 of the vftable 0x0122F168',None),
('00455e59','CSimVoice','~CSimVoice',F1+'; compiler-generated in both PDBs; its caller 0x00455E90 is slot 0 of the vftable 0x012337AC',None),
('0047955b','COpinionDeedReactionDef','~COpinionDeedReactionDef',F1+'; compiler-generated in both PDBs; 0x00479466 and 0x00479630 bind it',None),
('005ec8a0','CTCTavernGame','CTCTavernGame',P2+' (CThing&)',None),
('007d09c0','CTCTavernGameShoveHaPenny','CTCTavernGameShoveHaPenny',P2+' (CThing&)',None),
('004d5995','CTCTavernGameShoveHaPenny','Alloc',P2,None),
('007d7b80','CTCTavernGameSpotTheAddition','NewRound',P2+'; slot 32 of the vftable 0x0126F814',None),
('007d8da0','CTCTavernGameSpotTheAddition','CTCTavernGameSpotTheAddition',P2,None),
('007d9ed0','CTCTavernGameSpotTheAddition','`scalar deleting destructor\'',F1+'; slot 0 of the vftable 0x0126F814',None),
('007d9ef0','CTCTavernGameSpotTheAddition','~CTCTavernGameSpotTheAddition',F1+'; compiler-generated in both PDBs; its caller is 0x007D9ED0',None),
I('007c2930','CThing','five landed callers bind it so'),
I('0090dea0','CThingAICreature','by exclusion among the ten bodies; 0x0090E5D0 expands the same instance'),
I('00910bb0','const CThingCreatureBase','stands before IS_THING_DEAD of the same pointer 0x00910BE0, as in FableWin'),
I('00911600','const CThingGameObject','stands beside CAIStateGroup_Guard::Update 0x00911630, as in FableWin'),
I('00926660','const CThing','stands among the sort helpers of the same pointer 0x009265C0 / 0x00926690'),
I('00930d20','CThingPlayerCreature','0x00932B50 and 0x009334F0 bind it so'),
I('00935500','const CThingPlayerCreature','stands beside CAIStateGroup_MinionFaceHero 0x00935530, as in FableWin'),
I('00935a40','CThingObject','stands beside CAIStateGroup_MinionPutOutFires 0x00935A80, as in FableWin'),
I('00936860','CThingDeadCreature','stands with the CThingDeadCreature helpers of CAIStateGroup_MinionWatchFires, as in FableWin'),
('005eda20','CTCTavernGame','QuitMidGame',F1+'; slot 34 of the vftable 0x012560BC',None),
('00f25f00','CArenaCreatureDef','Copy',P2+'; slot 19 of the vftable 0x012FB358',None)]

WHY={}
