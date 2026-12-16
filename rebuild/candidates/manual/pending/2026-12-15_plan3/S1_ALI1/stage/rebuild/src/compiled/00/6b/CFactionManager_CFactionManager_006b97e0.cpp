// CFactionManager::CFactionManager(const CWorld& world) -- one CFaction per FACTION definition keyed by its name's CRC, then each faction's allied / enemy relations from its definition's AlliedFactions / EnemyFactions name lists
// Loop form: FableWin 0x02442B40 shows its for-scope `xor ; je ; jmp` (`if(false){} else for`) on all four loops; the same form here.
// Leaf: ??0CFactionManager@@QAE@ABVCWorld@@@Z
// Name: FableWin.pdb 0x02442B40 ??0CFactionManager@@QAE@ABVCWorld@@@Z (one PDB set, used as proven); catalog label CWorld_InitFactions.
// Shape: VC7.1 decides per call site; retail calls GetDef 0x006B9D90 in loop 1 and expands it in loop 2, calls _M_upper_bound
//   0x004B9D50 in both relation loops, calls _M_lower_bound 0x004B9D00 in the allied loop and expands it in the enemy loop -- all from
//   plain inline bodies, FableWin's loop form and the release SetDynamicCast (CDEFPOINTER_SETDYNAMICCAST_REREAD: re-reads the source
//   pointee after the Release, the 0x00410890 recipe; it also gives the out-of-line GetDef copy retail's 108 bytes).
// Pick-any: FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N + STLP_DESTROY_AUX_NOINLINE_FASTCALL keep the uninit/destroy helpers out of line
//   as visible noinline __fastcall COMDATs (0x006B8DA0 / 0x006B8DE0 / 0x004AD9E0, landed owners) so _M_insert_overflow is retail's 240 bytes.
// Pick-any: debt (2026-11-21 rule): four copies the leaf does not reference differ from retail and are bound at HEAD by landed owners:
//   _Rb_global _M_increment 0x004292C0 / _M_decrement 0x004294E2, CCharString operator< 0x009E6530, less<CCharString>::operator() 0x0042AAB3.
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CFACTIONMANAGER_CTOR
#define FABLE_RETAIL_CFACTION_SETRELATIONS_INLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CFACTION_CTOR_NAME
#define FABLE_RETAIL_CDEFSTRING_GETCRC
#define FABLE_RETAIL_CDEFSTRINGTABLE_GETSTRINGCRC
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_NULLRETURN
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29                  // N3 S1_ALI1: the table under its PDB name ?CRC32TAB@@3QBKB (engine/CCRC.h opt-in; Ego_r / FableWin / Ego_d)
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CFactionDef.h"
#include "engine/CFaction.h"
#include "engine/CFactionManager.h"
#include "engine/CWorld.h"

CFactionManager::CFactionManager(const CWorld& world)
{
    const CGameDefinitionManager& definition_manager=world.PeekDefinitionManager();
    long number_of_factions=definition_manager.GetNoInstantiatedDefsOfType("FACTION");
    if(false){} else for(long c1=1;c1<number_of_factions;++c1){
        long global_index=definition_manager.GetGlobalIndexFromClassIndex("FACTION",c1);
        CDefPointer<const CFactionDef> pfaction_def;
        definition_manager.GetDef(global_index,&pfaction_def);
        CDefString name=pfaction_def->GetInstantiationName();
        Factions.Insert(name.GetCRC(),CCountedPointer<CFaction>(new CFaction(name)));
    }
    Factions.Update();
    if(false){} else for(long c1=1;c1<number_of_factions;++c1){
        long global_index=definition_manager.GetGlobalIndexFromClassIndex("FACTION",c1);
        CDefPointer<const CFactionDef> pfaction_def;
        definition_manager.GetDef(global_index,&pfaction_def);
        CCharString name=pfaction_def->GetInstantiationName();
        FABLE_RETAIL_ASSERT(Factions.Find(name.GetCRC())!=Factions.end());   // FableWin 0x024431E7..0x02443342
        CFaction& faction=*Factions.Find(name.GetCRC())->second;
        if(false){} else for(long c2=0;c2<pfaction_def->AlliedFactions.size();++c2){
            CVectorMap<unsigned long,CCountedPointer<CFaction> >::iterator allied_faction=Factions.Find(pfaction_def->AlliedFactions[c2].GetCRC());
            if(allied_faction!=Factions.end())faction.SetAsAlliedWithFaction(*allied_faction->second);
        }
        if(false){} else for(long c2=0;c2<pfaction_def->EnemyFactions.size();++c2){
            CVectorMap<unsigned long,CCountedPointer<CFaction> >::iterator enemy_faction=Factions.Find(pfaction_def->EnemyFactions[c2].GetCRC());
            if(enemy_faction!=Factions.end())faction.SetAsEnemyOfFaction(*enemy_faction->second);
        }
    }
}