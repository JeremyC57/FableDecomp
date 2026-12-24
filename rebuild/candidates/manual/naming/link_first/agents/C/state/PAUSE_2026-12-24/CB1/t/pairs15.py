import subprocess,re,os,sys
W=os.environ['W']; os.chdir(W)
S='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n'
D='#define FABLE_RETAIL_STLP_DESTROY_FASTCALL\n'
QC=S+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_CQUESTMANAGER\n#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST\n#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE\n#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST\n#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP\n'
CM=S+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CCOUNTEDPOINTER\n#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS\n'
SI='#define FABLE_RETAIL_CCHARSTRING\n'
R={ # row: (kind, C++ type, decorated, what, defines, includes, name note)
'004a8fb0':('d','CAtmosCopyInfo','??1CAtmosCopyInfo@@QAE@XZ','the HD file name, then the DVD file name',S,['engine/CAtmosCopyInfo.h'],'first of the chain ~T 0x004A8FB0, ??_G 0x004AA690, std::_Destroy 0x004ABC00 of list<CAtmosCopyInfo> CWorld::AtmosBanksWaitingToCopy'),
'004abc00':('D','CAtmosCopyInfo','??$_Destroy@VCAtmosCopyInfo@@@std@@YIXPAVCAtmosCopyInfo@@@Z','a CAtmosCopyInfo in place',S,['engine/CAtmosCopyInfo.h'],'third of the chain ~T 0x004A8FB0, ??_G 0x004AA690, std::_Destroy 0x004ABC00'),
'004af240':('d','CQuestManager::CQuestCard','??1CQuestCard@CQuestManager@@QAE@XZ','the script name, then the definition name',QC,['stlport/fable_containers.h','engine/CCountedPointer.h','engine/CQuestManager.h'],'after ~CBoast 0x004AF220; chain ~T 0x004AF240, ??_G 0x004B7600, std::_Destroy 0x004B83B0. By emission order: CPersistInfo (0x004B65C0) has two strings at the same offsets and the same bytes'),
'004b65c0':('d','NQuestManager::CRuntimeQuestPersistence::CPersistInfo','??1CPersistInfo@CRuntimeQuestPersistence@NQuestManager@@QAE@XZ','the persist script, then the quest name',S+'#define FABLE_RETAIL_CQUESTMANAGER\n#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE\n#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS\n',['stlport/fable_containers.h','engine/CScriptInfo.h','engine/CScriptInfoManager.h','engine/CQuestManager.h'],'directly before 0x004B65E0, the assignment of a class of exactly two CCharString, and ~pair<CCharString,CPersistInfo> 0x004B6A80. By emission order: CQuestCard (0x004AF240) has two strings at the same offsets and the same bytes'),
'004b83b0':('D','CQuestManager::CQuestCard','??$_Destroy@VCQuestCard@CQuestManager@@@std@@YIXPAVCQuestCard@CQuestManager@@@Z','a quest card in place',QC,['stlport/fable_containers.h','engine/CCountedPointer.h','engine/CQuestManager.h'],'third of the chain ~T 0x004AF240, ??_G 0x004B7600; 0x004B82F0 beside it is _Construct of the same class'),
'004fad50':('d','CThingAICreatureInit','??1CThingAICreatureInit@@QAE@XZ','the overriding brain name, then the script name',SI,['engine/CThingAICreatureInit.h'],'directly after the constructor 0x004FACD0; CTCCreatureGenerator::CreateCreaturesUndead 0x0074AF50 calls it under this name'),
'00525df0':('d','CThingTypeInit','??1CThingTypeInit@@QAE@XZ','the definition class type, then the name of the CClassTypeInit base',SI,['engine/CThingTypeInit.h'],'the only class of Ego_r.pdb whose strings stand at exactly +0x0C and +0x14; 0x00525E60 beside it is size() of a vector of 0x18-byte elements'),
'00564890':('d','CTCHeroOnlineScoreboard::CClanMember','??1CClanMember@CTCHeroOnlineScoreboard@@QAE@XZ','the description, then the name',CM,['engine/CTCHeroOnlineScoreboard.h'],'chain ~T 0x00564890, ??_G 0x005658A0, std::_Destroy 0x00566550 of list<CClanMember> ClanMembers'),
'00566550':('D','CTCHeroOnlineScoreboard::CClanMember','??$_Destroy@VCClanMember@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanMember@CTCHeroOnlineScoreboard@@@Z','a clan member in place',CM,['engine/CTCHeroOnlineScoreboard.h'],'third of the chain ~T 0x00564890, ??_G 0x005658A0; 0x00566530 beside it is _Destroy<CClanInfo>'),
'00566530':('D','CTCHeroOnlineScoreboard::CClanInfo','??$_Destroy@VCClanInfo@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanInfo@CTCHeroOnlineScoreboard@@@Z','a clan record in place',CM,['engine/CTCHeroOnlineScoreboard.h'],'destroys a CCharString at +0x0C and CWideStrings at +0x08 and +0x00, the members of CClanInfo; beside _Destroy<CClanMember> 0x00566550'),
'006f8fc0':('d','CSymbolMap::CSymbolInfo','??1CSymbolInfo@CSymbolMap@@QAE@XZ','the entry name, then the group name','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CSYMBOLMAP\n',['engine/CSymbolMap.h'],'same unit as ~pair<CCharString,CSymbolInfo> 0x006FB460 and its std::_Destroy 0x006FB8D0'),
'00754b90':('d','CEnginePrimitiveAttachmentInfo','??1CEnginePrimitiveAttachmentInfo@@QAE@XZ','the child dummy name, then the parent dummy name',SI,['engine/CEnginePrimitiveAttachmentInfo.h'],'best evidence, not proven: the only class of Ego_r.pdb whose strings stand at exactly +0x04 and +0x0C; the row ends the CTCLook unit, which builds such objects'),
'007699e0':('D','ParticleAndEndPoints','??$_Destroy@UParticleAndEndPoints@@@std@@YIXPAUParticleAndEndPoints@@@Z','an element in place',SI,['engine/ParticleAndEndPoints.h'],'chain ??_G 0x007692D0, this, _Destroy of the range 0x0076AE90 of vector<ParticleAndEndPoints>'),
'00cb6000':('d','std::pair<CCharString, CScriptInfo>','??1?$pair@VCCharString@@VCScriptInfo@@@std@@QAE@XZ','the script name in the info, then the key',SI,['stlport/fable_containers.h','engine/CScriptInfo.h'],'between the copy constructor 0x00CB5F50 and the constructor 0x00CB6020 of the same pair'),
'00cb6400':('D','std::pair<CCharString, CScriptInfo>','??$_Destroy@U?$pair@VCCharString@@VCScriptInfo@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@@Z','a pair in place',SI,['engine/CScriptInfo.h'],'_Destroy of the pair whose destructor is 0x00CB6000 and deleting destructor 0x00CB6200'),
}
def main():
    import glob
    h='rebuild/include/engine/CAtmosCopyInfo.h'
    open(h,'w').write('''#ifndef FABLE_ENGINE_CATMOSCOPYINFO_H
#define FABLE_ENGINE_CATMOSCOPYINFO_H
// CAtmosCopyInfo (Ego_r.pdb, 12 bytes; element of list<CAtmosCopyInfo> CWorld::AtmosBanksWaitingToCopy). The destructor is the compiler's own
// (type records of Ego_r.pdb and FableWin.pdb).
#include "fable_string.h"
class CAtmosCopyInfo {
public:
    CWideString DVDFileName;                                 // +0x00
    CWideString HDFileName;                                  // +0x04
    long        EntryID;                                     // +0x08
};
FABLE_STATIC_ASSERT(sizeof(CAtmosCopyInfo) == 0x0c);
#endif // FABLE_ENGINE_CATMOSCOPYINFO_H
''')
    for a,(k,T,dec,what,df,inc,note) in R.items():
        f=[x for x in glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))]; assert len(f)==1,(a,f)
        A='0x'+a.upper(); short=T.split('::')[-1] if not T.startswith('std::') else 'pair'
        if k=='d':
            t='// %s::~%s() -- the compiler-generated destructor: destroys %s\n'%(T,short,what)
        else: t='// std::_Destroy<%s>(%s*) -- destroy %s (STLport stl/_construct.h)\n'%(T,T,what)
        t+='// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ %s; no vftable store.\n// Name: %s.\n'%(dec,A,note)
        t+='//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.\n'
        if k=='d': t+='// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.\n'
        t+=df+(D if k=='D' else '')
        ii=list(inc)
        if k=='D' and 'stlport/fable_containers.h' not in ii: ii.insert(0,'stlport/fable_containers.h')
        t+=''.join('#include "%s"\n'%i for i in ii)
        if k=='D': t+='\ntemplate void __fastcall std::_Destroy<%s >(%s*);\n'%(T,T)
        else:
            t+='namespace {\n// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row\'s leaf) as its COMDAT. Never called.\n'
            t+='typedef %s TDestroyed;\nvoid EmitDestructor_%s(TDestroyed* p)\n{\n    p->TDestroyed::~TDestroyed();\n}\n}\n'%(T,a)
        open(f[0],'w').write(t)
    print(' '.join(R))
if __name__=='__main__': main()
