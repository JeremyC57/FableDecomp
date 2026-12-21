#include <cstdio>
static void* g_in=0;
extern "C" void* __cdecl sub(void* x){ g_in=x; return (void*)0x99; }
struct S { void* f0; S* Increment_005925db(); };
S* S::Increment_005925db(){ this->f0 = sub(this->f0); return this; }
int main(){ S o; o.f0=(void*)0x55; S* r=o.Increment_005925db();
 if(r!=&o||g_in!=(void*)0x55||o.f0!=(void*)0x99){ std::printf("005925db_TEST FAIL\n"); return 1;}
 std::printf("005925db_TEST PASS\n"); return 0;}