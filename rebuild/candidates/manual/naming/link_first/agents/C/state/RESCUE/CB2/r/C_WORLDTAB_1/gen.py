import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K='C_WORLDTAB_1'; R=S+'lanes/CB2/r/%s/'%K; W=S+'wt_cb2_h/'
def head(a):
    f=[l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith(a+'.cpp')][0]
    return f,open(W+f).read()
w=lambda a,t: open(R+'e/%s.cpp'%a,'w').write(t)
D=lambda s: ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
B=D('CWORLD CWORLD_CTOR_PASS23 CWORLD_TYPED_MEMBERS CWORLD_TYPED_SAVE CWORLD_TYPED_REGIONLOAD CWORLD_ATMOSBANKLIST CWORLD_LOAD_ORIGINAL CWORLD_DEFINITION_REFERENCE_PASS23 CIDRAWWORLD_INLINE_DTOR DEF_CLASS_BASE CCHARSTRING SCOPED_PTR SCOPED_PTR_RESET STLP_LIST C3DVECTOR C3DVECTOR_PACKED CINTELLIGENTPOINTER CWORLDMAP CGAMETIMEMANAGER_FULL CGAMETIMEMANAGER_IMPLICIT_DTOR CENVIRONMENT CENVIRONMENT_VIRTUALS CNAVIGATORMANAGER CNAVIGATORMANAGER_VIRTUALS CCOMBATMANAGER CMESSAGEEVENT BASE_OBJECT CTHINGSEARCHTOOLS CTHINGSEARCHTOOLS_IMPLICIT_DTOR CAIGAMECAMERABASE CRIGHTHANDEDSET C2DVECTOR')
f,t0=head('004a6e30')
IN=[l for l in t0.splitlines() if l.startswith('#include "engine/')]; DE=[l.split('FABLE_RETAIL_')[1].split()[0] for l in t0.splitlines() if l.startswith('#define FABLE_RETAIL_')]
IN=[l for l in IN if 'engine/CWorld.h' not in l and 'NProgress' not in l]
B0=B; B+=D(' '.join(x for x in DE if '_%s\n'%x not in B))+D('CENGINEPERSISTENTPRIMITIVEBASE CCLASS CCLASSFACTORY CTHINGMANAGER CDEFSTRING CDEFSTRINGTABLE CDEFPOINTER STATICBLOCKS_TEXTURE_HELPERS CRESOURCELIST CMESHDATABANK_BASES SCRIPT_CONVERSATION_UPDATE_PASS31 CCOUNTEDPOINTER_RELEASEDATA CCOUNTEDPOINTER_CMESHDATABANK_RELEASEDATA_SIZE_BODY CMESHBANKMANAGER_MESHDATABANK_POINTER_DTOR_SIZE_BODY CCOUNTEDPOINTER_CMESHDATABANK_RESET_SIZE_BODY STLP_DESTROY_AUX_FASTCALL')
I='class CThing;\n#include "engine/CMeshBankManager.h"\n#include "engine/CEnginePrimitiveHandle.h"\n#include "engine/CIDrawWorld.h"\n#include "engine/CWorld.h"\n'+'\n'.join(IN)+'\n'+''.join('#include "engine/%s.h"\n'%x for x in 'CGameScriptInterface CThingManager CAtmosProcess CMeshDataBank CScriptInfoManager CMusicManager'.split())
t=head('004a67d0')[1]
b=t[t.index('CWorld::CWorld(const CWorldInit& init)\n'):]
b=b.replace('Component(init.Component)','Component(*init.Component)').replace('DefinitionManager(init.DefinitionManager)','DefinitionManager(*init.DefinitionManager)')
for x,y in (('HeroInformationScreenModeAfterTutorial','EPlayerMode'),('SaveGameLoadStatus','ESaveGameLoadStatus'),('RegionLoadStatus','ERegionLoadStatus'),('MostRecentSaveType','ESaveType'),('MostRecentSaveTypeBeforeManualSave','ESaveType'),('PlayerSpawnStatus','EPlayerSpawnStatus')):
    b,n=re.subn(r'\b%s\(0\)'%x,'%s((%s)0)'%(x,y),b); assert n==1,x
