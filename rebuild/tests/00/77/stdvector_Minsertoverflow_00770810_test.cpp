// Behaviour test for 0x00770810 std::vector<std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::_M_insert_overflow, linked with the row's object: new room for size + max(size, fill): copies of the lists before the place, fill copies of the value, copies of the lists behind it (not with atEnd); then the old range is destroyed and its room freed.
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
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall DestroyRange(E* first, E* last, const char&) { LOG('R', first, last, 0); }
#pragma NAME("??$__destroy_aux@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@0ABU__false_type@0@@Z", "@DestroyRange@12")
#pragma NAME("?__destroy_aux@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@0ABU__false_type@1@@Z", "@DestroyRange@12")
extern "C" void __fastcall InsertOverflow(SVector* self, void*, E* place, const E& value, const char*, unsigned int fill, int atEnd);
#pragma NAME("@InsertOverflow@28", "?_M_insert_overflow@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@IAEXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@ABV32@ABU__false_type@2@I_N@Z")

int main()
{
    static E old[8]; E value; SVector v; value.Node = Make(7);
    for (int n = 0; n <= 5; ++n) for (int at = 0; at <= n; ++at) for (int fill = 1; fill <= 7; ++fill) for (int end = 0; end < 2; ++end) {
        g_case = n * 1000 + at * 100 + fill * 10 + end; g_calls = 0; int i;
        for (i = 0; i < 8; ++i) { old[i].Node = Make(10 + i); }
        v.Start = old; v.Finish = old + n; v.End = old + n;
        InsertOverflow(&v, 0, old + at, value, 0, fill, end);
        int size = at + fill + (end ? 0 : n - at), room = n + (n > fill ? n : fill);
        CHECK(v.Start != old && v.Finish == v.Start + size && v.End == v.Start + room && _msize(v.Start) == room * sizeof(E));
        CHECK(g_calls == 2 && IS(0, 'R', old, old + n, 0) && IS(1, 'F', old, 0, 0));      // the old range is destroyed, then its room freed
        for (i = 0; i < size; ++i) {
            int from = i < at ? 10 + i : i < at + fill ? 7 : 10 + i - fill; const SNode* source = from == 7 ? value.Node : old[from - 10].Node;
            CHECK(Holds(v.Start[i].Node, from) && v.Start[i].Node != source && (from % 4 == 0 || v.Start[i].Node->Next != source->Next));      // a list of its own
            for (int j = 0; j < i; ++j) CHECK(v.Start[i].Node != v.Start[j].Node);
        }
        for (i = 0; i < 8; ++i) CHECK(Holds(old[i].Node, 10 + i)); CHECK(Holds(value.Node, 7));
    }
    puts("00770810_TEST PASS");
    return 0;
}
