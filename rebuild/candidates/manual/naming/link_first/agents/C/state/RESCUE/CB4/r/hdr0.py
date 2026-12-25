# header edits of C_R3HDR_0: add-only, off by default; text from origin/FullDecomp-C; output in/C_R3HDR_0/hdr and q/engine (overlay of q.py)
import subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; G=S+'/wt_cb4_t'
def ed(h,*ins):
    t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd=G,capture_output=True,check=True).stdout.decode()
    for a,new,n in ins:                      # insert after the line that starts with a (n-th hit)
        ls=t.split('\n'); hit=[i for i,l in enumerate(ls) if l.startswith(a)]; assert len(hit)>n and (n>0 or len(hit)==1),(h,a,len(hit)); ls.insert(hit[n]+1,new.rstrip('\n')); t='\n'.join(ls)
    for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'): open(d+h,'w').write(t)
def sw(m,c,*l): return '#ifdef FABLE_RETAIL_'+m+'\n'+'\n'.join('    // '+x for x in c)+'\n'+'\n'.join('    '+x for x in l)+'\n#endif'
ed('CTCTavernGame.h',('    long GetBanter() const;',sw('CTCTAVERNGAME_DESTROYGAMEPIECE',['Opt-in (rows 0x005E9A60, 0x007D4DE0, 0x007D5F60, 0x007D8E20, 0x008F20F0): Ego_r.pdb 0x00647490 / FableWin.pdb 0x022D1A60','?DestroyGamePiece@CTCTavernGame@@QAEXPAVCThingObject@@@Z. Declaration only.'],'void DestroyGamePiece(CThingObject* piece);                          // 0x005E9A60'),0))
ed('CThingBodyReorienter.h',('    void ReorientBodyYZForSlopes();',sw('CTHINGBODYREORIENTER_CTOR',['Opt-in (rows 0x00863750, 0x00663490): Ego_r.pdb 0x00832B70 / FableWin.pdb 0x02833FF0 ??0CThingBodyReorienter@@QAE@AAVCThing@@@Z. Declaration only.'],'CThingBodyReorienter(CThing& body);                                 // 0x00863750'),0),('    void ReorientBodyYZForSlopes();',sw('CTHINGBODYREORIENTER_STILLCHECKING',['Opt-in (rows 0x00863260, 0x006622D0, 0x00836260): Ego_r.pdb 0x00832040 / 0x00832050 and FableWin.pdb, public. Declarations only.'],'bool IsUpdateNeeded() const;                                        // 0x00863250','void SetStillCheckingForReorientationAngle(bool checking);          // 0x00863260'),0))
ed('CBankFileAsync.h',('    CCountedPointer<CLoadingMemoryFailureHandler> MemoryFailureHandler;',sw('CBANKFILEASYNC_POOLALLOCFLAGS',['Opt-in (row 0x009D52D0 CBankFileAsyncData::SetupBuffer): Ego_d.pdb ?PoolAllocFlags@CBankFileAsync@@0KA, private. No layout change.'],'friend class CBankFileAsyncData;','static unsigned long PoolAllocFlags;                                 // 0x013CA868'),0))
ed('CCombatManager.h',(' void DeregisterCombatant(CThingCreatureBase&);',sw('CCOMBATMANAGER_UPDATECURRENTACTION',['Opt-in (row 0x006E8400; caller 0x006EABB0). Descriptive name: it is in no PDB. Declaration only.'],'void UpdateCurrentAction(CThingCreatureBase* creature);              // 0x006E8400'),0))
ed('CTCCombat.h',(' bool IsAbleToBeKnockedDown() const;',sw('CTCCOMBAT_SETBLOCKPERCENTAGECHANCE',['Opt-in (row 0x0089AFF0): Ego_r.pdb 0x0074B7A0 ?SetBlockPercentageChance@CTCCombat@@QAEXMW4EWeaponClass@@@Z. The includer','defines or includes EWeaponClass first. Declaration only.'],'void SetBlockPercentageChance(float percentage, EWeaponClass weapon_class);   // 0x00734210'),0))
ed('CTCCreatureModeManager.h',('        long FramesBeforeRemovingSelf;bool Active;','#ifdef FABLE_RETAIL_CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS\n        // Opt-in (row 0x00862780), this view only: Ego_r.pdb 0x00751100 / 0x00751170 and FableWin.pdb, protected, out of line. Needs\n        // engine/NCreatureMode.h (EMode) first. Declarations only.\n        long GetNoFramesBeforePlayingIdleAnims(NCreatureMode::EMode mode);   // 0x0073A760\n        long GetNoFramesBeforePlayingWaveAnims(NCreatureMode::EMode mode);   // 0x0073A7D0\n#endif',1))
# to CB2: ed('CTCInventoryMap.h',(' CCountedPointer<std::vector<unsigned __int64> > SerialisedTeleporterUIDs;',sw('CTCINVENTORYMAP_FINDFORACTIVEREGION_DECLS',['Opt-in (row 0x005FE830): Ego_r.pdb / FableWin.pdb, all private. Declarations only.'],'void FindMarkerPositionsForActiveRegion();                           // 0x005FE830','void FindQuestsForActiveRegion();                                    // 0x005FD0F0','#ifndef FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTSFORACTIVEREGION','void FindTeleportsForActiveRegion();                                 // 0x005FD1D0','#endif').replace('    #','#'),0))
ed('NAnimationEvents_CManager.h',('    void GetExtraEvents(unsigned long, Events&) const;' if 0 else '    const CMeshDataBank* MeshDataBank;',sw('NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS',['Opt-in (rows 0x006F9720 AnimHasEvent, 0x006F9790 GetEventTimeInSeconds): both PDBs, private. Declarations only.'],'bool AnimHasExtraEvent(unsigned long animation, const CCharString& event) const;      // 0x006F9640','bool AnimHasEmbeddedEvent(unsigned long animation, const CCharString& event) const;   // 0x006F90D0','float GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const;  // 0x006F9130','float GetExtraEventTime(unsigned long animation, const CCharString& event) const;     // 0x006F96C0'),0))
ed('NThingShot_CTCShotDefinitionBase.h',('class CTCShotDefinitionBase : public CTCBase {','#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN\npublic:\n'+sw('X',['Opt-in (row 0x007BED30): Ego_r.pdb 0x007BDC00 / FableWin.pdb 0x026FB9C0 ?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z. Declaration only.'],'void SetKnockDown(bool);                                            // 0x007BED30').split('\n',1)[1],0))
R=['Opt-in (rows 0x00BDD930, 0x00BDDA80): FableWin.pdb / Ego_r.pdb. Declaration only.']
ed('CLocalDetailCacheMap.h',('    virtual ~CObjectCacheGroupCollection();',sw('CLOCALDETAILCACHEMAP_RENDERUPDATE',R,'void RenderUpdate(const CEngineCamera&, float, float, unsigned long, float);   // 0x00BDD930'),0),('    virtual ~CObjectTypeCollection();',sw('CLOCALDETAILCACHEMAP_RENDERUPDATE',R,'void RenderUpdate(const CEngineCamera&, float, float, unsigned long, float);   // 0x00BDD860'),0),('class CEngineStaticMapFileBlockManager;','#ifdef FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE\nclass CEngineCamera;\n#endif',0))
# engine/CMap.h, engine/CWorldMap.h: the text of ED1 SIG_2 as it stands (ruling of main)
def hx(p,*prs):
    h=p.split('/')[-1]; t=subprocess.run(['git','show','origin/FullDecomp-C:'+p],cwd=G,capture_output=True,check=True).stdout.decode()
    for o,n in prs: assert t.count(o)==1,(p,o[:50],t.count(o)); t=t.replace(o,n)
    for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'): open(d+h,'w').write(t)
