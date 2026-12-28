import os
B=os.environ['L']+'/r/C_MISSROWS_1/b/'
def w(a,head,sub,body):
    open(B+a+'.cpp','w').write('// Behaviour test for 0x%s, %s. It links the row\'s object.\n%s\n%s\n'%(a.upper(),head,sub,body.strip('\n')))
fin='    std::printf("%s_TEST PASS\\n");\n    return 0;\n}'
def F(a,c): return 'if (%s) { std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }'%(c,a)
anim='''struct Pool { int Unused; };
struct Animation { unsigned char Before[0x30]; Pool* Allocator; unsigned char After[0x48]; };
'''
a='00a4c1d0'; w(a,'C3DAnimation2::SetAllocationCapacity(capacity)','// The capacity goes to the memory pool of the animation, once; the animation itself does not change.\n//@T @SetAllocationCapacity@12 ?SetAllocationCapacity@C3DAnimation2@@QAEXK@Z\n//@S ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z @SetCapacity@12',anim+'''extern "C" void __fastcall SetAllocationCapacity(Animation* animation, int, unsigned long capacity);

static Pool* g_pool;
static unsigned long g_capacity;
static int g_calls;
extern "C" void __fastcall SetCapacity(Pool* pool, int, unsigned long capacity) { g_pool = pool; g_capacity = capacity; ++g_calls; }

int main()
{
    static const unsigned long values[4] = { 0, 1, 0x1234, 0xFFFFFFFF };
    for (int i = 0; i < 4; ++i) {
        Pool pool; Animation animation, same;
        std::memset(&animation, 0xCD, sizeof animation);
        animation.Allocator = &pool; same = animation;
        g_pool = 0; g_capacity = 77; g_calls = 0;
        SetAllocationCapacity(&animation, 0, values[i]);
        '''+F(a,'g_calls != 1 || g_pool != &pool || g_capacity != values[i] || std::memcmp(&animation, &same, sizeof same)')+'\n    }\n'+fin%a)
a='00a4c1e0'; w(a,'C3DAnimation2::GetAllocationSize()','// It gives the number of bytes that the memory pool of the animation counts as handed out; the animation itself does not change.\n//@T @GetAllocationSize@4 ?GetAllocationSize@C3DAnimation2@@QBEKXZ\n//@S ?CalculateMemoryAllocatedByClient@CSimpleMemoryPool@@QBEKXZ @ByClient@4\n//@S ?CalculateMemoryAllocatedByPool@CSimpleMemoryPool@@QBEKXZ @ByPool@4',anim+'''extern "C" unsigned long __fastcall GetAllocationSize(const Animation* animation);

static const Pool* g_pool;
static unsigned long g_size;
static int g_calls;
extern "C" unsigned long __fastcall ByClient(const Pool* pool) { g_pool = pool; ++g_calls; return g_size; }
extern "C" unsigned long __fastcall ByPool(const Pool*) { return g_size + 1; }   // the size of the whole blocks, used by Sizeof()

int main()
{
    static const unsigned long values[3] = { 0, 48, 0x12345678 };
    for (int i = 0; i < 3; ++i) {
        Pool pool; Animation animation, same;
        std::memset(&animation, 0xCD, sizeof animation);
        animation.Allocator = &pool; same = animation;
        g_pool = 0; g_size = values[i]; g_calls = 0;
        '''+F(a,'GetAllocationSize(&animation) != values[i] || g_calls != 1 || g_pool != &pool || std::memcmp(&animation, &same, sizeof same)')+'\n    }\n'+fin%a)
