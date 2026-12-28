import os
B=os.environ['L']+'/r/C_SCENEGRID_1/b/'
G='V?$CCountedPointer@VCEngineSceneGrid@@@@'; V='?$vector@'+G.replace('V?','V?',1)+'V?$allocator@'+G+'@std@@@std@@'
PRE='''struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
DECL

static int g_objects[8], g_deleted[8], g_infoFrees[8], g_bad;     // somebody else holds the objects 0 to 5 once; 6 and 7 belong to the pointers of the test alone
static Info g_infos[8];
static void __fastcall DeleteObject(void* data) { for (int i = 0; i < 8; ++i) if (data == &g_objects[i]) { ++g_deleted[i]; return; } g_bad = 1; }
void operator delete(void* block) { for (int i = 0; i < 8; ++i) if (block == &g_infos[i]) { ++g_infoFrees[i]; return; } }
static void Start()
{
    g_bad = 0;
    for (int i = 0; i < 8; ++i) { Info info = { i < 6, DeleteObject, &g_objects[i] }; g_infos[i] = info; g_deleted[i] = g_infoFrees[i] = 0; }
}
static void Set(Pointer& pointer, int id) { pointer.Data = id < 0 ? 0 : &g_objects[id]; pointer.Count = id < 0 ? 0 : &g_infos[id]; if (id >= 0) ++g_infos[id].References; }
static bool Is(const Pointer& pointer, int id) { return id < 0 ? !pointer.Data && !pointer.Count : pointer.Data == &g_objects[id] && pointer.Count == &g_infos[id]; }
// The pointers have the ids given, every count is the number of its holders, and an object nobody holds any more was deleted once, with its counter. `before` are the ids that were held at the start.
static bool Right(const Pointer* pointers, const int* ids, int count, const int* before, int countBefore, int value)
{
    int held[8] = { 1, 1, 1, 1, 1, 1, 0, 0 }, had[8] = { 0 };
    for (int i = 0; i < countBefore; ++i) if (before[i] >= 0) had[before[i]] = 1;
    if (value >= 0) { ++held[value]; had[value] = 1; }
    for (int i = 0; i < count; ++i) { if (!Is(pointers[i], ids[i])) return false; if (ids[i] >= 0) ++held[ids[i]]; }
    for (int i = 0; i < 8; ++i) {
        int gone = had[i] && !held[i];
        if (g_deleted[i] != gone || g_infoFrees[i] != gone || (!gone && g_infos[i].References != (unsigned long)held[i])) return false;
    }
    return !g_bad;
}
static bool Raw(const void* memory, int count) { for (int i = 0; i < count; ++i) if (static_cast<const unsigned char*>(memory)[i] != 0xCD) return false; return true; }
'''
def w(a,what,note,sym,decl,body,extra=''):
    t='// Behaviour test for 0x%s, %s. It links the row\'s object.\n// %s\n//@T %s\n//@K _malloc _free ??3@YAXPAX@Z\n'%(a.upper(),what,note,sym)
    t+=PRE.replace('DECL',decl)+extra+body.strip('\n').replace('END','    std::printf("%s_TEST PASS\\n");\n    return 0;\n}'%a).replace('FAILS','{ std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }'%a)+'\n'
    open(B+a+'.cpp','w').write(t)
