#include <cstdio>
static void* g_p=0; static int g_n=-1;
static void __stdcall bil_helper(void* p, int n){ g_p=p; g_n=n; }
class CMainGameComponent { public: void ForwardWithConstant_00c31b80(void* a); };
void CMainGameComponent::ForwardWithConstant_00c31b80(void* a){ bil_helper(a, 4); }
int main(){ int m; CMainGameComponent o; o.ForwardWithConstant_00c31b80(&m); if(g_p!=&m||g_n!=4){ std::printf("00c31b80_TEST FAIL\n"); return 1;}
 std::printf("00c31b80_TEST PASS\n"); return 0;}