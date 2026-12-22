// Behaviour test for 0x00850510 boost::checked_delete<NCameraModes::CPhysicsForceModelBase>: destructor, then operator delete; a null pointer does nothing.
#include <stdio.h>
namespace NCameraModes { class CPhysicsForceModelBase { public: ~CPhysicsForceModelBase(); }; }
static int g_pre=0, g_free=0; static void* g_seen=0;
NCameraModes::CPhysicsForceModelBase::~CPhysicsForceModelBase(){ g_pre++; g_seen=this; }
void operator delete(void* p){ if(g_pre==1 && p==g_seen) g_free++; }
namespace boost { template <class T> void __fastcall checked_delete(T* x); }
int main(){
    static void* m[64];
    NCameraModes::CPhysicsForceModelBase* p=(NCameraModes::CPhysicsForceModelBase*)m;
    boost::checked_delete(p);
    boost::checked_delete((NCameraModes::CPhysicsForceModelBase*)0);
    if(g_pre==1 && g_free==1 && g_seen==p) printf("OK_00850510\n");
    else printf("FAIL %d %d\n", g_pre, g_free);
    return 0;
}
