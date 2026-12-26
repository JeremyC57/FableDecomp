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