a='00a5c6b0'; w(a,'CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(data, size)','// A block over memory of somebody else: class table, the data and its size, one reference, not the owner, no next block.\n//@T @Construct@16 ??0CMemoryBlock@CSimpleMemoryPool@@QAE@PAEK@Z\n//@T _BlockTable ??_7CMemoryBlock@CSimpleMemoryPool@@6B@\n//@K ??2@YAPAXI@Z','''struct Block { const void* Table; long References; unsigned char* Data; bool OwnsData; unsigned long Size; Block* Next; unsigned long Behind; };
extern "C" Block* __fastcall Construct(Block* block, int, unsigned char* data, unsigned long size);
extern "C" const void* const BlockTable[];

int main()
{
    unsigned char memory[64];
    std::memset(memory, 0x5A, sizeof memory);
    for (int i = 0; i < 3; ++i) {
        Block block, want;
        std::memset(&block, 0xCD, sizeof block); want = block;
        unsigned char* data = i == 2 ? 0 : memory + i; unsigned long size = i * 32;
        want.Table = BlockTable; want.References = 1; want.Data = data; want.OwnsData = false; want.Size = size; want.Next = 0;
        '''+F(a,'Construct(&block, 0, data, size) != &block || std::memcmp(&block, &want, sizeof block)')+'\n    }\n    for (int k = 0; k < 64; ++k) '+F(a,'memory[k] != 0x5A')+'\n'+fin%a)
a='00a5c700'; w(a,'CSimpleMemoryPool::Free(data)','// The area in front of the data is marked free and becomes the first of the free areas; a null pointer does nothing.\n//@T @FreeArea@12 ?Free@CSimpleMemoryPool@@QAEXPAX@Z\n//@K ??2@YAPAXI@Z','''struct Area { unsigned long Size; Area* NextFree; long Status; long Fill; unsigned char Data[16]; };
struct Pool { unsigned char Before[0x14]; Area* FirstFree; unsigned char After[0x18]; };
extern "C" void __fastcall FreeArea(Pool* pool, int, void* data);

int main()
{
    static const int order[3] = { 1, 0, 2 };
    Area areas[3], sameAreas[3]; Pool pool, same;
    std::memset(areas, 0xCD, sizeof areas); std::memset(&pool, 0xCD, sizeof pool);
    pool.FirstFree = 0; same = pool; std::memcpy(sameAreas, areas, sizeof areas);
    FreeArea(&pool, 0, 0);
    '''+F(a,'std::memcmp(&pool, &same, sizeof pool) || std::memcmp(areas, sameAreas, sizeof areas)')+'''
    for (int i = 0; i < 3; ++i) {
        Area& area = sameAreas[order[i]];
        area.NextFree = same.FirstFree; area.Status = 'a'; same.FirstFree = &areas[order[i]];
        FreeArea(&pool, 0, areas[order[i]].Data);
        '''+F(a,'std::memcmp(&pool, &same, sizeof pool) || std::memcmp(areas, sameAreas, sizeof areas)')+'\n    }\n'+fin%a)
for a,c,n in (('0067f590','CPhysicalPrimitiveBase',0),('0067f5a0','CPhysicalPrimitiveMesh',0),('0067f6d0','CPhysicalPrimitiveSphere',1),('0067f730','CPhysicalPrimitiveCylinder',1)):
    w(a,'NHitLocations::%s::%s()'%(c,c),'// %s\n//@T @Construct@4 ??0%s@NHitLocations@@QAE@XZ\n//@T _PrimitiveTable ??_7%s@NHitLocations@@6B@\n//@K __purecall ??2@YAPAXI@Z'%('The class table is stored and the bone name is the empty one (index -1); nothing else is set.' if n else 'Only the class table is stored.',c,c),'''struct Primitive { const void* Table; long Words[5]; };
extern "C" Primitive* __fastcall Construct(Primitive* primitive);
extern "C" const void* const PrimitiveTable[];

int main()
{
    static const unsigned char fills[2] = { 0x00, 0xCD };
    for (int i = 0; i < 2; ++i) {
        Primitive primitive, want;
        std::memset(&primitive, fills[i], sizeof primitive); want = primitive;
        want.Table = PrimitiveTable;'''+(' want.Words[0] = -1;' if n else '')+'\n        '+F(a,'Construct(&primitive) != &primitive || std::memcmp(&primitive, &want, sizeof want)')+'\n    }\n'+fin%a)
