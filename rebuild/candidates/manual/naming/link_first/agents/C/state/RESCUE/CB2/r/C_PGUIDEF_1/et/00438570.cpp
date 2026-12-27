// Behaviour test for 0x00438570 CPlayerGui::PeekGuiDef: on first use loads the definition "PLAYER_GUI_PC" (retail 0x0123173C, length -1)
// through the game's definition manager into CPlayerGui::PGuiDef, then returns the cached definition without loading again.
// The row function is declared here, not defined: the test links the row object, and defines its callees under their real names.
#include <cstdio>
#include <cstring>
class CPlayerGuiDef { public: int v; };
class CCharString { public: const char* Text; CCharString(const char* text, long length); ~CCharString(); };
template <class T> class CDefPointer { public: T* PDef; };
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };
class CPlayerGui { friend class CDefinitionManager; static CDefPointer<const CPlayerGuiDef> PGuiDef; public: static const CPlayerGuiDef& __fastcall PeekGuiDef(); };
CDefPointer<const CPlayerGuiDef> CPlayerGui::PGuiDef;
static CPlayerGuiDef g_def; static CGameDefinitionManager g_manager;
static const char* g_s = 0; static long g_n = 0; static int g_ctor = 0, g_dtor = 0, g_get = 0, g_load = 0; static const CCharString* g_name = 0;
CCharString::CCharString(const char* text, long length) { Text = text; g_s = text; g_n = length; ++g_ctor; g_name = this; }
CCharString::~CCharString() { ++g_dtor; }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { ++g_get; return g_manager; }
template <> bool CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString& name, CDefPointer<const CPlayerGuiDef>* out) const
{
    ++g_load; if (&name != g_name || out != &CPlayerGui::PGuiDef || g_dtor != 0) g_load += 100;
    out->PDef = &g_def; return true;
}
// The row's file also holds 0x00438770, which calls this one; it is not reached from here.
class CWideString { public: long GetLength() const; };
long CWideString::GetLength() const { return 0; }
int main()
{
    const CPlayerGuiDef& d = CPlayerGui::PeekGuiDef();
    if (&d != &g_def || g_ctor != 1 || g_dtor != 1 || g_get != 1 || g_load != 1 || g_n != -1 || g_s == 0 || std::strcmp(g_s, "PLAYER_GUI_PC") != 0) {
        std::printf("FAIL first ctor=%d get=%d load=%d s=%s\n", g_ctor, g_get, g_load, g_s ? g_s : "(null)"); return 1;
    }
    const CPlayerGuiDef& d2 = CPlayerGui::PeekGuiDef();
    if (&d2 != &g_def || g_ctor != 1 || g_load != 1) { std::printf("FAIL cached\n"); return 1; }
    std::printf("_global_00438570_TEST PASS\n");
    return 0;
}
