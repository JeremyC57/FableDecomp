// Behaviour test for 0x008B4F10 CCombatSequence2StrikeCombo::GetName (BEH46 uDG port of the NF388 test): links the row object and asserts the
// string it hands to CCharString::CCharString(const char*, long) ??0CCharString@@QAE@PBDJ@Z: "COMBAT_SEQUENCE_TWO_STRIKE", length -1, built in
// the caller's return slot (retail pushes 0x01278E74). The member is called qualified, so no vtable is needed.
#include <cstdio>
#include <cstring>
class CCharString { public:
    char* p;
    CCharString(const char* s, long n);
    CCharString(const CCharString& o) : p(o.p) { }
    ~CCharString() { }
};
static int g_calls = 0; static long g_len = 0;
CCharString::CCharString(const char* s, long n) { p = (char*)s; g_len = n; ++g_calls; }
class CCombatSequence2StrikeCombo { public: void* vtbl; virtual CCharString GetName() const; };
int main()
{
    CCombatSequence2StrikeCombo* obj = (CCombatSequence2StrikeCombo*)new char[0x28];
    CCharString out = obj->CCombatSequence2StrikeCombo::GetName();
    if (g_calls != 1 || g_len != -1 || out.p == 0 || std::strcmp(out.p, "COMBAT_SEQUENCE_TWO_STRIKE") != 0) {
        std::printf("FAIL_008b4f10 %s\n", out.p ? out.p : "(null)"); return 1;
    }
    std::printf("STRIKECOMBO_GETNAME_OK\n");
    return 0;
}
