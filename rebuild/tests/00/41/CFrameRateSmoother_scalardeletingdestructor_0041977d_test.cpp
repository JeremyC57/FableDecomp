// The deleting destructor of the row, called through the class table: the base destructor runs, then the object is freed.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/41/CFrameRateSmoother_scalardeletingdestructor_0041977d.cpp"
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
int main(void)
{
    CFrameRateSmoother* p = new CFrameRateSmoother;
    if (p->Times.begin() != 0 || p->Times.end() != 0) { printf("FAIL_0041977d times\n"); return 1; }
    g_object = p;
    delete p;
    if (g_base != 1) { printf("FAIL_0041977d destructor\n"); return 1; }
    if (g_freed != 2) { printf("FAIL_0041977d free\n"); return 1; }
    printf("PASS_0041977d\n");
    return 0;
}
