import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_WORLDTAB_1/'
W=(sys.argv[1] if len(sys.argv)>1 else S+'wt_cb2_h')+'/rebuild/include/engine/'
t=open(W+'CIDrawWorld.h').read()
a='    virtual ~CIDrawWorld();                                                    // slot 3\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CIDRAWWORLD_INLINE_DTOR
    // Opt-in (class tables, 0x01238B78): written in both PDBs and expanded in ~CWorld (0x004A6AB0) and in 0x0049C920: empty and in the class.
    virtual ~CIDrawWorld() { }                                                 // slot 3 0x0049C920
#else
'''+a+'#endif\n')
open(R+'inc/engine/CIDrawWorld.h','w').write(t)
t=open(W+'CWorld.h').read()
a='    unsigned char               AtmosBanksWaitingToCopy[0x4]; // +0x174 list<CAtmosCopyInfo,std::allocator<CAtmosCopyInfo>_>\n    EPlayerSpawnStatus          PlayerSpawnStatus;           // +0x178 (chunk 734: typed)\n'
assert t.count(a)==1,t.count(a)
l=a.split('\n')
t=t.replace(a,'#ifdef FABLE_RETAIL_CWORLD_ATMOSBANKLIST\n    std::list<CAtmosCopyInfo>   AtmosBanksWaitingToCopy;     // +0x174, typed as in Ego_r.pdb (rows 0x004A67D0, 0x004A6AB0)\n#else\n'+l[0]+'\n#endif\n'+l[1]+'\n')
a='#include "engine/CTestQuest.h"                               // chunk 734: ActiveTestQuests\n'; assert t.count(a)==1
t=t.replace(a,a+'#ifdef FABLE_RETAIL_CWORLD_ATMOSBANKLIST\n#include "engine/CAtmosCopyInfo.h"\n#endif\n')
open(R+'inc/engine/CWorld.h','w').write(t)
t=open(W+'CMeshBankManager.h').read()
a='''#else
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
#endif
'''; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CMESHBANKMANAGER_FLUSHUNUSEDBANKS
    // Opt-in (row 0x004A6AB0): ?FlushUnusedBanks@CMeshBankManager@@QAEXXZ in the PDBs. Declaration only.
    void FlushUnusedBanks();                                 // 0x00A09E70
#endif
''')
open(R+'inc/engine/CMeshBankManager.h','w').write(t)
t=open(W+'CSystemManager.h').read()
a='#ifdef FABLE_RETAIL_CSYSTEMMANAGER_FORCEMUSICPLAY\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CSYSTEMMANAGER_GETMESHBANKMANAGER
 // Opt-in (row 0x004A6AB0): ?GetMeshBankManager@CSystemManager@@QAEPAVCMeshBankManager@@XZ in Ego_r.pdb and FableWin.pdb, inline in Fable.exe.
 CMeshBankManager* GetMeshBankManager(){return PMeshBankManager.Get();}
#endif
'''+a)
open(R+'inc/engine/CSystemManager.h','w').write(t)
W2=W.replace('/engine/','/boost/')
t=open(W2+'scoped_ptr.h').read()
a='template<class T> inline void checked_delete(T* x) { typedef char type_must_be_complete[sizeof(T)]; delete x; }\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_SCOPED_PTR_CHECKED_DELETE_FASTCALL_BODY
// Opt-in (row 0x004A6AB0 CWorld::~CWorld): the same function in a /Gr file (FableWin.pdb ??$checked_delete@...@boost@@YIXPAV...@Z; 0x004AE810,
// 0x004AE080, 0x004ADD30).
template<class T> inline void __fastcall checked_delete(T* x) { typedef char type_must_be_complete[sizeof(T)]; delete x; }
#else
'''+a+'#endif\n')
open(R+'inc/boost/scoped_ptr.h','w').write(t)
t=open(R+'inc/engine/CMeshBankManager.h').read()
a='#endif // FABLE_ENGINE_CMESHBANKMANAGER_H'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CMESHBANKMANAGER_MESHDATABANK_POINTER_DTOR_SIZE_BODY
// Opt-in (rows 0x004A67D0, 0x004A6AB0): ??1?$CCountedPointer@VCMeshDataBank@@@@QAE@XZ = 0x00429BF9 (`jmp 0x0042918C`), the text of the class
// template with FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, for size as the function's own row. Include this header before a use of the pointer.
#include "engine/CCountedPointer.h"
class CMeshDataBank;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline CCountedPointer<CMeshDataBank>::~CCountedPointer() { ReleaseData(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
'''+a)
open(R+'inc/engine/CMeshBankManager.h','w').write(t)