w('00b96760','std::fill of counted pointers','Every pointer of the range holds the value afterwards, no other one changes, and what the range held is let go.','@Fill@12 ??$fill@PA'+G+'V1@@std@@YIXPA'+G+'0ABV1@@Z',
'extern "C" void __fastcall Fill(Pointer* first, Pointer* last, const Pointer* value);','''
int main()
{
    static const int start[6] = { 6, 0, -1, 1, 7, 3 }, values[3] = { -1, 3, 4 };
    for (int v = 0; v < 3; ++v) for (int first = 0; first <= 6; ++first) for (int last = first; last <= 6; ++last) {
        Pointer pointers[6], value; int ids[6];
        Start();
        for (int i = 0; i < 6; ++i) { Set(pointers[i], start[i]); ids[i] = i >= first && i < last ? values[v] : start[i]; }
        Set(value, values[v]);
        Fill(pointers + first, pointers + last, &value);
        if (!Is(value, values[v]) || !Right(pointers, ids, 6, start, 6, values[v])) FAILS
    }
END''')
w('00b96150','std::uninitialized_fill_n of counted pointers','n copies of the value are made in raw memory; the memory behind them is not touched; the end is returned.','@FillN@12 ??$uninitialized_fill_n@PA'+G+'IV1@@std@@YIPA'+G+'PAV1@IABV1@@Z',
'extern "C" Pointer* __fastcall FillN(Pointer* first, unsigned int count, const Pointer* value);','''
int main()
{
    for (int v = -1; v < 8; ++v) for (int count = 0; count <= 6; ++count) {
        Pointer pointers[7], value; int ids[7];
        Start(); std::memset(pointers, 0xCD, sizeof pointers); Set(value, v);
        for (int i = 0; i < count; ++i) ids[i] = v;
        if (FillN(pointers, count, &value) != pointers + count) FAILS
        if (!Right(pointers, ids, count, 0, 0, v) || !Raw(pointers + count, (7 - count) * sizeof(Pointer))) FAILS
    }
END''')
w('00b95f60','std::__uninitialized_copy of counted pointers','The range is copied into raw memory; it stays as it is, each object has one holder more; the memory behind the copy is not touched; the end is returned.','@Copy@16 ??$__uninitialized_copy@PA'+G+'PAV1@@std@@YIPA'+G+'PAV1@00ABU__false_type@0@@Z',
'extern "C" Pointer* __fastcall Copy(const Pointer* first, const Pointer* last, Pointer* result, const char* tag);','''
int main()
{
    static const int start[6] = { 6, 0, -1, 0, 7, 3 };
    for (int first = 0; first <= 6; ++first) for (int last = first; last <= 6; ++last) {
        Pointer both[13]; int ids[12]; char tag = 0;       // the source, then the memory for the copy
        Start(); std::memset(both, 0xCD, sizeof both);
        for (int i = 0; i < 6; ++i) { Set(both[i], start[i]); ids[i] = start[i]; }
        int count = last - first;
        for (int i = 0; i < count; ++i) ids[6 + i] = start[first + i];
        if (Copy(both + first, both + last, both + 6, &tag) != both + 6 + count) FAILS
        if (!Right(both, ids, 6 + count, start, 6, -1) || !Raw(both + 6 + count, (7 - count) * sizeof(Pointer))) FAILS
    }
END''')
w('00b96280','std::__copy_backward of counted pointers','The range is assigned so that it ends at `result`, also where the two ranges overlap; the start of the copy is returned; what the pointers held before is let go.','@CopyBackward@20 ??$__copy_backward@PA'+G+'PAV1@H@std@@YIPA'+G+'PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z',
'extern "C" Pointer* __fastcall CopyBackward(Pointer* first, Pointer* last, Pointer* result, const char* tag, int*);','''
int main()
{
    static const int start[7] = { 0, 6, -1, 1, 2, 7, 3 };
    for (int first = 0; first <= 7; ++first) for (int last = first; last <= 7; ++last) for (int result = last; result <= 7; ++result) {
        Pointer pointers[7]; int ids[7]; char tag = 0;
        Start();
        for (int i = 0; i < 7; ++i) { Set(pointers[i], start[i]); ids[i] = start[i]; }
        int target = result - (last - first);
        for (int i = 0; i < last - first; ++i) ids[target + i] = start[first + i];
        if (CopyBackward(pointers + first, pointers + last, pointers + result, &tag, 0) != pointers + target) FAILS
        if (!Right(pointers, ids, 7, start, 7, -1)) FAILS
    }
END''')
FREE='''
#include <malloc.h>
static Pointer g_block[10];
static int g_blockFrees;
extern "C" void __cdecl free(void* block) { if (block == g_block) ++g_blockFrees; }
'''
w('00b97e90','vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert','Every size up to five, every position, up to four copies, with room for none to four: the sequence is right, no reference is lost or left over, and the block changes only where the room is too small. The value may stand in the array itself.','@FillInsert@20 ?_M_fill_insert@'+V+'QAEXPA'+G+'IABV3@@Z',
'struct Vector { Pointer* First; Pointer* Last; Pointer* End; };\nextern "C" void __fastcall FillInsert(Vector* vector, int, Pointer* position, unsigned int count, const Pointer* value);','''
int main()
{
    static const int start[5] = { 6, 0, -1, 1, 7 };
    for (int size = 0; size <= 5; ++size) for (int room = 0; room <= 4; ++room) for (int at = 0; at <= size; ++at) for (int count = 0; count <= 4; ++count) for (int v = -2; v < size; ++v) {
        Pointer value; int ids[9], held = v == -2 ? 3 : -1, id = v < 0 ? held : start[v];     // v: an object of its own, an empty pointer, or the element v
        Start(); g_blockFrees = 0; std::memset(g_block, 0xCD, sizeof g_block); Set(value, held);
        for (int i = 0; i < size; ++i) Set(g_block[i], start[i]);
        for (int i = 0; i < size + count; ++i) ids[i] = i < at ? start[i] : i < at + count ? id : start[i - count];
        Vector vector = { g_block, g_block + size, g_block + size + room };
        FillInsert(&vector, 0, g_block + at, count, v < 0 ? &value : g_block + v);
        bool grows = count > room;
        if ((vector.First != g_block) != grows || g_blockFrees != grows || vector.Last - vector.First != size + count) FAILS
        if (vector.End - vector.First != (grows ? size + (size > count ? size : count) : size + room)) FAILS
        if (!Right(vector.First, ids, size + count, start, size, held)) FAILS
        if (!grows && !Raw(g_block + size + count, (10 - size - count) * sizeof(Pointer))) FAILS
    }
END''',FREE)
w('00b97cb0','vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow','The array moves to a new block with room for twice its size, or for the copies if they are more; the old block is freed once, or not at all when there was none. With `atend` the elements behind the position are not copied.','@InsertOverflow@28 ?_M_insert_overflow@'+V+'IAEXPA'+G+'ABV3@ABU__false_type@2@I_N@Z',
'struct Vector { Pointer* First; Pointer* Last; Pointer* End; };\nextern "C" void __fastcall InsertOverflow(Vector* vector, int, Pointer* position, const Pointer* value, const char* tag, unsigned int count, bool atEnd);','''
int main()
{
    static const int start[5] = { 6, 0, -1, 1, 7 };
    for (int size = 0; size <= 5; ++size) for (int at = 0; at <= size; ++at) for (int count = 1; count <= 6; ++count) for (int end = 0; end < 2; ++end) {
        Pointer value; int ids[11]; char tag = 0;
        Start(); g_blockFrees = 0; std::memset(g_block, 0xCD, sizeof g_block); Set(value, 3);
        for (int i = 0; i < size; ++i) Set(g_block[i], start[i]);
        int total = end ? at + count : size + count, length = size + (size > count ? size : count);
        for (int i = 0; i < total; ++i) ids[i] = i < at ? start[i] : i < at + count ? 3 : start[i - count];
        Pointer* block = size ? g_block : 0;
        Vector vector = { block, block + size, block + size };
        InsertOverflow(&vector, 0, block + at, &value, &tag, count, end != 0);
        if (vector.First == g_block || g_blockFrees != (size != 0) || vector.Last - vector.First != total || vector.End - vector.First != length) FAILS
        if (_msize(vector.First) < length * sizeof(Pointer) || !Right(vector.First, ids, total, start, size, 3)) FAILS
    }
END''',FREE)
