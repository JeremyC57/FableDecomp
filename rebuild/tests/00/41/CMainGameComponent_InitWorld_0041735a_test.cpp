// Behaviour test for 0x0041735A CMainGameComponent::InitWorld() (NF415: linked): links the row object (InitWorld is declared here, not
// defined) and defines its callees under the row's spellings. Checks the world construction (context, 0x198-byte allocation, counted
// pointer reset), the two event-package flags, the progress text "Init World Init" (retail 0x0122EEA4) with length -1 and progress
// -1.0f, the text destroyed after the call, and the final virtual slot 9 on the new world.
//
// Test taken from the Codex pass 33 unit respell/0041735a: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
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
static unsigned constructed, destroyed, loaded, saved, progress, initialized;
class CPlayerManager {};
class CGameDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get() { static CGameDefinitionManager d; return d; }
};
class CMainGameComponent;
struct Context {
    CMainGameComponent* component;
    void* scavenge;
    CPlayerManager* players;
    const CGameDefinitionManager* manager;
    void* display;
};
class CWorldInit : public Context {};
static CMainGameComponent* parent;
static CPlayerManager players;
class CWorld {
public:
    unsigned storage[101];
    CWorld(const CWorldInit& init) {
        assert(init.component==parent && !init.scavenge && !init.display);
        assert(init.players==&players && init.manager==&CGameDefinitionManager::Get());
        ++constructed;
    }
    virtual ~CWorld() { ++destroyed; }
    virtual void PostLoadInit() { assert(false); }
    virtual void LoadWorldFromFile() { assert(false); }
    virtual void GetThingManager() { assert(false); }
    virtual void PeekThingManager() { assert(false); }
    virtual void GetCamera() { assert(false); }
    virtual void GetCurrentRenderCamera() { assert(false); }
    virtual void PostInit() { assert(false); }
    virtual void GetGameLODCentre() { assert(false); }
    virtual void Init() { assert(progress==1 && !CCharString::live()); ++initialized; }
};
namespace boost {
template<class T> class scoped_ptr {
public:
    T* ptr;
#if defined(FABLE_TEST_STRING_GROUP) || defined(TEST_RESET)
    void reset(T*);
#else
    void reset(T* value) {
        T* old=ptr;
        ptr=value;
        delete old;
    }
#endif
};
}
#ifndef TEST_RESET
class CWideString {
public:
    const wchar_t* name;
    operator const wchar_t*() const { return name; }
};
CWideString GEventPackageFileName={L"record"};
unsigned char g_flag1, g_flag2;
namespace NProgressDisplay {
inline void __fastcall DisplayProgress(const CCharString& text,float value,bool a,bool b) {
    assert(!strcmp(text.GetAsCharArray(),"Init World Init") && value==-1.0f && !a && !b);
    assert(CCharString::live()==1 && !initialized);
    assert(loaded==unsigned(!!g_flag1) && saved==unsigned(!!g_flag2));
    ++progress;
}
}
#endif
class CMainGameComponent {
public:
    unsigned prefix[7];
    CPlayerManager* manager;
    unsigned interfaceWord;
    boost::scoped_ptr<CWorld> world;
#ifndef TEST_RESET
    void initialise() { InitWorld(); }
    void check() {
        assert(!InitEventPackageLoading(GEventPackageFileName));
        assert(InitEventPackageSaving(GEventPackageFileName));
    }
protected:
    bool InitEventPackageLoading(const wchar_t* name) {
        assert(this==parent && name==GEventPackageFileName.name && !saved);
        ++loaded;
        return false;
    }
    bool InitEventPackageSaving(const wchar_t* name) {
        assert(this==parent && name==GEventPackageFileName.name);
        ++saved;
        return true;
    }
    void InitWorld();
#endif
};
int main() {
    CMainGameComponent mainGame;
    parent=&mainGame;
    mainGame.world.ptr=0;
    mainGame.manager=&players;
    CWorldInit init;
    init.component=parent;
    init.scavenge=init.display=0;
    init.manager=&CGameDefinitionManager::Get();
    init.players=&players;
    assert(sizeof(CWorld)==0x198 && sizeof(init)==20);
    assert((char*)&mainGame.world-(char*)&mainGame==0x24);
#ifndef TEST_RESET
    g_flag1=g_flag2=1; mainGame.check();
    { CCharString text("Init World Init",-1); NProgressDisplay::DisplayProgress(text,-1.0f,false,false); }
    mainGame.world.reset(new CWorld(init));
    mainGame.world.reset(0);
#endif
    for (unsigned i=0;i<4096;++i) {
        CWorld* old=mainGame.world.ptr;
        constructed=destroyed=initialized=loaded=saved=progress=0;
#ifdef TEST_RESET
        CWorld* next=(i&2)?new CWorld(init):0;
        mainGame.world.reset(next);
        assert(mainGame.world.ptr==next && constructed==unsigned(next!=0));
#else
        g_flag1=(i&1)?255:0;
        g_flag2=(i&2)?2:0;
        mainGame.initialise();
        assert(mainGame.world.ptr && constructed==1 && initialized==1 && progress==1);
        assert(loaded==unsigned(!!g_flag1) && saved==unsigned(!!g_flag2));
        assert(CCharString::live()==0);
#endif
        assert(destroyed==unsigned(old!=0));
#ifndef TEST_RESET
        if(i&4) mainGame.world.reset(0);
#endif
    }
    mainGame.world.reset(0);
#ifdef TEST_RESET
    puts("004193e8_TEST PASS 4096 empty and populated world replacements");
#else
    puts("0041735a_TEST PASS 4096 event flags, owner and initialization cases");
#endif
}
