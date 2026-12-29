// Behaviour test of 0x00794D90, run on the object of the row: every creature that was hit gets its state back, in the order of the map, handed over in a pointer of its own; then the move is finished
#define ROW "00794d90"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();

struct N { unsigned char Color; unsigned char Pad[3]; N* Parent; N* Left; N* Right; long Key; long Value[11]; };
static N h, a, b, c, d, e, f, g;                      // the header and the nodes 10 20 30 40 50 60; g is spare
static long g_tree[2];                                // the header pointer and the number of nodes
static void Link(N* n, N* parent, N* left, N* right, long key) { memset(n, 0, sizeof *n); n->Color = 1; n->Parent = parent; n->Left = left; n->Right = right; n->Key = key; }
static void Build(long bias)
{
    Link(&h, &d, &a, &f, 0x55555555); h.Color = 0; Link(&d, &h, &b, &f, 40 + bias); Link(&b, &d, &a, &c, 20 + bias); Link(&a, &b, 0, 0, 10 + bias);
    Link(&c, &b, 0, 0, 30 + bias); Link(&f, &d, &e, 0, 60 + bias); Link(&e, &f, 0, 0, 50 + bias); Link(&g, 0, 0, 0, 0); g_tree[0] = (long)&h; g_tree[1] = 6;
}
static void Empty() { Link(&h, 0, &h, &h, 0x55555555); h.Color = 0; g_tree[0] = (long)&h; g_tree[1] = 0; }
class CTCUnholyPower;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingCreatureBase;
template <class> class CIntelligentPointer;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThingCreatureBase> : public CBaseIntelligentPointer {  friend int __cdecl ::main(); };
class CTCUnholyPower { public: void CancelMove(); public: void FinishMove(); private: void ResetCreatureHitState(CIntelligentPointer<CThingCreatureBase> a0);  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', Item); --g_live; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('G', Item); return (CBaseObject*)Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)a0); Item = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0; Did('c'); ++g_live; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
void CTCUnholyPower::FinishMove() { Did('F', (long)this); }
void CTCUnholyPower::ResetCreatureHitState(CIntelligentPointer<CThingCreatureBase> a0) { Did('R', (long)this, a0.Item); CHECK(*(long*)&a0 != 0); }
int main()
{
    static long raw[0x20]; int k, n; W(raw, 0x78) = (long)&h; N* order[7] = { &a, &g, &b, &c, &d, &e, &f }; N* one[1] = { &d }; N* two[2] = { &d, &f }; N* four[4] = { &d, &c, &e, &f };
    for (k = 0; k < 5; ++k) {
        int count = 7; N** list = order; if (k == 1) { Empty(); count = 0; } else Build(0); Link(&g, &a, 0, 0, 12); if (k != 1) a.Right = &g;
        if (k == 2) { Link(&h, &d, &d, &d, 0); h.Color = 0; Link(&d, &h, 0, 0, 40); count = 1; list = one; } if (k == 3) { Link(&h, &d, &d, &f, 0); h.Color = 0; Link(&d, &h, 0, &f, 40); Link(&f, &d, 0, 0, 60); count = 2; list = two; }
        if (k == 4) { Link(&h, &d, &d, &f, 0); h.Color = 0; Link(&d, &h, 0, &f, 40); Link(&f, &d, &e, 0, 60); Link(&e, &f, &c, 0, 50); Link(&c, &e, 0, 0, 45); count = 4; list = four; }   // two steps to the left below the right side
        for (n = 0; n < count; ++n) list[n]->Value[1] = 0x100 + n; ((CTCUnholyPower*)raw)->CancelMove();
        for (n = 0; n < count; ++n) { long i = 0x100 + n; WAS 'c'); WAS 'G', i); WAS 's', i); WAS 'c'); WAS 'G', i); WAS 's', i); WAS 'R', (long)raw, i); WAS 'x', i); WAS 'x', i); } WAS 'F', (long)raw); END; CHECK(g_live == 0);
    }
    if (g_bad) { printf("00794d90 FAIL\n"); return 1; }
    printf("00794d90_TEST PASS\n");
    return 0;
}
