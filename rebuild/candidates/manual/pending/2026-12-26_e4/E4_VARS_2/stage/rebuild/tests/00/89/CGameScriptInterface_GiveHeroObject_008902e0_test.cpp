#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
static int strings;
class CCharString {
public:
#ifdef FABLE_TEST_STRING_GROUP
    CCharString(const char*,long);
    ~CCharString();
    const char* GetAsCharArray() const;
    static long live() { return NoStrings; }
protected:
    static long NoStrings;
    void* data;
#else
    const char* text;
    CCharString(const char* t,long n):text(t) { assert(n==-1); ++strings; }
    ~CCharString() { --strings; }
    const char* GetAsCharArray() const { return text; }
    static long live() { return strings; }
#endif
};
static long defID, expectedSlot;
static bool expectedQuiet;
static unsigned looked, players, grants, frames;
class CASuspendableProcess {
public:
    static void SetActive(CASuspendableProcess* process) { PActiveProcess=process; }
    static bool HasActive() { return PActiveProcess!=0; }
protected:
    static CASuspendableProcess* PActiveProcess;
};
CASuspendableProcess* CASuspendableProcess::PActiveProcess;
class CSuspendableProcessMicrothread : public CASuspendableProcess {};
class CDefinitionManager {
public:
    long GetDefGlobalIndexFromName(const CCharString& name) const {
        ++looked;
        assert(strcmp(name.GetAsCharArray(),"Item")==0);
        return defID;
    }
};
class CThingObject {};
class CThingPlayerCreature {
public:
    unsigned char prefix[145];
    unsigned char state;
    CThingObject* CreateAndAddObjectToInventory(long id,long slot,bool quiet,const CCharString& text) {
        assert(!(state&1) && id==defID && id>0 && slot==expectedSlot && quiet==expectedQuiet);
        assert(!text.GetAsCharArray()[0] && CCharString::live()==2);
        ++grants;
        return 0;
    }
};
class CPlayer {
public:
    CThingPlayerCreature* hero;
    CThingPlayerCreature* GetPControlledCreature() const { return hero; }
};
class CPlayerManager {
public:
    CPlayer player;
    CPlayer& GetMainPlayer() { ++players; return player; }
};
class CGameScriptInterface {
public:
    virtual ~CGameScriptInterface() {}
    virtual void Error() { assert(false); }
    virtual void TraceMessage() { assert(false); }
    virtual void Validate() { assert(false); }
    virtual void SetDebugCameraType() { assert(false); }
    virtual void DeactivateBoastUi() { assert(false); }
    virtual void IsXbox() { assert(false); }
    virtual void NewScriptFrame() {
        assert(!expectedQuiet && grants==1 && CCharString::live()==1);
        ++frames;
    }
    unsigned other[3];
    CDefinitionManager* definitions;
    CPlayerManager* players;
    virtual void GiveHeroObject(const CCharString&,long,bool) const;
};
int main() {
    CGameScriptInterface script;
    CDefinitionManager defs;
    CPlayerManager manager;
    CThingPlayerCreature hero;
    CSuspendableProcessMicrothread task;
    script.definitions=&defs;
    script.players=&manager;
    assert((char*)&script.definitions-(char*)&script==16);
    {
        CCharString name("Item",-1), empty("",-1);
        defID=1; hero.state=0; manager.player.hero=&hero;
        assert(defs.GetDefGlobalIndexFromName(name)==1);
        manager.GetMainPlayer().GetPControlledCreature()->CreateAndAddObjectToInventory(1,0,false,empty);
    }
    for (unsigned i=0;i<8192;++i) {
        CCharString name("Item",-1);
        looked=players=grants=frames=0;
        defID=i%5==0?-1:i%5==1?0:static_cast<long>(i+1);
        hero.state=(i&1)?255:254;
        manager.player.hero=(i&2)?&hero:0;
        CASuspendableProcess::SetActive((i&4)?&task:0);
        expectedQuiet=!!(i&8);
        expectedSlot=(i&16)?-1:static_cast<long>(i);
        script.GiveHeroObject(name,expectedSlot,expectedQuiet);
        bool granted=defID>0 && manager.player.hero && !(hero.state&1);
        assert(looked==1 && players==unsigned(defID>0));
        assert(grants==unsigned(granted));
        assert(frames==(granted && CASuspendableProcess::HasActive() && !expectedQuiet?2u:0u));
        assert(!strcmp(name.GetAsCharArray(),"Item") && CCharString::live()==1);
    }
    assert(CCharString::live()==0);
    puts("008902e0_TEST PASS 8192 definition, inventory and script frame cases");
}