a='00761b90'; w(a,'NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points)','// The owner is noted, the points are copied, the selected points are empty; then the up direction is worked out, on the finished object.\n//@T @Construct@16 ??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z\n//@T _TriangleTable ??_7CSubdivisionTriangle@NShape@@6B@\n//@S ??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@ABV01@@Z @CopyPoints@12\n//@S ?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ @GetUpDirection@4\n//@K _free __purecall ??2@YAPAXI@Z','''struct Vector { void *First, *Last, *End; };
struct Triangle { const void* Table; void* Owner; Vector Points, Selected; float Up[3]; unsigned long Behind; };
extern "C" Triangle* __fastcall Construct(Triangle* triangle, int, void* owner, const Vector* points);
extern "C" const void* const TriangleTable[];

static Triangle* g_triangle;
static const Vector* g_points;
static void* g_owner;
static int g_copies, g_ups, g_bad;
static char g_memory[64];
extern "C" Vector* __fastcall CopyPoints(Vector* to, int, const Vector* from)
{
    if (to != &g_triangle->Points || from != g_points || g_triangle->Owner != g_owner || g_ups) g_bad = 1;
    ++g_copies; to->First = g_memory; to->Last = to->End = g_memory + 36;
    return to;
}
extern "C" void __fastcall GetUpDirection(Triangle* triangle)
{
    if (triangle != g_triangle || g_copies != 1 || triangle->Table != TriangleTable || triangle->Selected.First || triangle->Selected.Last || triangle->Selected.End) g_bad = 1;
    ++g_ups; triangle->Up[0] = 1.0f; triangle->Up[1] = 2.0f; triangle->Up[2] = 3.0f;
}

int main()
{
    Triangle triangle, want; Vector points; int owner;
    std::memset(&triangle, 0xCD, sizeof triangle); std::memset(&points, 0x11, sizeof points); want = triangle;
    want.Table = TriangleTable; want.Owner = &owner; want.Points.First = g_memory; want.Points.Last = want.Points.End = g_memory + 36;
    want.Selected.First = want.Selected.Last = want.Selected.End = 0; want.Up[0] = 1.0f; want.Up[1] = 2.0f; want.Up[2] = 3.0f;
    g_triangle = &triangle; g_points = &points; g_owner = &owner;
    '''+F(a,'Construct(&triangle, 0, &owner, &points) != &triangle || g_bad || g_copies != 1 || g_ups != 1 || std::memcmp(&triangle, &want, sizeof want)')+'\n'+fin%a)
dsym='??$__destroy_aux@PAVCParticleEmitterInfo@NParticleEngine@@@std@@YIXPAVCParticleEmitterInfo@NParticleEngine@@0ABU__false_type@0@@Z'
rec='''struct Resource { const void* const* Table; long References; int Deleted; };   // what a record holds by a counted pointer
struct Record { Resource* Data; void* Bank; unsigned long Index; };
static int g_bad;
static void __fastcall Delete(Resource* resource) { if (resource->References) g_bad = 1; ++resource->Deleted; }
static void __fastcall Wrong(Resource*) { g_bad = 1; }
static const void* const g_table[3] = { (const void*)Wrong, (const void*)Delete, (const void*)Wrong };
static Resource g_resources[3];
static Resource* const g_order[8] = { &g_resources[0], &g_resources[1], &g_resources[0], 0, &g_resources[2], &g_resources[2], 0, &g_resources[1] };

static void Fill(Record* records, int count, int first)   // records that differ; some share a resource, some have none
{
    for (int i = 0; i < count; ++i) { Record r = { g_order[(first + i) % 8], &g_resources[i % 3].Deleted, 100 + first + i }; records[i] = r; if (r.Data) ++r.Data->References; }
}
static void Reset() { g_bad = 0; for (int i = 0; i < 3; ++i) { g_resources[i].Table = g_table; g_resources[i].References = g_resources[i].Deleted = 0; } }
static bool Counted(const Record* a, int na, const Record* b, int nb)   // every resource has one reference for each record that holds it, and one without any was deleted once
{
    for (int i = 0; i < 3; ++i) {
        int n = 0, k;
        for (k = 0; k < na; ++k) n += a[k].Data == &g_resources[i];
        for (k = 0; k < nb; ++k) n += b[k].Data == &g_resources[i];
        if (g_resources[i].References != n || g_resources[i].Deleted != (g_held[i] && !n)) return false;
    }
    return !g_bad;
}
'''.replace('static bool Counted','static bool g_held[3];\nstatic void Hold() { for (int i = 0; i < 3; ++i) g_held[i] = g_resources[i].References != 0; }\nstatic bool Counted')
a='00af1d70'; w(a,'std::__copy_ptrs for CParticleEmitterInfo','// Every record is assigned: the old resource loses a reference and is deleted with its last one, the new one gains one. The place behind the last record is given back.\n//@T @CopyRecords@16 ??$__copy_ptrs@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABU__false_type@0@@Z',rec+'''extern "C" Record* __fastcall CopyRecords(Record* first, Record* last, Record* result, const void* tag);

int main()
{
    for (int n = 0; n <= 5; ++n) for (int shift = 0; shift < 8; ++shift) {
        Record from[6], to[6], sameFrom[6], sameTo[6];
        Reset(); Fill(from, 6, 0); Fill(to, 6, shift); Hold();
        std::memcpy(sameFrom, from, sizeof from); std::memcpy(sameTo, to, sizeof to); std::memcpy(sameTo, from, n * sizeof(Record));
        '''+F(a,'CopyRecords(from, from + n, to, 0) != to + n')+'''
        '''+F(a,'std::memcmp(from, sameFrom, sizeof from) || std::memcmp(to, sameTo, sizeof to) || !Counted(from, 6, to, 6)')+'\n    }\n'+fin%a)
