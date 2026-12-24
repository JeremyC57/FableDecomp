"""gd8.py : GetDef kit, part 8 (view4): the strong and stand-in copies of GetDef<CThingBaseDef> (0042af3c)"""
import os,re,glob,subprocess
W=os.environ['W']; L=os.environ['L']; V=L+'/view4/draft/'; os.chdir(W)
def head(a): return subprocess.check_output(['git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]],text=True)
def cut(s,a,b,incl=False):
    i=s.index(a); j=s.index(b,i)+(len(b) if incl else 0); return s[:i]+s[j:]
D='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
'''
G='''#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // the pick-any copy = the home 0x0042AF3C
'''
I='''#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
'''
SZ='''// The shared size bodies end with optimize("", on): the row's size setting again.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
'''
def w(a,s): open(V+a+'.cpp','w').write(s)
# 0071da70: on the shared headers already, only the stand-in goes
s=head('0071da70'); s=cut(s,'// GetDef<CThingBaseDef> (0x0042AF3C) keeps its stand-in body','static inline bool TattoosOverlap')
s=s.replace('#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD\n',G,1); w('0071da70',s)
# 008ed1f0
s=head('008ed1f0'); s=cut(s,'struct CDefPointeeBase {','class CThing { public:'); s=s.replace('#define FABLE_RETAIL_CCHARSTRING\n',D+'#define FABLE_RETAIL_CTHINGBASEDEF\n'+G,1).replace('#include "fable_string.h"\n',I,1)
s=cut(s,'    FABLE_FORCEINLINE CDefPointeeBase* GetItemDef','    void InsertItem(')
s=s.replace('        CDefHolder<const CThingBaseDef> def(GetItemDef(defIndex));\n        if (def->PersistsGameState())','        CDefPointer<const CThingBaseDef> def;\n        GetDefinitionManager().GetDef(defIndex, &def);\n        if (def->GameStatePersisted)'); w('008ed1f0',s)
# 00811470 / 008115a0
for a,N in ('00811470','StatsDefOfUnconsciousThing'),('008115a0','StatsDefOfKilledThing'):
    s=head(a); s=cut(s,'class CCharString { public:','namespace NHeroStatModifierEvent {')
    s=s.replace('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n','#include "engine/ETCInterfaceType.h"\n')
    k='#include "fable_compiler.h"\n'; s=s.replace(k,D+'#define FABLE_RETAIL_CCREATUREDEF_TRANSFER\n#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24\n#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26   // the pick-any copy = the home 0x00485815\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY   // homes 0x00485015, 0x004854AF, 0x00485657\n'+G+k+I+'#include "engine/CCreatureDef.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n',1)
    s=s.replace('(long value) : m_value(value) {}','(const CCreatureStatsDef* stats) : %s(stats) {}'%N).replace('    long m_value;\n','    const CCreatureStatsDef* %s;   // Ego_r.pdb\n'%N).replace('event(creatureDef->m_value40)','event(creatureDef->PStats.Get())'); w(a,s)

# 005d66ba
s=head('005d66ba'); s=cut(s,'#pragma optimize("y", off)\n','class CThing { public:')
s=s.replace('class CThing { public:',SZ+'class CThing { public:',1); k='#define FABLE_RETAIL_STLP_TREE_MFIND_DECL\n'
C='#define FABLE_RETAIL_CCREATUREDEF_TRANSFER\n#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24\n#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26   // the pick-any copy = the home 0x00485815\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY   // homes 0x00485015, 0x004854AF, 0x00485657\n'
s=s.replace(k,D+C+G+k,1).replace('#include "stlport/fable_map.h"\n','#include "stlport/fable_map.h"\n'+I+'#include "engine/CCreatureDef.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n',1)
i=s.index('    CDefPointer<const CThingBaseDef> def;\n'); s=s[:i]+"""    CDefPointer<const CThingBaseDef> def;
    CGameDefinitionManager::Get().GetDef(creature->DefIndex, &def);
    CDefPointer<const CCreatureDef> creature_def;
    def->GetSubDef(&creature_def);
    const unsigned long& creature_group = creature_def->CreatureGroup;
    std::map<unsigned long, long>::iterator it = CreaturesKilled.find(creature_group);
    if (it == CreaturesKilled.end())
        CreaturesKilled[creature_group] = 1;
    else
        ++it->second;
}
"""; w('005d66ba',s)
# 007cbdc0
s=head('007cbdc0'); s=cut(s,'void ReleaseDef_s7(void* def);','class CThing {\n')
s=s.replace('class CThing {\n',D+'#define FABLE_RETAIL_CGOLDDEF\n#define FABLE_RETAIL_CGOLDDEF_TYPENAME_INLINE\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE\n'+G+I+'#include "engine/CGoldDef.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n\nclass CThing {\n',1)
i=s.index('long CTCGold::GetGold() const\n'); s=s[:i]+"""long CTCGold::GetGold() const
{
    if (Gold == 0) {
        CDefPointer<const CThingBaseDef> thing_def;
        const CThing* thing = ParentThing;
        if (GetDefinitionManager().GetDef(thing->DefGlobalIndex, &thing_def)) {
            CDefPointer<const CGoldDef> gold_def;
            if (thing_def->GetSubDef(&gold_def))
                return gold_def->Gold;
        }
    }
    return Gold;
}
"""; w('007cbdc0',s)
# 00659164
s=head('00659164'); s=cut(s,'#pragma optimize("y", off)\n','#define FABLE_RETAIL_STLP_BITSET_TEST_DECL'); k='#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n#include "engine/CVectorMap.h"\nenum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n'; assert k in s
s=s.replace(k,k.split('\n')[0]+'\n'+D+'#define FABLE_RETAIL_CVILLAGEDEF_TYPENAME_INLINE\n#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CVILLAGEDEF_SIZE_BODY   // the pick-any copy = the home 0x0065F440\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n#define FABLE_RETAIL_CREATE_VILLAGER_PASS27   // CVillagePeopleDef::StatGetTypeName\n#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER\n#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE\n'+G+I+'#include "engine/CVillageDef.h"\n#include "engine/CVillagePeopleDef.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n#include "engine/CVectorMap.h"\n'+SZ+'class CThing;\nclass CTCBase;\n',1)
s=s.rstrip('\n')+'''
// The template copies of this object take the state at the end of the file: speed, as GetSubDef<CVillagePeopleDef> at its home 0x00512FE0.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
'''
w('00659164',s)
