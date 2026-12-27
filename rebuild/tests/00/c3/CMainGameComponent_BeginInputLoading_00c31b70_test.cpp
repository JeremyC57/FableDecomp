#include <cstdio>
static void* g_p=0; static int g_n=-1;
static void __stdcall Transfer(void* p, int n){ g_p=p; g_n=n; }
struct PKSerialiseCParser { public: void TransferShort(void* a); };
void PKSerialiseCParser::TransferShort(void* a){ Transfer(a, 2); }
int main(){ int m; PKSerialiseCParser o; o.TransferShort(&m); if(g_p!=&m||g_n!=2){ std::printf("00c31b70_TEST FAIL\n"); return 1;}
 std::printf("00c31b70_TEST PASS\n"); return 0;}