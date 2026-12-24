// Test for 0x004D959D CTCObstacle::OnKill: without a steering agent nothing happens; with one, the agent is destroyed and freed, the navigator interface is deleted
// through its virtual destructor if there is one, and both members are cleared. The row's own source is compiled in.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/4d/CPoolSurfaceOwner004d959d_ReleaseDefaultPoolSurfaces_004d959d.cpp"
static int g_dtor = 0, g_free = 0, g_release = 0; static unsigned g_flag = 99; static void* g_freed = 0;
CSteeringAgent::~CSteeringAgent() { ++g_dtor; }
void __cdecl operator delete(void* p) { ++g_free; g_freed = p; }
struct Table {                                     // slot 23 of the interface's class table: the deleting destructor
    virtual void v00(){} virtual void v01(){} virtual void v02(){} virtual void v03(){} virtual void v04(){} virtual void v05(){} virtual void v06(){} virtual void v07(){}
    virtual void v08(){} virtual void v09(){} virtual void v10(){} virtual void v11(){} virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
    virtual void v16(){} virtual void v17(){} virtual void v18(){} virtual void v19(){} virtual void v20(){} virtual void v21(){} virtual void v22(){}
    virtual void* v23(unsigned flags) { ++g_release; g_flag = flags; return this; }
};
static void* agent[0x80];
static void* make_agent()                          // the destructor above also destroys the agent's three lists, +0x0c to +0x14: give it empty ones
{
    for (int i = 3; i < 6; ++i) { void** node = (void**)malloc(16); node[0] = node[1] = node; agent[i] = node; }
    return agent;
}
int main()
{
    Table table; void* o[5] = { 0, 0, 0, 0, &table };                      // SteeringAgent +0x0c, PInterface +0x10
    CTCObstacle* p = (CTCObstacle*)o;
    p->CTCObstacle::OnKill();
    if (g_dtor || g_free || g_release || o[4] != (void*)&table) { printf("004d959d_TEST FAIL\n"); return 1; }
    o[3] = make_agent(); p->CTCObstacle::OnKill();
    if (g_dtor != 1 || g_free != 1 || g_freed != (void*)agent || g_release != 1 || g_flag != 1 || o[3] || o[4]) { printf("004d959d_TEST FAIL\n"); return 1; }
    o[3] = make_agent(); p->CTCObstacle::OnKill();
    if (g_dtor != 2 || g_free != 2 || g_release != 1 || o[3]) { printf("004d959d_TEST FAIL\n"); return 1; }
    printf("004d959d_TEST PASS\n"); return 0;
}
