#include <cstdio>
// Test models with the row's mangled names (linked against the row object): the singleton slot 0x013B89FC, the private static
// CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (TestPClass() is a test-only accessor), CQuestManager::SetQuestAsCompleted (0x004B1D30)
// and OnQuestFinishScreenDisplayed (0x004B0160) as recording stubs, NGlobalConsole::GEnableRegionLockingSaveSystem (0x01375741), the protected
// const CGameScriptInterface::Rest (0x006E71F0, a recording stub) and the script method itself, called non-virtually on test storage.
class CCharString;
class CQuestManager { public: bool SetQuestAsCompleted(const CCharString&, bool, bool, bool); bool OnQuestFinishScreenDisplayed(const CCharString&); };
template<class T> class CCountedPointer { public: T* Data; void* Info; };
template<class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static CCountedPointer<T>& TestPClass() { return PClass; } };
template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
namespace NGlobalConsole { bool GEnableRegionLockingSaveSystem = true; }
class CGameScriptInterface { public: virtual void SetQuestAsCompleted(const CCharString&, bool, bool, bool) const; protected: void Rest(float) const; };
static const void* seen_this; static const void* seen_q; static int seen_a = -1, seen_b = -1, seen_c = -1, n_done, n_finish, n_rest; static float seen_rest;
bool CQuestManager::SetQuestAsCompleted(const CCharString& q, bool a, bool b, bool c) { seen_this = this; seen_q = &q; seen_a = a; seen_b = b; seen_c = c; ++n_done; return true; }
bool CQuestManager::OnQuestFinishScreenDisplayed(const CCharString& q) { if (this == seen_this && &q == seen_q) ++n_finish; return true; }
void CGameScriptInterface::Rest(float t) const { seen_rest = t; ++n_rest; }
int main()
{
    static int mgr[4]; int name[2] = {7, 8}; int gsi[2] = {0, 0};
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::TestPClass().Data = reinterpret_cast<CQuestManager*>(mgr);
    const CGameScriptInterface* s = reinterpret_cast<const CGameScriptInterface*>(gsi);
    const CCharString& q = *reinterpret_cast<const CCharString*>(name);
    s->CGameScriptInterface::SetQuestAsCompleted(q, true, false, true);          // screen shown: no finish-screen report
    if (n_done != 1 || seen_this != mgr || seen_q != name || seen_a != 1 || seen_b != 0 || seen_c != 1 || n_finish != 0 || n_rest != 1 || seen_rest != 1.0f) { printf("FAIL 1\n"); return 1; }
    s->CGameScriptInterface::SetQuestAsCompleted(q, false, true, false);         // no screen, flag set: finish-screen report
    if (n_done != 2 || seen_a != 0 || seen_b != 1 || seen_c != 0 || n_finish != 1 || n_rest != 2) { printf("FAIL 2\n"); return 1; }
    NGlobalConsole::GEnableRegionLockingSaveSystem = false;
    s->CGameScriptInterface::SetQuestAsCompleted(q, false, false, false);        // no screen, flag clear: no report
    if (n_done != 3 || n_finish != 1 || n_rest != 3) { printf("FAIL 3\n"); return 1; }
    printf("CGameScriptInterface_00892f80_TEST PASS\n"); return 0;
}
