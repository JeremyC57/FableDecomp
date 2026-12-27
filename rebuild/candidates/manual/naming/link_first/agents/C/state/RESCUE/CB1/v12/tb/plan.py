import os,re,collections
D=os.environ['L']+'/v12/tb/'; W=os.environ['W']
G=collections.OrderedDict()
def g(kit,name,rows,nb='',hdr=''): G[name]=(kit,rows.split(),nb.split(),hdr)
g(1,'defs root table 0x01230BA0 in containers','004304a0 00472c2a 004edfdc 004f9df8 00632ff0 0067cc50','','CDefPointeeBase.h CControlsDef.h NSpeechGainManager_CDialogueLayerDef.h CCardPositionsDef.h')
g(1,'CDefClassBase copy ctor','0046644c','','CDefClassBase.h')
g(1,'primitive handle','0043f6c0 004400c0 00440180 004413c0','','CEnginePrimitiveHandle.h')
g(1,'input','004455d0 00447ab0 0048d390 00687a30','00687df0','CInputTypeBase.h CInputProcessGameBase.h CInputProcessJumpingAndRolling.h')
g(1,'reactions','00677520 00677540 006775b0 006fed30 006ff930','','CReactionMatch.h CReactionFrequencyTraits.h')
g(1,'files and network','0040a740 005177e0 00415e50','','CMemoryFile.h CNetworkServer.h')
g(1,'cameras','006971a0 006fd8c0 006fd9f0 006fe780','','CAIGameCameraBase.h CGameCameraBase.h')
g(1,'CTC with a right object','0055d520 0055de40 006398b0 0063a230 006ddae0 006dfb40 006e0500','0055d4d0','CTCPhotojournalCapture.h CTCRegionDisplay.h CTCTrophy.h C3DPositionInterpolator.h')
g(1,'combat actions','0066a560 00690db0 006f1770','006f1750','CCombatAction_GenericResponseToDecapitation.h CCombatSequenceGeneric.h')
g(1,'single classes with a right object','004fa550 00523440 00687730 006e7c90','','CIDrawWorldMap.h CThingManager.h CMessageEvent.h')
g(1,'engine singletons','00433693 00434e10 004354c0 0044bc10 00488020 006b2a70 006b4900 0052e360','0043368b 004354a0 006b7360','CStartupDefinitionManager.h CDisplayEngine.h CPlayer.h CIDrawEnvironment.h CEnvironment.h')
g(2,'defs','004d4fcf 004d5eca 004d6320 004d6638 004de8c2 004e06c3 004e0d7e 004e1516 004e1748 004e2170 004e26f1 004e373b 004e424b 004ebba3 004ebdf1 004ecafd','004d89ca 004de916 004d4fe6 004d92c6 004e157c 004d9845 004e0d62 004e26d5 004e0701 004e3210 004e32f9 004e422f 004ecae1 004ebbec 004ebe96','CInterestingToVillagersDef.h CCarriedReadableDef.h CTCVolumeContainmentTrackerDef.h CFireheartMinigameDef.h CBossDef.h CShopDef.h CVillageDef.h CObjectAugmentationsDef.h')
g(2,'CTC','0047df8a 0047e07f 004da9d7 004dc03d 004db433 004dc659 004de742 004e0350 004e0398 004e0afb 004e0b23 004e0bf6 004e33bb 004e48a7 005da6a0 005e4030 005e41e0 00702aa0 0071afe0','004861c3 004dc021 004db461 004dc63d 004e09e4 004e037c 004e241c 004e290e 004e2947 007ffd60 004e0bda 004e339f 004e48da 005dae20 005e9800 00702bf0 0071b100','CTCInGameMenu.h CTCActionUseReadable.h CTCVillageMember.h CTCNamedUserActionPoints.h CTCParticleAttacher.h CTCNymph.h CTCWeapon.h CTCQuestCompletionUI.h CTCDayOrNightOnlySupport.h CTCEmoteIcon.h')
g(3,'scripted control','00712df0 00714d30 00717950 00717bc0 00717e60','007190c0 00713240 00718d90 0071a530 0071a5a0 0071a500 00718840','NTCScriptedControl_CScriptConversation.h NTCScriptedControl_CActionTalkBase.h CTCScriptedControl.h')
g(3,'spirit input','006a9140','006a91d0','CInputProcessControlSpirit.h')
g(3,'views','0069e940')
g(3,'creature action base','00693c70','','CCreatureActionBase.h')
g(3,'script interface','006e7150 006e7740 006e7d50','','CGameScriptInterfaceBase.h CGameScriptInterface.h')
if __name__=='__main__':
    R=set(open(D+'rows.lst').read().split())-{'004dabbc','00715710','007158f0'}   # these three go to D2 (main, 2026-12-27); A=[a for v in G.values() for a in v[1]]; print('missing',sorted(R-set(A)),'extra',sorted(set(A)-R),'double',[a for a,c in collections.Counter(A).items() if c>1])
    for k in(1,2,3): print('kit',k,'open',sum(len(v[1]) for v in G.values() if v[0]==k),'neighbours',sum(len(v[2]) for v in G.values() if v[0]==k))
    cl=open(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv').read().splitlines(); last={}
    for l in cl:
        q=l.split('\t')
        if len(q)<5: continue
        for a in set(re.findall(r'\b00[0-9a-f]{6}\b',q[2].lower().replace('0x',''))): last.setdefault(a,{})[q[1]]=(q[0],q[4])
        for h in set(re.findall(r'(\w+\.h)\b',q[2])): last.setdefault(h,{})[q[1]]=(q[0],q[4])
    for n,v in G.items():
        r=collections.defaultdict(list)
        for a in v[1]+v[2]+v[3].split():
            if a.endswith('.h') and not os.path.exists(W+'/rebuild/include/engine/'+a): r['NO SUCH HEADER'].append(a); continue
            h=[k+':'+x[1] for k,x in sorted(last.get(a,{}).items()) if x[1] not in('done','released')]; r[' '.join(h) or 'free'].append(a)
        print('##',v[0],n); [print('   ',k,':',' '.join(x)) for k,x in r.items()]
