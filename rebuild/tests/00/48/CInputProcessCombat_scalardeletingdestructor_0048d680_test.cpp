// The deleting destructor of the row, called through the class table: the deque at +0x28 is destroyed first, then the base; `delete` also frees the object.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/48/CInputProcessCombat_scalardeletingdestructor_0048d680.cpp"
static void* g_object;
static int g_step, g_deque, g_base, g_freed;
void* operator new(unsigned int n) { return malloc(n); }
void operator delete(void* p) { if (p == g_object) g_freed = ++g_step; }
namespace std {
template <> _Deque_base<C2DVector, allocator<C2DVector> >::~_Deque_base() { }
template <> deque<C2DVector, allocator<C2DVector> >::~deque() { if ((char*)this == (char*)g_object + 0x28) g_deque = ++g_step; }
}
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CAInputProcess::CAInputProcess() { }
CAInputProcess::~CAInputProcess() { if (this == g_object) g_base = ++g_step; }
bool CAInputProcess::AddToInterface(CInputProcessManager&) { return false; }
void CAInputProcess::Init() { }
void CAInputProcess::Cleanup() { }
void CAInputProcess::PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo&) const { }
void CAInputProcess::Update(CProcessedInput&) { }
bool CAInputProcess::ProcessWhilePaused() const { return false; }
bool CAInputProcess::IsInputEventToBeSentToThisInputProcess(const CInputEvent&) const { return false; }
CInputProcessGameBase::CInputProcessGameBase(const CInputProcessGameBaseInit&) { }
CJoystickPositionTracker::CJoystickPositionTracker() { }
void CInputProcessCombat::ProcessInput(const CInputEvent&, CProcessedInput&) { }
bool CInputProcessGameBase::AddToInterface(CInputProcessManager&) { return true; }
bool CInputProcessGameBase::IsInputEventToBeSentToThisInputProcess(const CInputEvent&) const { return false; }
int main(void)
{
    CInputProcessGameBaseInit init;
    CInputProcessCombat* p = EmitTable_0048d680(init);
    g_object = p;
    delete p;
    if (g_deque != 1 || g_base != 2) { printf("FAIL_0048d680 order\n"); return 1; }
    if (g_freed != 3) { printf("FAIL_0048d680 free\n"); return 1; }
    printf("PASS_0048d680\n");
    return 0;
}