import ast
T=ast.parse(open(L+'r/hdr0_ed1.txt').read())
for x in T.body:
    a=[ast.literal_eval(y) for y in x.value.args]; assert x.value.func.id=='hx'; hx(*a)
# NPlayerGui_CStatBar.h: block of reader R3; CGPUScratchBufferTextureManager.h: CResourcePage; CPSCSplineBase.h: the two nested classes in the NO_CONTAINERS view
import shutil
def pt(h,patch):
    t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd=G,capture_output=True,check=True).stdout
    w=L+'r/hdrtmp/rebuild/include/engine/'; shutil.rmtree(L+'r/hdrtmp',ignore_errors=True); os.makedirs(w); open(w+h,'wb').write(t)
    subprocess.run(['patch','-p1','-s','-i',patch],cwd=L+'r/hdrtmp',check=True)
    for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'): shutil.copy(w+h,d+h)
pt('NPlayerGui_CStatBar.h',S+'/r2/R3/blocks/NPlayerGui_CStatBar.h.patch')
ed('CGPUScratchBufferTextureManager.h',('    struct CResourcePage;','#ifdef FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEPAGE\n    // Opt-in (row 0x00F38410, std::_Construct of the page): the Ego_r.pdb members; retail size 0x1C (12-byte CArray).\npublic:\n    struct CResourcePage {\n        long ScratchPool;                        // +0x00\n        CArray<long> ResourceList;               // +0x04\n        unsigned char* NextFreeBufferAddress;    // +0x10\n        long FreeSpaceSize;                      // +0x14\n        bool EnableAutoRestore;                  // +0x18\n    };\nprivate:\n#else',0))
h='CGPUScratchBufferTextureManager.h'
for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'):
    t=open(d+h).read(); t=t.replace('private:\n#else\n    struct CScratchPool;','private:\n#else\n    struct CResourcePage;\n#endif\n    struct CScratchPool;'); 
    i=t.index('#ifdef FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEPAGE'); assert t[:i].endswith('    struct CResourcePage;\n'); t=t[:i-len('    struct CResourcePage;\n')]+t[i:]; open(d+h,'w').write(t)
