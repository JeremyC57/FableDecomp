// Behaviour test for 0x0041735A CMainGameComponent::InitWorld() (F571-4 port, WH3F; was NF415's): links the row object (InitWorld is
// declared here, not defined) and defines its callees under the row's PDB spellings. Checks the world construction (a CWorldInit with
// Component = this, PlayerManager = PPlayerManager +0x1C, DefinitionManager = Get(), ScavengeWorld / DisplayEngine zero; CWorld built
// once, PWorld +0x24 reset to it), the two event-package flags, the progress text "Init World Init" (retail 0x0122EEA4) with length -1
// and progress -1.0f, the text destroyed after the call and before the final virtual slot 9 (CWorld::Init) on the new world.
#include <stdio.h>
#include <string.h>

class CWideString { public:                             // fable_string.h's out-of-line conversion, the spelling the row calls
    void* PStringData;
    operator const unsigned short*() const;             // ??BCWideString@@QBEPBGXZ
};
class CCharString { public:                             // ??0CCharString@@QAE@PBDJ@Z / ??1CCharString@@QAE@XZ
    void* PStringData;
    CCharString(const char* text, long length);
    ~CCharString();
};
class CGameDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };
class CMainGameComponent; class CPlayerManager; class CDisplayEngine;
class CWorldInit { public:                              // engine/CWorldInit.h layout (five pointers, size 20)
    CMainGameComponent* Component; const class CWorld* ScavengeWorld; CPlayerManager* PlayerManager;
    const CGameDefinitionManager* DefinitionManager; CDisplayEngine* DisplayEngine;
};
class CWorld { public:                                  // slot 9 is Init (engine/CWorld.h); ??0CWorld@@QAE@ABVCWorldInit@@@Z
    CWorld(const CWorldInit& init);
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void Init();
    CWorldInit Seen;
};
namespace boost { template <class T> class scoped_ptr { public: T* px; void reset(T* p); }; }
template <> void boost::scoped_ptr<CWorld>::reset(CWorld* p);   // ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z
namespace NProgressDisplay { void __fastcall DisplayProgress(CCharString const& text, float progress, bool edxBool, bool flags); }
extern CWideString GEventPackageFileName;
extern unsigned char g_flag1, g_flag2;
class CMainGameComponent { public:                      // +0x1C PPlayerManager, +0x24 PWorld (engine/CMainGameComponent.h)
    char pad0[0x1c]; CPlayerManager* PPlayerManager; char pad20[0x24-0x20]; boost::scoped_ptr<CWorld> PWorld;
protected:
    bool InitEventPackageLoading(const unsigned short* fileName);
    bool InitEventPackageSaving(const unsigned short* fileName);
    void InitWorld();                                   // the row (linked)
};
class CTestComponent : public CMainGameComponent { public: void Run() { InitWorld(); } };

static int g_get, g_construct, g_reset, g_load, g_save, g_ctor, g_dtor, g_prog, g_init, g_bad;
static const unsigned short g_wadName[] = { 'e', 'v', 0 };
CWideString GEventPackageFileName;
unsigned char g_flag1, g_flag2;
static CGameDefinitionManager g_defs;
static CWorld* g_built;
CWideString::operator const unsigned short*() const { return this == &GEventPackageFileName ? g_wadName : 0; }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { ++g_get; return g_defs; }
CWorld::CWorld(const CWorldInit& init) : Seen(init) { ++g_construct; g_built = this; }
void CWorld::v0() {} void CWorld::v1() {} void CWorld::v2() {} void CWorld::v3() {} void CWorld::v4() {}
void CWorld::v5() {} void CWorld::v6() {} void CWorld::v7() {} void CWorld::v8() {}
void CWorld::Init() { ++g_init; if (this != g_built || g_dtor != 1) ++g_bad; }
template <> void boost::scoped_ptr<CWorld>::reset(CWorld* p) { ++g_reset; if (p != g_built) ++g_bad; px = p; }
bool CMainGameComponent::InitEventPackageLoading(const unsigned short* f) { ++g_load; if (f != g_wadName) ++g_bad; return true; }
bool CMainGameComponent::InitEventPackageSaving(const unsigned short* f) { ++g_save; if (f != g_wadName) ++g_bad; return true; }
static const char* g_text; static long g_len;
CCharString::CCharString(const char* text, long length) { ++g_ctor; g_text = text; g_len = length; PStringData = 0; }
CCharString::~CCharString() { ++g_dtor; if (g_prog != 1) ++g_bad; }
void __fastcall NProgressDisplay::DisplayProgress(CCharString const& text, float progress, bool edxBool, bool flags)
{
    ++g_prog;
    if (g_ctor != 1 || g_dtor != 0 || edxBool || progress != -1.0f || flags) ++g_bad;
    (void)text;
}

int main()
{
    static CTestComponent comp; comp.PPlayerManager = (CPlayerManager*)0x11; comp.PWorld.px = 0;
    g_flag1 = 1; g_flag2 = 1;
    comp.Run();
    int ok = g_get == 1 && g_construct == 1 && g_reset == 1 && g_load == 1 && g_save == 1 && g_ctor == 1 && g_dtor == 1 && g_prog == 1
          && g_init == 1 && comp.PWorld.px == g_built && g_built != 0 && g_bad == 0;
    ok = ok && g_built->Seen.Component == (CMainGameComponent*)&comp && g_built->Seen.PlayerManager == (CPlayerManager*)0x11
            && g_built->Seen.DefinitionManager == &g_defs && g_built->Seen.ScavengeWorld == 0 && g_built->Seen.DisplayEngine == 0;
    ok = ok && g_text != 0 && strcmp(g_text, "Init World Init") == 0 && g_len == -1;   // retail 0x0122EEA4
    g_flag1 = 0; g_flag2 = 0; g_ctor = g_dtor = g_prog = g_init = 0; g_text = 0;
    comp.Run();                                         /* flags clear: no event-package calls */
    ok = ok && g_load == 1 && g_save == 1 && g_prog == 1 && g_init == 1 && g_dtor == 1 && g_construct == 2 && g_reset == 2 && g_bad == 0
            && g_text && strcmp(g_text, "Init World Init") == 0;
    printf(ok ? "INITWORLD_OK\n" : "FAIL\n");
    return ok ? 0 : 1;
}
