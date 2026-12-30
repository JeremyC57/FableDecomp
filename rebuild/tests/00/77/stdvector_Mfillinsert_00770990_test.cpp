// Behaviour test for 0x00770990 std::vector<std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::_M_fill_insert, linked with the row's object: n copies of the value stand from the place on, everything behind it has moved up; with room for them in place, else by _M_insert_overflow. The value may be an element of the vector itself.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SNode { SNode* Next; SNode* Prev; float Data[7]; };                // 0x24 bytes: a trail entry between its two links
struct SList { SNode* Node; };
static SNode* NewNode() { SNode* n = (SNode*)malloc(sizeof(SNode)); n->Next = n->Prev = n; return n; }
static void Add(SNode* head, float x) { SNode* n = NewNode(); for (int i = 0; i < 7; ++i) n->Data[i] = x + i; n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; }
static SNode* Make(int tag) { SNode* head = NewNode(); for (int i = 0; i < tag % 4; ++i) Add(head, tag * 10.0f + i); return head; }                 // the list of a tag: 0 to 3 entries
static bool Holds(const SNode* head, int tag)
{
    const SNode* n = head->Next; const SNode* before = head;
    for (int i = 0; i < tag % 4; ++i) { if (n == head || n->Prev != before) return false; for (int k = 0; k < 7; ++k) if (n->Data[k] != tag * 10.0f + i + k) return false; before = n; n = n->Next; }
    return n == head && head->Prev == before;
}
typedef SList E;
struct SVector { E* Start; E* Finish; E* End; };
static SNode* Copy(const SNode* head) { SNode* n = NewNode(); for (const SNode* p = head->Next; p != head; p = p->Next) Add(n, p->Data[0]); return n; }
static int Length(const SNode* head) { int n = 0; for (const SNode* p = head->Next; p != head; p = p->Next) ++n; return n; }
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall DestroyList(SList* self) { LOG('~', self, self->Node, 0); }
#pragma NAME("??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ", "@DestroyList@4")
extern "C" void __fastcall DestroyRange(E* first, E* last, const char&) { LOG('R', first, last, 0); }
#pragma NAME("??$__destroy_aux@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@0ABU__false_type@0@@Z", "@DestroyRange@12")
#pragma NAME("?__destroy_aux@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@0ABU__false_type@1@@Z", "@DestroyRange@12")
extern "C" E* __fastcall CopyBackward(E* first, E* last, E* to, const char&) { LOG('B', first, last, to); while (last != first) (--to)->Node = Copy((--last)->Node); return to; }     // assigns the lists from the last to the first
#pragma NAME("??$__copy_backward_ptrs@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@PAV12@@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@PAV10@00ABU__false_type@0@@Z", "@CopyBackward@16")
#pragma NAME("?__copy_backward_ptrs@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@PAV21@00ABU__false_type@1@@Z", "@CopyBackward@16")
extern "C" void __fastcall Fill(E* first, E* last, const E& value) { LOG('L', first, last, Length(value.Node)); for (; first != last; ++first) first->Node = Copy(value.Node); }
#pragma NAME("??$fill@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V12@@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@0ABV10@@Z", "@Fill@12")
#pragma NAME("?fill@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@0ABV21@@Z", "@Fill@12")
extern "C" void __fastcall FillInsert(SVector* self, void*, E* place, unsigned int n, const E& value);
#pragma NAME("@FillInsert@20", "?_M_fill_insert@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@IABV32@@Z")

int main()
{
    SVector v; SList value; int i;
    for (int n = 0; n <= 5; ++n) for (int cap = n; cap <= 9; ++cap) for (int at = 0; at <= n; ++at) for (int k = 0; k <= 5; ++k) for (int self = 0; self < 2; ++self) {
        if (self && at == n) continue;
        g_case = n * 10000 + cap * 1000 + at * 100 + k * 10 + self; g_calls = 0; value.Node = Make(7);
        E* a = (E*)malloc(12 * sizeof(E)); for (i = 0; i < 12; ++i) a[i].Node = i < n ? Make(10 + i) : 0;
        v.Start = a; v.Finish = a + n; v.End = a + cap; int tag = self ? 10 + at : 7;
        FillInsert(&v, 0, a + at, k, self ? a[at] : value);
        bool grow = cap - n < k; int behind = n - at;
        CHECK(v.Finish == v.Start + n + k && v.End == v.Start + (grow ? n + (n > k ? n : k) : cap) && (v.Start == a) == !grow);
        for (i = 0; i < n + k; ++i) CHECK(Holds(v.Start[i].Node, i < at ? 10 + i : i < at + k ? tag : 10 + i - k));
        for (i = 0; i < n + k; ++i) for (int j = 0; j < i; ++j) CHECK(v.Start[i].Node != v.Start[j].Node);
        for (i = v.End - v.Start; !grow && i < 12; ++i) CHECK(a[i].Node == 0);
        if (k == 0) CHECK(g_calls == 0);
        else if (grow) CHECK(g_calls == 2 && IS(0, 'R', a, a + n, 0) && IS(1, 'F', a, 0, 0));
        else if (behind > k) CHECK(g_calls == 3 && IS(0, 'B', a + at, a + n - k, a + n) && IS(1, 'L', a + at, a + at + k, tag % 4) && g_call[2].What == '~');
        else CHECK(g_calls == 2 && IS(0, 'L', a + at, a + n, tag % 4) && g_call[1].What == '~');
    }
    puts("00770990_TEST PASS");
    return 0;
}
