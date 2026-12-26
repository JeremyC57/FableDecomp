#include <cstdio>
static void* g_p=0; static int g_n=-1;
static void __stdcall Transfer(void* p, int n){ g_p=p; g_n=n; }
struct PKSerialiseCParser { public: void TransferLong(void* a); };
void PKSerialiseCParser::TransferLong(void* a){ Transfer(a, 4); }
int main(){ int m; PKSerialiseCParser o; o.TransferLong(&m); if(g_p!=&m||g_n!=4){ std::printf("00c31b60_TEST FAIL\n"); return 1;}
 std::printf("00c31b60_TEST PASS\n"); return 0;}