b=b.replace('AutoSaveCheckPointExists(false),','AutoSaveCheckPointExists(false), SaveGameMarkerPos(0.0f, 0.0f, 0.0f),')
c='// CWorld::CWorld(const CWorldInit& init) -- Retail: Fable.exe (TLC, VC7.1) function @ 0x004A67D0.\n// Leaf: ??0CWorld@@QAE@ABVCWorldInit@@@Z\n'
w('004a67d0',c+B+I+'#include "engine/CWorldInit.h"\n\ndouble __fastcall GFGetTime();                                // 0x009E1BC0\n\n'+b)
B2=B+D('NSCRIPT SCOPED_PTR_CHECKED_DELETE_FASTCALL_BODY CSYSTEMMANAGER_GETMESHBANKMANAGER CMESHBANKMANAGER_FLUSHUNUSEDBANKS CCOUNTEDPOINTER STLP_DESTROY_AUX_FASTCALL STLP_LIST_CLEAR_OUTOFLINE')
B2=''.join(dict.fromkeys(B2.splitlines(True)))
w('004a6ab0','// CWorld::~CWorld() -- Retail: Fable.exe (TLC, VC7.1) function @ 0x004A6AB0, 886 bytes.\n// Leaf: ??1CWorld@@UAE@XZ\n'+B2+I+'''
CWorld::~CWorld()
{
    PWorldMap.reset(0);
    PCurrentGameCamera = 0;
    PAnimationManager = 0;
    NUISystem::CManager::GetInstance()->SetMeshBank(CCountedPointer<CMeshDataBank>());
    PMainMeshBank.Reset(0);
    GFGetSystemManager()->GetMeshBankManager()->FlushUnusedBanks();
}
''')
B3=D('CWORLD CWORLD_TYPED_MEMBERS CIDRAWWORLD_INLINE_DTOR DEF_CLASS_BASE CCHARSTRING SCOPED_PTR CWORLDMAP')
def thin(a,p,leaf,title,why):
    f=head(p)[0].split('compiled/')[1]
    w(a,'// %s\n// Leaf: %s\n// %s\n#include "../src/compiled/%s"\n'%(title,leaf,why,f))
thin('0049c920','004a6ab0','??_GCIDrawWorld@@UAEPAXI@Z','CIDrawWorld::`scalar deleting destructor\'(unsigned int), slot 3 of the class table 0x01238B78 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x0049C920.','The compiler writes it beside the class table, which ~CWorld 0x004A6AB0 stores.')
thin('004ae8d0','004a6ab0','??_GCWorld@@UAEPAXI@Z','CWorld::`scalar deleting destructor\'(unsigned int), slot 0 of the class table 0x012390F0 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE8D0.','The compiler writes it beside the class table, which ~CWorld 0x004A6AB0 stores.')
thin('004ae8a0','004a6ab0','??_ECWorld@@W3AEPAXI@Z','CWorld::`vector deleting destructor\'(unsigned int) `adjustor{4}\', slot 3 of the class table 0x012390DC -- Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE8A0, 8 bytes.','The compiler writes it beside the class table, which ~CWorld 0x004A6AB0 stores; it jumps to 0x004AE8D0.')
B4=D('CWORLD CWORLD_TYPED_MEMBERS DEF_CLASS_BASE CCHARSTRING SCOPED_PTR CWORLDMAP CAFILE CENGINEPERSISTENTPRIMITIVEBASE')
w('0049e220','''// CWorld::LoadWorldFromFile(CAFile& file, long version), slot 2 of the class table 0x012390F0 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x0049E220.
// Leaf: ?LoadWorldFromFile@CWorld@@UAEXAAVCAFile@@J@Z
// The file position is put back after the world map has read its part; the two times are read and not used.
'''+B4+'''#include "engine/CIDrawWorld.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CAFile.h"

double __fastcall GFGetTime();   // 0x009E1BC0

void CWorld::LoadWorldFromFile(CAFile& file, long version)
{
    GFGetTime();
    long position = file.GetPosition();
    PWorldMap->LoadFromFile(file, version);
    file.SetPosition(position);
    PostLoadInit();
    GFGetTime();
}
''')
