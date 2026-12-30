"""ownhdr.py: the kit's new header switches, laid on HEAD's text -> t/own (then hdrmin.py w/C_ONE_04 t/own). H(header with its folder, anchor text of one line, block, after=True, n=which, count=)"""
import os,shutil
W=os.environ['W']+'/rebuild/include/'; O='t/own/rebuild/include/'; shutil.rmtree('t/own',ignore_errors=True)
def H(h,anchor,block,after=True,n=0,count=1):
    p=O+h if os.path.exists(O+h) else W+h; t=open(p,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    L=t.split(nl); I=[i for i,l in enumerate(L) if anchor in l]; assert len(I)==count,(h,anchor,I); i=I[n]+(1 if after else 0)
    L[i:i]=block.strip('\n').split('\n'); os.makedirs(os.path.dirname(O+h),exist_ok=True); open(O+h,'w',encoding='latin1',newline='').write(nl.join(L))
H('engine/CBankFileAsync.h','    CCountedPointer<CThreadedFile> ThreadedFile;','''
#ifdef FABLE_RETAIL_CBANKFILEASYNC_POOLALLOCFLAGS_ONE
    static unsigned long PoolAllocFlags;                                 // opt-in (row 0x009D52D0): 0x013CA868, private in both PDBs. Declaration only.
#endif
''',after=False)
H('engine/CLandscapeBackgroundTreeNode.h','#ifdef FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_ISATFULLDETAIL','''
#ifdef FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_INVALIDATEEDGE_ONE
    void InvalidateEdge(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE side);                          // opt-in (row 0x00BF67F0): 0x00BF67F0. Declaration only.
#endif
''',after=False)
H('libpk/CStreamBuffer.h','    void* GetPoolData(CSoundEventManager* manager);','''
#ifdef FABLE_RETAIL_CSTREAMBUFFER_COVERS_ONE
    bool Covers(long users);                     // opt-in (row 0x00C26280): the name that the caller 0x00C22080 binds (descriptive). Declaration only.
#endif
''')
H('libpk/CLoadMessageList.h','struct CLoadMessage {','''
#ifdef FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
extern long g_nextMessageSerial;                            // opt-in (row 0x00C30840): 0x0143BB44, the serial number of the next message
#endif
''',after=False)
H('libpk/CLoadMessageList.h','struct CLoadMessage {','''
#ifdef FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
    CLoadMessage(bool error) : Error(error) { Sequence = g_nextMessageSerial++; }   // opt-in (row 0x00C30840): expanded there
#endif
''')
H('libpk/CAmbientSource.h','    float GetVolume(); ','''
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_UPDATE_ONE
    void Update();                                      // opt-in (row 0x00C37970): 0x00C47300. Declaration only.
#endif
''')
H('libpk/CAmbientTrigger.h','    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62440','''
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_CTOR_ONE
    CAmbientTrigger(unsigned long soundId);                 // opt-in (row 0x00C62320): 0x00C62320. Declaration only.
#endif
''',after=False)
H('engine/CCodaSource.h','int Play(bool bLooping);','''
#ifdef FABLE_RETAIL_CCODASOURCE_SETPLAYCURSOR_ONE
    void SetPlayCursor(unsigned int cbPlayCursor);                       // opt-in (row 0x00C438F0): SDK 2.10 name, 0x00C438F0. Declaration only.
#endif
''')
H('engine/CSalOpenALReverb.h',' int* m_pMixBuffer;','''
#ifdef FABLE_RETAIL_CSALBASEREVERB_CLEAR_ONE
public:
 // Opt-in (row 0x00C3E760): expanded there; descriptive name. The mix buffer is one frame of 128 samples.
 void Clear() { m_bInputValid = false; memset(m_pMixBuffer, 0, 0x80 * sizeof(int)); }
#endif
''')
H('engine/CLandscapeBackgroundPatch.h','enum LANDSCAPE_EDGE_STRIP_SIDE { };','''
#ifdef FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE
enum LANDSCAPE_EDGE_STRIP_SIDE {                          // opt-in (row 0x00BF67F0): the enumerators and values of the type record in Ego_r.pdb, Ego_d.pdb and FableWin.pdb
    LANDSCAPE_EDGE_STRIP_SIDE_START = 0,
    LANDSCAPE_EDGE_STRIP_SIDE_LEFT = 0,
    LANDSCAPE_EDGE_STRIP_SIDE_RIGHT = 1,
    LANDSCAPE_EDGE_STRIP_SIDE_TOP = 2,
    LANDSCAPE_EDGE_STRIP_SIDE_BOTTOM = 3,
    LANDSCAPE_EDGE_STRIP_SIDE_COUNT = 4
};
#endif
#ifndef FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE
''',after=False)
H('engine/CLandscapeBackgroundPatch.h','enum LANDSCAPE_EDGE_STRIP_SIDE { };','''
#endif
''')
H('libpk/PKCTRRedblackTree.h','virtual void* Allocate();  ','''
#ifdef FABLE_RETAIL_PKCTRALLOCATOR_FREEANDCLEAR_ONE
    void FreeAndClear(PKCTRRedblackNode** node);               // opt-in (row 0x00C19610): 0x00C19610, frees the node and clears the caller's pointer. Declaration only.
#endif
''')
H('stlport/fable_list_base_decl.h','~_List_base();','''
#ifdef FABLE_RETAIL_STLP_LIST_BASE_DECL_CLEAR_ONE
    void clear();                                      // opt-in (rows 0x00CDB530, 0x00CDB730): 0x00CD4DF0 for CScriptThing. Declaration only.
#endif
''')
H('engine/NScript_CV_FishingCompetitionScript.h','bool BountyHuntActive,OrganiserRanAway','''
#ifdef FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CBOUNTYHUNTACTIVATIONCHECKER_ONE
 class CBountyHuntActivationChecker;   // opt-in (row 0x00E7FB80): only the name; the row defines the entity script
#endif
''',after=False)
H('libpk/CGridCursor.h','struct CGridCursorWorld {','''
#ifdef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
#include "libpk/CResourceLists.h"          // opt-in (row 0x00C2A340): CResourceKeyIndex, the map at +68
#endif
''',after=False)
H('libpk/CGridCursor.h','    unsigned char Unrecovered04[0xc8];','''
#endif
''')
H('libpk/CGridCursor.h','    unsigned char Unrecovered04[0xc8];','''
#ifdef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
    unsigned char Unrecovered04[0x64];
    CResourceKeyIndex ByHandle;             // +68, as CResourceRegistry has it: searched with the handle that the provider gives
    unsigned char Unrecovered98[0x34];
#endif
#ifndef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
''',after=False)
H('engine/CQ_HeroSoulsNostroScript.h','#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_SUMMONERTOKILL','''
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_ENTITIES_ONE
    // Opt-in (row 0x00D87CB0): the five entity classes that Main binds, declared only; the row defines them. Names from Ego_r.pdb and FableWin.pdb.
    class CSummonerToKill;                                               // Alloc 0x00D88420
    class CGuardNearGraveyardPath;                                       // Alloc 0x00D885E0
    class CUndeadSoldier;                                                // Alloc 0x00D88EC0
    class CNostro;                                                       // Alloc 0x00D892A0
    class CSUMMONED_CREATURE;                                            // Alloc 0x00D890A0
#endif
''',after=False)
