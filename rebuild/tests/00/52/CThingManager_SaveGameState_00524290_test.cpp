// Behaviour test for CThingManager::SaveGameState (0x00524290): binary and script saves, hero-state swap and restore,
// quest-card reset only for a live hero, "UNATTACHED" for an empty NPC passport. Self-contained mocks; prints 00524290_TEST PASS.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include <utility>
#ifndef _MSC_VER
#define __int64 long long
#endif
typedef unsigned __int64 UID;
static void check(bool b){if(!b){printf("00524290_TEST FAIL\n");exit(1);}}
#define FABLE_RETAIL_ASSERT(c) do { if (0) { (void)(c); } } while (0)
class CWideString{ public:std::string text;CWideString(const char* s=""):text(s){}
    class CCharString ToCharString()const;};
class CCharString{ public:std::string text;CCharString(const char* s=""):text(s){}
    CCharString& operator+=(const CCharString& o){text+=o.text;return *this;}
    CCharString& operator+=(const char* o){text+=o;return *this;}
    bool operator==(const char* s)const{return text==s;}};
CCharString CWideString::ToCharString()const{return CCharString(text.c_str());}
static CCharString operator+(const char* a,const CCharString& b){CCharString r(a);r.text+=b.text;return r;}
static CCharString operator+(const CCharString& a,const char* b){CCharString r(a);r.text+=b;return r;}
static CCharString GFIntToCharString(long v){char b[32];sprintf(b,"%ld",v);return CCharString(b);}
static CCharString GFUIntToCharString(unsigned long v){char b[32];sprintf(b,"%lu",v);return CCharString(b);}
static CCharString GFUHUGEToCharString(UID v){char b[32];int n=31;b[n]=0;do{b[--n]=(char)('0'+(int)(v%10));v/=10;}while(v);return CCharString(b+n);}
static std::string out; static int quest_resets, hero_saves, map_saves; static bool last_binary;
class CDataOutputStream{ public:
    void WriteULONG(unsigned long v){char b[32];sprintf(b,"U%lu|",v);out+=b;}
    void WriteUHUGE(UID v){out+="H"+GFUHUGEToCharString(v).text+"|";}
    void WritePresizedString(const CCharString& s){out+="S"+s.text+"|";}
    void WriteNullTerminatedWString(const CWideString& s){out+="W"+s.text+"|";}
};
class CPersistContextWriteSection{ public:CCharString Name;long StartPosition;CPersistContextWriteSection():StartPosition(0){}};
class CPersistContext{ public:bool binary;CDataOutputStream stream;
    bool IsBinary()const{return binary;}
    void Transfer(long& v){char b[32];sprintf(b,"L%ld|",v);out+=b;}
    void Transfer(UID& v){out+="T"+GFUHUGEToCharString(v).text+"|";}
    void StartSection(CPersistContextWriteSection& s,const CCharString& n){s.Name=n;out+="<"+n.text+">";}
    void EndSection(CPersistContextWriteSection& s){out+="</"+s.Name.text+">";}
    CDataOutputStream* GetPSaveStream(){return &stream;}
    void WriteString(const CCharString& s){out+="{"+s.text+"}";}
};
class CThingPlayerCreature{ public:bool dead;bool IsDead()const{return dead;}};
template<class T> static bool IS_THING_ALIVE(const T& t){return t!=0&&!t->IsDead();}
class CPlayer{ public:CThingPlayerCreature* pc;CThingPlayerCreature* GetPControlledCreature()const{return pc;}};
class CPlayerManager{ public:CPlayer main;CPlayer& GetMainPlayer(){return main;}};
class CQuestManager{ public:static CQuestManager& Get(){static CQuestManager q;return q;}void ResetPositionOfAllQuestCards(){++quest_resets;}};
class CWorld{ public:bool hero;bool IsSerialisingHeroState()const{return hero;}};
namespace NThingManager { class CEntityRuntimePersistence{ public:std::string data;
    void Clear(){data="";}
    void SaveToGameStateBinary(CPersistContext&){out+="E["+data+"]";}
    void SaveToGameStateScript(CCharString& s){s+="E[";s+=data.c_str();s+="]";}}; }