ed('CPSCSplineBase.h',(' unsigned char Spline[0x14];','',0))
for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'):
    p=d+'CPSCSplineBase.h'; t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/CPSCSplineBase.h'],cwd=G,capture_output=True,check=True).stdout.decode()
    a=' class CSplineRandomOffsetData;\n class CSplinePosParamData;\n float SplineAnimSpeed;'; assert t.count(a)==1
    t=t.replace(a,'''#ifdef FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS_NESTED
 // Opt-in (rows 0x00B20B60 Copy, 0x00B20B10 WriteBinary): the two nested classes of the typed view with the same offsets, the splines opaque.
 // The includer brings engine/CArray.h and engine/C3DVector.h; these rows' objects use the containers.
 class CSplineRandomOffsetData {
 public:
  void Copy(const CSplineRandomOffsetData& other);               // 0x00B20B60
 private:
  const class CCardinalSpline& InitialSpline;                    // +0x00
  unsigned char ThisSpline[0x14], PreviousSpline[0x14];          // +0x04, +0x18 CCardinalSpline
  bool OffsetOnlyAtStartup, ResetEachFrame;                      // +0x2c, +0x2d
  CArray<C3DVector> SplinePosOffsetLimits, SplinePosOffsetSpeed; // +0x30, +0x3c
 };
 class CSplinePosParamData {
 public:
  void WriteBinary(CDataOutputStream& stream) const;             // 0x00B20B10
 private:
  const CParticleSystem* PParentParticleSystem;                  // +0x00
  const class CCardinalSpline& Spline;                           // +0x04
  bool MaintainSplineShape;                                      // +0x08
  CArray<unsigned long> SplinePosParam;                          // +0x0c
 };
#else
 class CSplineRandomOffsetData;
 class CSplinePosParamData;
#endif
 float SplineAnimSpeed;'''); open(p,'w').write(t)
# CConsole.h
def rp(h,*prs):
    t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd=G,capture_output=True,check=True).stdout.decode()
    for o,n in prs: assert t.count(o)==1,(h,o[:60],t.count(o)); t=t.replace(o,n)
    for d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'): open(d+h,'w').write(t)
rp('CConsole.h',('class CFontBank;\n\n','''#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
// (opt-in below: RegisteredConsoleInputs as the Ego_r.pdb map<CCharString,CCountedPointer<CConsoleInputBase> >)
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CConsoleInputBase;
#endif
#ifdef FABLE_RETAIL_CCONSOLE_LISTCONTAININGSTRING
#include "stlport/fable_containers.h"
#include "engine/CGenericVar.h"
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HISTORYLISTS
// (opt-in below: the history members as the Ego_r.pdb list<CConsoleCommandLine> and its iterators)
#include "stlport/fable_containers.h"
#endif
class CFontBank;

'''),
('    unsigned char RegisteredConsoleInputs[0xC]; // +0x40 TInputsMap\n    unsigned char CommandLineHistory[4];        // +0x4C STLport list\n    void* VisibleHistoryStart;       // +0x50 STLport list iterator\n    void* VisibleHistoryFinish;      // +0x54 STLport list iterator\n',
'''#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
    // Opt-in (rows 0x009EB220 / 0x009EB2C0): the type of Ego_r.pdb, retail STLport map, 12 bytes at the same offset. No layout change.
    std::map<CCharString, CCountedPointer<CConsoleInputBase> > RegisteredConsoleInputs;   // +0x40 TInputsMap
#else
    unsigned char RegisteredConsoleInputs[0xC]; // +0x40 TInputsMap
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HISTORYLISTS
    // Opt-in (row 0x009EAC80): the types of Ego_r.pdb, retail STLport list and iterators, 4 bytes each at the same offsets. No layout change.
    std::list<CConsoleCommandLine> CommandLineHistory;                // +0x4C
    std::list<CConsoleCommandLine>::iterator VisibleHistoryStart;     // +0x50
    std::list<CConsoleCommandLine>::iterator VisibleHistoryFinish;    // +0x54
#else
    unsigned char CommandLineHistory[4];        // +0x4C STLport list
    void* VisibleHistoryStart;       // +0x50 STLport list iterator
    void* VisibleHistoryFinish;      // +0x54 STLport list iterator
#endif
'''),
('#ifdef FABLE_RETAIL_CCONSOLE_HP7_DECLS','''#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
    // (same opt-in) Ego_r.pdb and FableWin.pdb, both private. Declarations only.
private:
    CConsoleInputBase* GetRegisteredConsoleInput(const CCharString& name);                            // 0x009EB220
    void SetHelpBarString();                                                                          // 0x009EB2C0
    void AddCommandLineToHistory(const CConsoleCommandLine& line);                                    // 0x009EAF80
public:
    void SendMessageToUser(const CCharString& message);                                               // 0x009EB260, public
#endif
#ifdef FABLE_RETAIL_CCONSOLE_LISTCONTAININGSTRING
    // Opt-in (row 0x009EB590, with FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS): Ego_r.pdb 0x00B3EC20 + FableWin.pdb 0x030B0370
    // ?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z. Declaration only.
    static void FABLE_FASTCALL ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&);   // 0x009EB590
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HISTORYLISTS
    // (same opt-in) Ego_r.pdb 0x00B3DD70 and FableWin.pdb 0x030AE2A0 ?ScrollToHistoryBeginning@CConsole@@AAEXXZ. Declaration only.
private:
    void ScrollToHistoryBeginning();                                                                  // 0x009EAC80
public:
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HP7_DECLS'''))
rp('CConsoleCommandLine.h',('    long CursorPosition;\n#ifdef','''    long CursorPosition;
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
    // Opt-in (row 0x009EB2C0 CConsole::SetHelpBarString): Ego_r.pdb 0x00B3D7A0 + FableWin.pdb 0x030AA520 ?GetString@CConsoleCommandLine@@ABE?AVCCharString@@XZ
    // (private; CConsole is the caller, so a friend), inline in retail (the copy at 0x009EB2CA). Body only, no layout change.
    friend class CConsole;
    CCharString GetString() const { return CurrentEntry; }
#endif
#ifdef'''),('FABLE_STATIC_ASSERT_AT(16, sizeof(CConsoleCommandLine)==0x10);\n','''FABLE_STATIC_ASSERT_AT(16, sizeof(CConsoleCommandLine)==0x10);
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
// Opt-in, with FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD (row 0x009EEA10): the body, which retail
// expands in CConsole::SendMessageToUser 0x009EB260. The base is left to CBaseClass() 0x0099A2D0.
inline CConsoleCommandLine::CConsoleCommandLine(const CCharString& entry) : CurrentEntry(entry), UserEntry(false), CursorPosition(entry.GetLength()) { }
#endif
'''))

