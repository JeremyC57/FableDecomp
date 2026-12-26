#include <cstdio>
static void* g_p=0; static int g_n=-1;
static void __stdcall Transfer(void* p, int n){ g_p=p; g_n=n; }
struct PKSerialiseCParser { public: void TransferFloat(void* a); };
void PKSerialiseCParser::TransferFloat(void* a){ Transfer(a, 4); }
int main(){ int m; PKSerialiseCParser o; o.TransferFloat(&m); if(g_p!=&m||g_n!=4){ std::printf("00c31b80_TEST FAIL\n"); return 1;}
 std::printf("00c31b80_TEST PASS\n"); return 0;}