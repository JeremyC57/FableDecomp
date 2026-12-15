#include <cstdio>
// Test models with the row's mangled names (linked against the row object): the singleton slot 0x013B89FC, the private static
// CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (TestPClass() is a test-only accessor), CQuestManager::SetQuestAsFailed (0x004B2280)
// and OnQuestFinishScreenDisplayed (0x004B0160) as recording stubs, NGlobalConsole::GEnableRegionLockingSaveSystem (0x01375741), the protected
// const CGameScriptInterface::Rest (0x006E71F0, a recording stub) and the script method itself, called non-virtually on test storage.
class CCharString; class CWideString;
class CQuestManager { public: bool SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool); bool OnQuestFinishScreenDisplayed(const CCharString&); };
template<class T> class CCountedPointer { public: T* Data; void* Info; };
template<class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static CCountedPointer<T>& TestPClass() { return PClass; } };
template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
namespace NGlobalConsole { bool GEnableRegionLockingSaveSystem = true; }
class CGameScriptInterface { public: virtual void SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool) const; protected: void Rest(float) const; };
static const void* seen_this; static const void* seen_q; static const void* seen_r; static int seen_a = -1, seen_b = -1, n_fail, n_finish, n_rest; static float seen_rest;
bool CQuestManager::SetQuestAsFailed(const CCharString& q, bool a, const CWideString& r, bool b) { seen_this = this; seen_q = &q; seen_r = &r; seen_a = a; seen_b = b; ++n_fail; return true; }
bool CQuestManager::OnQuestFinishScreenDisplayed(const CCharString& q) { if (this == seen_this && &q == seen_q) ++n_finish; return true; }
void CGameScriptInterface::Rest(float t) const { seen_rest = t; ++n_rest; }
int main()
{
    static int mgr[4]; int name[2] = {7, 8}; int reason[2] = {9, 10}; int gsi[2] = {0, 0};
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::TestPClass().Data = reinterpret_cast<CQuestManager*>(mgr);
    const CGameScriptInterface* s = reinterpret_cast<const CGameScriptInterface*>(gsi);
    const CCharString& q = *reinterpret_cast<const CCharString*>(name); const CWideString& r = *reinterpret_cast<const CWideString*>(reason);
    s->CGameScriptInterface::SetQuestAsFailed(q, true, r, false);                // screen shown: no finish-screen report
    if (n_fail != 1 || seen_this != mgr || seen_q != name || seen_r != reason || seen_a != 1 || seen_b != 0 || n_finish != 0 || n_rest != 1 || seen_rest != 1.0f) { printf("FAIL 1\n"); return 1; }
    s->CGameScriptInterface::SetQuestAsFailed(q, false, r, true);                // no screen, flag set: finish-screen report
    if (n_fail != 2 || seen_a != 0 || seen_b != 1 || n_finish != 1 || n_rest != 2) { printf("FAIL 2\n"); return 1; }
    NGlobalConsole::GEnableRegionLockingSaveSystem = false;
    s->CGameScriptInterface::SetQuestAsFailed(q, false, r, false);               // no screen, flag clear: no report
    if (n_fail != 3 || n_finish != 1 || n_rest != 3) { printf("FAIL 3\n"); return 1; }
    printf("CGameScriptInterface_00892fd0_TEST PASS\n"); return 0;
}