class CThingManager{public:
    CWorld& World;CPlayerManager& PlayerManager;UID CurrentUniqueID;NThingManager::CEntityRuntimePersistence EntityRuntimePersistence;
    std::map<UID,std::pair<CCharString,CWideString> > NPCNameMap;
    CThingManager(CWorld& w,CPlayerManager& p):World(w),PlayerManager(p),CurrentUniqueID(52){}
    void RuntimeSaveGameHero(bool b){++hero_saves;last_binary=b;EntityRuntimePersistence.data="hero";}
    void RuntimeSaveGamePersistentEntitiesInLoadedMaps(bool b){++map_saves;last_binary=b;EntityRuntimePersistence.data+="+maps";}
    void SaveGameState(CPersistContext& context);
};
void CThingManager::SaveGameState(CPersistContext& context)
{
    bool binary = context.IsBinary();
    long version = 2;
    NThingManager::CEntityRuntimePersistence old_persistence;
    if (World.IsSerialisingHeroState()) {
        old_persistence = EntityRuntimePersistence;
        EntityRuntimePersistence.Clear();
        RuntimeSaveGameHero(binary);
    } else {
        CThingPlayerCreature* phero = PlayerManager.GetMainPlayer().GetPControlledCreature();
        FABLE_RETAIL_ASSERT(IS_THING_ALIVE(phero));
        if (IS_THING_ALIVE(phero))
            CQuestManager::Get().ResetPositionOfAllQuestCards();
        RuntimeSaveGamePersistentEntitiesInLoadedMaps(binary);
    }
    if (binary) {
        if (!World.IsSerialisingHeroState()) {
            context.Transfer(version);
            context.Transfer(CurrentUniqueID);
        }
        CPersistContextWriteSection section;
        context.StartSection(section, "SAVED_ENTITIES");
        EntityRuntimePersistence.SaveToGameStateBinary(context);
        context.EndSection(section);
        context.StartSection(section, "SAVED_NPC_NAMES");
        if (!World.IsSerialisingHeroState()) {
            context.GetPSaveStream()->WriteULONG(NPCNameMap.size());
            std::map<unsigned __int64, std::pair<CCharString, CWideString> >::iterator it;
            for (it = NPCNameMap.begin(); it != NPCNameMap.end(); ++it) {
                context.GetPSaveStream()->WriteUHUGE(it->first);
                if (it->second.first == "")
                    context.GetPSaveStream()->WritePresizedString("UNATTACHED");
                else
                    context.GetPSaveStream()->WritePresizedString(it->second.first);
                context.GetPSaveStream()->WriteNullTerminatedWString(it->second.second);
            }
        }
        context.EndSection(section);
    } else {
        CCharString script;
        if (!World.IsSerialisingHeroState()) {
            script += "TNGGameStateVersion " + GFIntToCharString(version) + ";\r\n";
            script += "GlobalUIDCount " + GFIntToCharString((long)CurrentUniqueID) + ";\r\n\r\n";
        }
        script += "START_SAVED_ENTITIES\r\n\r\n";
        EntityRuntimePersistence.SaveToGameStateScript(script);
        script += "END_SAVED_ENTITIES\r\n\r\n";
        context.WriteString(script);
        script = "START_SAVED_NPC_NAMES\r\n\r\n";
        if (!World.IsSerialisingHeroState()) {
            script += GFUIntToCharString(NPCNameMap.size()) + "\r\n";
            std::map<unsigned __int64, std::pair<CCharString, CWideString> >::iterator it;
            for (it = NPCNameMap.begin(); it != NPCNameMap.end(); ++it) {
                script += GFUHUGEToCharString(it->first) + "\r\n";
                if (it->second.first == "")
                    script += "UNATTACHED\r\n";
                else
                    script += it->second.first + "\r\n";
                script += it->second.second.ToCharString() + "\r\n";
            }
        }
        script += "END_SAVED_NPC_NAMES\r\n\r\n";
        context.WriteString(script);
    }
    if (World.IsSerialisingHeroState())
        EntityRuntimePersistence = old_persistence;
}
int main()
{
    CThingPlayerCreature hero={false}; CWorld world={false}; CPlayerManager pm; pm.main.pc=&hero;
    CThingManager tm(world,pm); tm.EntityRuntimePersistence.data="ents";
    tm.NPCNameMap[(UID)9]=std::make_pair(CCharString(""),CWideString("Ann"));
    tm.NPCNameMap[((UID)1<<36)+7]=std::make_pair(CCharString("PASS"),CWideString("Bob"));
    CPersistContext bc; bc.binary=true;
    out=""; tm.SaveGameState(bc);
    check(out=="L2|T52|<SAVED_ENTITIES>E[ents+maps]</SAVED_ENTITIES><SAVED_NPC_NAMES>U2|H9|SUNATTACHED|WAnn|H68719476743|SPASS|WBob|</SAVED_NPC_NAMES>");
    check(quest_resets==1 && map_saves==1 && hero_saves==0 && last_binary);
    hero.dead=true; tm.EntityRuntimePersistence.data="e2"; CPersistContext tc; tc.binary=false;
    out=""; tm.SaveGameState(tc);
    check(out=="{TNGGameStateVersion 2;\r\nGlobalUIDCount 52;\r\n\r\nSTART_SAVED_ENTITIES\r\n\r\nE[e2+maps]END_SAVED_ENTITIES\r\n\r\n}"
                "{START_SAVED_NPC_NAMES\r\n\r\n2\r\n9\r\nUNATTACHED\r\nAnn\r\n68719476743\r\nPASS\r\nBob\r\nEND_SAVED_NPC_NAMES\r\n\r\n}");
    check(quest_resets==1 && map_saves==2 && !last_binary);
    world.hero=true; tm.EntityRuntimePersistence.data="keep";
    out=""; tm.SaveGameState(bc);
    check(out=="<SAVED_ENTITIES>E[hero]</SAVED_ENTITIES><SAVED_NPC_NAMES></SAVED_NPC_NAMES>");
    check(hero_saves==1 && tm.EntityRuntimePersistence.data=="keep" && quest_resets==1);
    out=""; tm.SaveGameState(tc);
    check(out=="{START_SAVED_ENTITIES\r\n\r\nE[hero]END_SAVED_ENTITIES\r\n\r\n}{START_SAVED_NPC_NAMES\r\n\r\nEND_SAVED_NPC_NAMES\r\n\r\n}");
    check(hero_saves==2 && tm.EntityRuntimePersistence.data=="keep");
    printf("00524290_TEST PASS\n");
    return 0;
}