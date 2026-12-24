// The deleting destructor of the row, called through the class table: the base destructor runs, then the object is freed.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/41/CNetworkServer_scalardeletingdestructor_00415e67.cpp"
static void* g_object;
static int g_step, g_freed;
void* operator new(unsigned int n) { return malloc(n); }
void operator delete(void* p) { if (p == g_object) g_freed = ++g_step; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CInitBaseClass::CInitBaseClass() { }
void CInitBaseClass::Validate() const { }
static int g_base;
CInitBaseClass::~CInitBaseClass() { if (this == g_object) g_base = ++g_step; }
CGameEventPackage::CGameEventPackage() { }
CNetworkClient::~CNetworkClient() { }
int main(void)
{
    CNetworkServer* p = new CNetworkServer;
    g_object = p;
    delete p;
    if (g_base != 1) { printf("FAIL_00415e67 destructor\n"); return 1; }
    if (g_freed != 2) { printf("FAIL_00415e67 free\n"); return 1; }
    printf("PASS_00415e67\n");
    return 0;
}