rp('CConsoleCommandBase.h',("""    const CCharString& GetName() const { return Name; }                  // FableWin ?GetName@CConsoleInputBase@@IBEABVCCharString@@XZ
""","""    const CCharString& GetName() const { return Name; }                  // FableWin ?GetName@CConsoleInputBase@@IBEABVCCharString@@XZ
#ifdef FABLE_RETAIL_CCONSOLE_LISTCONTAININGSTRING
    // Opt-in (row 0x009EB590, a static member of CConsole): it reads the name through this protected accessor. That CConsole is a friend is a
    // guess from that use; no PDB records friends. No layout change.
    friend class CConsole;
#endif
"""))
# CLocalDetailCacheMap.h, second part (row 0x00BDDD70): Render, CQuadTreeElement::RenderUpdate and the inline NeedsRenderUpdate
_p=L+'in/C_R3HDR_0/hdr/CLocalDetailCacheMap.h'; _t=open(_p,encoding='utf-8',errors='surrogateescape',newline='').read()
_nl='\r\n' if '\r\n' in _t else '\n'; _SW='#ifdef FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE\n'
_a='class CLocalDetailCacheMap {\npublic:\n'.replace('\n',_nl); assert _t.count(_a)==1
_t=_t.replace(_a,_a+(_SW+'    // Opt-in (row 0x00BDDD70): Ego_r.pdb / FableWin.pdb ?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z. Declaration only.\n    void Render(const CEngineCamera&, float);                            // 0x00BDDD70\n#endif\n').replace('\n',_nl))
_b='        virtual ~CQuadTreeElement();\n'.replace('\n',_nl); _j=_t.index(_b,_t.index('    class CQuadTreeElement : public CMovableResource {'))+len(_b)
_t=_t[:_j]+(_SW+'        // Opt-in (row 0x00BDDD70): RenderUpdate of both PDBs, declaration only; NeedsRenderUpdate (FableWin.pdb 0x02E3B440) is inline in\n        // retail (`test byte ptr [ecx+54h],2`).\n        void RenderUpdate(float, const CEngineCamera&, unsigned long);   // 0x00BDDA80\n        bool NeedsRenderUpdate() { return RenderUpdateNeeded; }\n#endif\n').replace('\n',_nl)+_t[_j:]
for _d in (L+'in/C_R3HDR_0/hdr/',L+'q/engine/'): open(_d+'CLocalDetailCacheMap.h','w',encoding='utf-8',errors='surrogateescape',newline='').write(_t)
