#include <cstdio>
// Test models with the row's mangled names (linked against the row object): the singleton slot 0x013B89FC, the private static
// CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (TestPClass() is a test-only accessor), CQuestManager::ActivateMultipleQuests
// (0x004B4260, a recording stub) and the script method itself, called non-virtually on test storage (no vtable is emitted here).
template<class T> class CArray;
class CCharString;
class CQuestManager { public: bool ActivateMultipleQuests(const CArray<CCharString>& quest_names, bool game_script, bool load_resources); };
template<class T> class CCountedPointer { public: T* Data; void* Info; };
template<class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static CCountedPointer<T>& TestPClass() { return PClass; } };
template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
class CGameScriptInterface { public: virtual void ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>& quest_names) const; };
static const void* seen_this; static const void* seen_q; static int seen_g = -1, seen_l = -1;
bool CQuestManager::ActivateMultipleQuests(const CArray<CCharString>& q, bool g, bool l) { seen_this = this; seen_q = &q; seen_g = g; seen_l = l; return true; }
int main()
{
    static int mgr[4]; int arr[3] = {7, 8, 9}; int gsi[2] = {0, 0};
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::TestPClass().Data = reinterpret_cast<CQuestManager*>(mgr);
    const CGameScriptInterface* s = reinterpret_cast<const CGameScriptInterface*>(gsi);
    s->CGameScriptInterface::ActivateMultipleQuestsWithoutLoadingResources(*reinterpret_cast<const CArray<CCharString>*>(arr));
    if (seen_this == mgr && seen_q == arr && seen_g == 1 && seen_l == 0) { printf("OK_00892ee0\n"); return 0; }
    printf("FAIL\n"); return 1;
}
