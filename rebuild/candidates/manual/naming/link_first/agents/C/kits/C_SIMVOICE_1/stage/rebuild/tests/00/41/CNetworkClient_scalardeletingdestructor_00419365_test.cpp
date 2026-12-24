// The deleting destructor of the row, called through the class table: the client's destructor runs first, then the object is freed.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/41/CNetworkClient_scalardeletingdestructor_00419365.cpp"
static void* g_object;
static int g_step, g_freed;
void* operator new(unsigned int n) { return malloc(n); }
void operator delete(void* p) { if (p == g_object) g_freed = ++g_step; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CInitBaseClass::CInitBaseClass() { }
void CInitBaseClass::Validate() const { }
CInitBaseClass::~CInitBaseClass() { ++g_step; }
CGameEventPackage::CGameEventPackage() { }
static int g_client;
CNetworkClient::~CNetworkClient() { g_client = ++g_step; }
int main(void)
{
    CNetworkClient* p = new CNetworkClient;
    g_object = p; g_step = 0;
    delete p;
    if (g_client != 1) { printf("FAIL_00419365 destructor\n"); return 1; }
    if (g_freed != 4) { printf("FAIL_00419365 free\n"); return 1; }   // after the bases of the server and of the client
    printf("PASS_00419365\n");
    return 0;
}
