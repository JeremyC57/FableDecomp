// Behaviour test for 0x004DBEE7, the scalar deleting destructor of CCountedPointer<CTCLightningNode::CLightningBranch>, linked with the row object: it runs
// the destructor (which releases the data), frees the pointer's own memory when bit 0 of the flags is set and never otherwise, and returns `this`.
// ReleaseData and operator delete are recorders here.
#include <cstdio>

class CTCLightningNode { public: class CLightningBranch; };
template <class T> class CCountedPointer { public: T* Data; void* Info; void ReleaseData(); };

static const void* g_released = 0; static const void* g_deleted = 0; static int g_step = 0, g_releaseStep = 0, g_deleteStep = 0;
template <> void CCountedPointer<CTCLightningNode::CLightningBranch>::ReleaseData() { g_released = this; g_releaseStep = ++g_step; }
void operator delete(void* p) { g_deleted = p; g_deleteStep = ++g_step; }

// The compiler gives the deleting destructor no name that C++ can call: the linker is told which one is meant. __fastcall with an unused second
// argument passes `this` and the flags as a member function gets them.
void* __fastcall DeletingDestructor(void* self, int unused, unsigned int flags);
#pragma comment(linker, "/alternatename:?DeletingDestructor@@YIPAXPAXHI@Z=??_G?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEPAXI@Z")

static bool Run(unsigned int flags)
{
    CCountedPointer<CTCLightningNode::CLightningBranch> p;
    g_released = g_deleted = 0; g_step = g_releaseStep = g_deleteStep = 0;
    void* r = DeletingDestructor(&p, 0, flags);
    if (r != &p || g_released != &p || g_releaseStep != 1) return false;
    return (flags & 1) ? (g_deleted == &p && g_deleteStep == 2 && g_step == 2) : (g_deleted == 0 && g_step == 1);
}

int main()
{
    if (Run(1) && Run(0) && Run(2) && Run(3)) { printf("PASS_004dbee7\n"); return 0; }
    printf("004dbee7_TEST FAIL\n");
    return 1;
}
