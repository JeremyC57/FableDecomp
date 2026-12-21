#include <cstdio>
static void* g_in=0;
extern "C" void* __cdecl sub(void* x){ g_in=x; return (void*)0x99; }
struct S { void* f0; S* Increment_00578df1(); };
S* S::Increment_00578df1(){ this->f0 = sub(this->f0); return this; }
int main(){ S o; o.f0=(void*)0x55; S* r=o.Increment_00578df1();
 if(r!=&o||g_in!=(void*)0x55||o.f0!=(void*)0x99){ std::printf("00578df1_TEST FAIL\n"); return 1;}
 std::printf("00578df1_TEST PASS\n"); return 0;}