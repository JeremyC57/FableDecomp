import sys,os,re
from vm import *
os.chdir(S+'/wt_p2');sys.path.insert(0,'tools/decomp_pipeline')
import naming_status as N
ps=N.pdb_sets()
own=collections.defaultdict(set)
for a,s in SELF.items():own[s].add(a)
def cl(k,v,cmpr='CKeyPairCompareLess'):
    return None
# sort addr -> (template args K V Cmp decorated, witness text)
L='V?$CKeyPairCompareLess@%s@@'
def T(kv,c=None):return kv+(c or L%kv)
E_='W4%s@@'
tm={
0x4d2470:(T('MW4EConversationAttitude@@'),'CSubtitledMessage ctor 0x004CE550 (map P2, landed)','landed binding of 0x004D2470 there is sort<pair<float,EConversationAttitude>*>; FableWin holds this Sort/Update next to the CSubtitledMessage maps'),
0x4d24f0:(T('MVCCharString@@'),'CSubtitledMessage ctor 0x004CE550','landed binding of 0x004D24F0 there is sort<pair<float,CCharString>*>'),
0x4d2570:(T('MVCCameraTag@CSubtitledMessage@@'),'CSubtitledMessage ctor 0x004CE550','landed binding of 0x004D2570 there is sort<pair<float,CCameraTag>*>; its callees 0x004D2330 / 0x004D1AE0 carry the same pair'),
0x5e3ad0:(T('W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@'),'CAnimationEntry::AddComponent 0x005DEB40 (map P2, landed) and StatRegisterClass 0x005DD670 (P1)','landed binding from 0x005DD670 is sort<pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >*>'),
0x5e3cd0:(T('KVCAnimationEntry@@'),'CVectorMap<ulong,CAnimationEntry>::SortAndTrim 0x005DEDC0 (landed)','callee introsort 0x005E3B50 is landed as pair<ulong,CAnimationEntry>'),
0x6813a0:(T('W4EReactionSpeechType@@J'),'CSimVoice::Add 0x00680A40 (landed)','Ego_r types CSimVoice+8 Voices as CVectorMap<EReactionSpeechType,long>; callee introsort 0x00681270 is landed with that pair; the only such map in the CSimVoice object (FableWin 0x0200C3A0..0x0200D4A0 has the same members)'),
0x6a3f20:(T('JV?$CIntelligentPointer@VCThing@@@@'),'CTCCarrying::OnCreate 0x006A2540 (P2) and CTCBoastingPodium::OnInitialActivate 0x00814260 (P2)','landed binding from 0x00814260 is sort<pair<long,CIntelligentPointer<CThing> >*>; introsort callee 0x006A3E00 has the same pair'),
0x6bb140:(T('KV?$CCountedPointer@VCFaction@@@@'),'CFactionManager ctor 0x006B97E0 (P1)','Ego_r types CFactionManager+0 Factions with this map; introsort callee 0x006BB040 landed with the same pair'),
0x6bf6a0:(T('JVCRegisteredMusicEntry@CMusicManager@@'),'CMusicManager::RegisterMusic 0x006BE080 (P1, landed)','Ego_r types CMusicManager+0x1C RegisteredMusic with this map; introsort callee 0x006BF570 landed with the same pair'),
0x6fd380:(T('KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@'),'NAnimationEvents::CManager::AddEventToAnim 0x006FA3F0 (P1, landed)','introsort callee 0x006FD1E0 landed with pair<ulong,CSmallVector<CEvent,32> >'),
0x721fe0:(T('JVCTextureLayer@CTCHeroMorph@@'),'CTCHeroMorph::UpdateTextureMorphs 0x0071DE80 (P1, landed)','callee 0x00721E20 introsort is landed and mapped (STD) as pair<long,CTCHeroMorph::CTextureLayer>'),
0x7441d0:(T('KVCRegisteredModeInfo@CTCCreatureModeManager@@'),'CTCCreatureModeManager::RegisterModes 0x0073B130 (P1)','landed binding from 0x0073B130 is sort<pair<ulong,CRegisteredModeInfo>*>'),
0x7597c0:(T('W4EBodyLocation@@VCEntry@CWoundMorphs@@'),'CWoundMorphs::GetPRandomWoundForLocation 0x00757870 / TransferBinaryIn 0x00757990 (P1, landed)','introsort callee 0x00759660 landed with pair<EBodyLocation,CWoundMorphs::CEntry>'),
0x76c000:(T('KVC3DVector@@','V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@'),'CParticleSystem::Update 0x00AF59A0 (P1) and CParticleUpdateParameters::Update 0x0076C750 (P1)','landed binding from 0x00767DA0 is sort<pair<ulong,C3DVector>*, CParticleUpdateCCompareVector>'),
0x76c1a0:(T('KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@','V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@'),'CParticleSystem::Update 0x00AF59A0 (P1) and CParticleUpdateParameters::Update 0x0076C750 (P1)','landed binding from 0x00767DA0 is sort<pair<ulong,CParticleUpdateParamDesc>*, CParticleUpdateCCompareParamDesc>'),
0x81e030:(T('W4EHeroMorphType@@VCTextureMorphEntry@@'),'CTextureMorphs::TransferBinaryIn 0x0081B300 (P1, landed)','introsort callee 0x0081DB70 landed with pair<EHeroMorphType,CTextureMorphEntry>'),
0x81e090:(T('W4EHeroMorphType@@VCEntry@CParticleMorphs@@'),'CParticleMorphs::Add 0x0081B490 / TransferBinaryIn 0x0081B510 (P1)','introsort callee 0x0081DC80 landed with pair<EHeroMorphType,CParticleMorphs::CEntry>'),
0x86dd20:(T('KVCTextureMorph@CRandomAppearanceMorph@@'),'CRandomAppearanceMorph method 0x0086BC10','landed binding from 0x0086BC10 is sort<pair<ulong,CTextureMorph>*>; the 12-byte element fits; the other map of the class (long,CSkeletalMorph; 16 bytes) is 0x0086DD80'),
0x86dd80:(T('JVCSkeletalMorph@CRandomAppearanceMorph@@'),'CRandomAppearanceMorph::AddSkeletalMorph 0x0086BB60 (P1)','landed binding from 0x0086BB60 is sort<pair<long,CSkeletalMorph>*>'),
0x8701d0:(T('W4EExpressionType@@VCEntry@CExpressionSet@@'),'CExpressionSet::TransferBinaryIn 0x0086F680 (P1, landed)','the PDBs list one CVectorMap in CExpressionSet (EExpressionType, CEntry); landed Add 0x0086F600 uses the stand-in CLongMapValue8'),
0x88d130:(T('JPAVCAIStateGroupBase@@','V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@'),'CAIBrain::InitStateGroups 0x0088BF30 (P1)','landed binding from 0x0088BF30 is sort<pair<long,CAIStateGroupBase*>*, CKeyPairCompareGreater>'),
0x9939b0:(T('JVCSoundBankRecord@@'),'CASoundManager::RegisterSoundBank 0x009919C0 / RegisterAtmosSoundBank 0x00991C10','landed Insert 0x009937D0 spells this map CVectorMap<long,CSoundBankRecord>'),
0x9b84c0:(T('KVCSubDefInfo@CDefClassBase@@'),'CParentDefClassBase::RemoveSubDef 0x009B0170 (P2, landed) and AddSubDef 0x009B00D0 (P2)','introsort callee 0x009B7DD0 landed with pair<ulong,CSubDefInfo>'),
0x9b8520:(T('KJ'),'CDefinitionManager::LoadBinaryDefinitions 0x009AFB90 (P1) and CCRCSymbolMap::UpdateDirtyQuick 0x00A38FE0 (P1)','Ego_r types CDefinitionManager+0x70 NameCRCToIndexMap and CCRCSymbolMap+4 SLONGMap with this map'),
0x9b8ef0:(T('VCCharString@@K'),'CDefinitionManager::CheckDependencies 0x009B05F0 (P1, landed) and CParticleProgram::ReadFromFile 0x00AE3C30 (P1)','landed binding from 0x00AE3C30 is sort<pair<CCharString,ulong>*>'),
0x9b9490:(T('KVCDefClassInfo@CDefinitionManager@@'),'CDefinitionManager::AddDefClass 0x009B0AC0 (P2, landed)','Ego_r types CDefinitionManager+0x84 DefClassInfo with this map; introsort callee 0x009B9320 landed with the same pair'),
0x9e7e40:(T('VCCharString@@VCSymbolInfo@CSymbolMap@@','V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@'),'CSymbolMap::UpdateDirtyQuick 0x009E5C60 (P1)','Ego_r types CSymbolMap+4 SLONGMap with this map, CCompareString included'),
0xa84160:(T('_K_N'),'CNavSwitchableLeafNode ctors 0x00A79930 / 0x00A79A30 (P1)','landed binding from 0x00A79A30 is sort<pair<unsigned __int64,bool>*>'),
0xa841f0:(T('_KPAVCANavQuadTreeNode@@'),'CNavQuadTree::LoadFromFile 0x00A7AF60 (P1)','landed binding from 0x00A7AF60 is sort<pair<unsigned __int64,CANavQuadTreeNode*>*>'),
0xa84cf0:(T('JV?$CCountedPointer@VCNavConnectorNode@@@@'),'CNavQuadTree::LinkToNeighbouringMaps 0x00A7A650 (P1, landed)','callees 0x00A847C0 (map STD) and 0x00A84380 carry pair<long,CCountedPointer<CNavConnectorNode> >'),
0xa853a0:(T('_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@'),'CNavQuadTree::Initialise 0x00A7A8D0 (P1, landed)','0x00A853A0 itself is landed as sort<pair<unsigned __int64,list<C2DLineF> >*>'),
0xaea880:(T('JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@'),'CParticleEmitterDatabase::CreateEmitterTemplate 0x00AE8C30 (P1)','introsort callee 0x00AEA780 carries pair<long,CCountedPointer<CParticleEmitter> >'),
0xaf3b70:(T('VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@'),'NParticleEngine::CPSCManager ctor 0x00AF2970 (P1, landed)','the PDBs list one CVectorMap with CRegisteredPSCInfo; 16-byte element = CCharString + 12-byte info'),
0xbef5c0:(T('JVCCompositeSurfaceInfo@@'),'CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 (P1, landed)','landed binding from 0x00BECBA0 is sort<pair<long,CCompositeSurfaceInfo>*>'),
0xbefc20:(T('U?$pair@JJ@std@@VCEngineTextureDecal@@'),'CEngineInternalPrimitiveMorphInfo::InitialiseTextureDecals 0x00BECDE0 (P1)','callees 0x00BEFA20 / 0x00BEF920 are mapped (STD) with pair<pair<long,long>,CEngineTextureDecal>'),
0xcbd370:(T('_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@'),'CRuntimeScriptedEntityPersist::SetEntityPersistScript 0x00CB82F0 (P1)','its Sort twin 0x00CBD5B0 is mapped P1 with this type; callee introsort 0x00CBCA50 mapped STD'),
0xcbdf70:(T('VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@','V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@'),'CScriptBase::PostAddScriptedEntities 0x00CB8930 (P1)','callees 0x00CBDAD0 / 0x00CBD420 are mapped (STD) with pair<CCharString,CCountedPointer<CEntityScriptBindingBase> >'),
}
def spell(m,c):
    b='?%s@?$CVectorMap@'%m
    ar=tm[c][0];s=b+ar+'@@QAEXXZ'
    if s in ps:return s,'exact'
    # cmp may use back-references, match on K,V prefix
    kv=ar.split('V?$CKeyPairCompare')[0].split('V?$CCompareString')[0].split('V?$CParticleUpdateCCompare')[0]
    h=[x for x in ps if x.startswith(b+kv) and x.endswith('QAEXXZ')]
    return (h[0] if len(h)==1 else s),'prefix%d'%len(h)
if __name__=='__main__':
    for c in tm:
        for a,m in by[c]:
            s,k=spell(m,c);print(a,m,k,s in ps,sorted(own[s]-{a}),'' if s in ps else s)
