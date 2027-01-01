void Called(int); void Called2(int);
struct Used { Used(int a) { m = a; Called(a); } int m; };                 // inline, its only call is written in place
struct Unused { Unused(int a) { m = a; Called2(a); } int m; };            // inline, never used
inline void UsedFree(int a) { Called(a + 1); }
inline void UnusedFree(int a) { Called2(a + 1); }
void OrdinaryUsed(int a) { Called(a + 2); }                               // ordinary, called once below
void OrdinaryUnused(int a) { Called2(a + 2); }
static void StaticUsed(int a) { Called(a + 3); }
int Test(int a) { Used u(a); UsedFree(a); OrdinaryUsed(a); StaticUsed(a); return u.m; }