dst='''namespace NParticleEngine { class CParticleEmitterInfo; }
static Record *g_from, *g_to;
static int g_destroys;
namespace std {   // 0x00AF1D90, the function that the row calls to destroy records: a template, so the stand-in is a specialisation
struct __false_type;
template<class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
template<> void __fastcall __destroy_aux(NParticleEngine::CParticleEmitterInfo* first, NParticleEngine::CParticleEmitterInfo* last, const __false_type&)
{
    g_from = (Record*)first; g_to = (Record*)last; ++g_destroys;
    for (Record* r = g_from; r != g_to; ++r) if (r->Data && --r->Data->References == 0) Delete(r->Data);
}
}
struct Vector { Record *First, *Last, *End; };
'''
a='00af1e50'; w(a,'vector<CParticleEmitterInfo>::erase(first, last)','// The records behind the range move down, the ones left over at the end are destroyed, and the end moves; the place of the range is given back.\n//@T @Erase@16 ?erase@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEPAVCParticleEmitterInfo@NParticleEngine@@PAV34@0@Z\n//@K '+dsym,rec+dst+'''extern "C" Record* __fastcall Erase(Vector* vector, int, Record* first, Record* last);

int main()
{
    for (int size = 0; size <= 6; ++size) for (int i = 0; i <= size; ++i) for (int j = i; j <= size; ++j) {
        Record records[7], want[7]; Vector vector = { records, records + size, records + 7 }; int left = size - (j - i), k;
        Reset(); std::memset(records, 0xCD, sizeof records); Fill(records, size, 0); Hold();
        for (k = 0; k < left; ++k) want[k] = records[k < i ? k : k + j - i];
        g_destroys = 0;
        '''+F(a,'Erase(&vector, 0, records + i, records + j) != records + i || g_destroys != 1 || g_from != records + left || g_to != records + size')+'''
        '''+F(a,'vector.First != records || vector.Last != records + left || vector.End != records + 7 || std::memcmp(records, want, left * sizeof(Record)) || !Counted(records, left, 0, 0)')+'\n    }\n'+fin%a)
a='00af1fd0'; w(a,'vector<CParticleEmitterInfo>::clear()','// All records are destroyed and the vector is empty; its memory stays.\n//@T @Clear@4 ?clear@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEXXZ\n//@K '+dsym,rec+dst+'''extern "C" void __fastcall Clear(Vector* vector);

int main()
{
    for (int size = 0; size <= 7; ++size) {
        Record records[7]; Vector vector = { records, records + size, records + 7 };
        Reset(); std::memset(records, 0xCD, sizeof records); Fill(records, size, 0); Hold(); g_destroys = 0;
        Clear(&vector);
        '''+F(a,'g_destroys != 1 || g_from != records || g_to != records + size || vector.First != records || vector.Last != records || vector.End != records + 7 || !Counted(0, 0, 0, 0)')+'\n    }\n'+fin%a)
