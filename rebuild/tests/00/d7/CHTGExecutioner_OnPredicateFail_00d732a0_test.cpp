// Behaviour test for 0x00D732A0 CHTG_Executioner::OnPredicateFail: assigns "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED" (retail 0x012D29D4) to the
// CCharString at obj + 0x9c, then sets the byte flag at obj + 0x4b.
// NF418 (2026-11-25): linked behaviour test: the row function is declared here, not defined, so the test links the row object and the
// callees below are defined under the row's spellings; it asserts the literal text the row passes (a mutated literal fails).
#include <cstdio>
#include <cstring>
class CCharString { public: CCharString const& operator=(char const*a0); };
namespace NScript { class CQ_HangingTreeGoodScript { public: class CHTG_Executioner; }; }   // the row is private and virtual in retail: Call is the test's own way in, past the table
class NScript::CQ_HangingTreeGoodScript::CHTG_Executioner { public: static void Call(void* self) { ((CHTG_Executioner*)self)->CHTG_Executioner::OnPredicateFail(); } private: virtual void OnPredicateFail(); };
typedef NScript::CQ_HangingTreeGoodScript::CHTG_Executioner CHTG_Executioner;
static const void* g_this = 0; static const char* g_s = 0; static int g_calls = 0, g_flagAtCall = -1;
static unsigned char g_obj[0x100];
CCharString const& CCharString::operator=(char const* a0) { g_this = this; g_s = a0; ++g_calls; g_flagAtCall = g_obj[0x4b]; return *this; }
int main()
{
    static void* g_entity[6]; g_entity[5] = g_obj;   // ParentClass, +0x14
    CHTG_Executioner::Call(g_entity);
    if (g_calls == 1 && g_this == (void*)(g_obj + 0x9c) && g_flagAtCall == 0 && g_obj[0x4b] == 1 && g_s != 0
        && std::strcmp(g_s, "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED") == 0) { std::printf("PARITY_OK\n"); return 0; }
    std::printf("FAIL calls=%d flag=%d s=%s\n", g_calls, g_obj[0x4b], g_s ? g_s : "(null)");
    return 1;
}
