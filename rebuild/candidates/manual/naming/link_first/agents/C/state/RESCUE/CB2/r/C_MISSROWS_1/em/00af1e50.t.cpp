// Behaviour test for 0x00AF1E50, vector<CParticleEmitterInfo>::erase(first, last). It links the row's object.
// The records behind the range move down, the ones left over at the end are destroyed, and the end moves; the place of the range is given back.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Erase@16=?erase@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEPAVCParticleEmitterInfo@NParticleEngine@@PAV34@0@Z")
#pragma comment(linker, "/alternatename:?Close@CBankFile@@UAEXXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Resource { const void* const* Table; long References; int Deleted; };   // what a record holds by a counted pointer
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
static bool g_held[3];
static void Hold() { for (int i = 0; i < 3; ++i) g_held[i] = g_resources[i].References != 0; }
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
namespace NParticleEngine { class CParticleEmitterInfo; }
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
extern "C" Record* __fastcall Erase(Vector* vector, int, Record* first, Record* last);

int main()
{
    for (int size = 0; size <= 6; ++size) for (int i = 0; i <= size; ++i) for (int j = i; j <= size; ++j) {
        Record records[7], want[7]; Vector vector = { records, records + size, records + 7 }; int left = size - (j - i), k;
        Reset(); std::memset(records, 0xCD, sizeof records); Fill(records, size, 0); Hold();
        for (k = 0; k < left; ++k) want[k] = records[k < i ? k : k + j - i];
        g_destroys = 0;
        if (Erase(&vector, 0, records + i, records + j) != records + i || g_destroys != 1 || g_from != records + left || g_to != records + size) { std::printf("00af1e50_TEST FAIL line %d\n", __LINE__); return 1; }
        if (vector.First != records || vector.Last != records + left || vector.End != records + 7 || std::memcmp(records, want, left * sizeof(Record)) || !Counted(records, left, 0, 0)) { std::printf("00af1e50_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00af1e50_TEST PASS\n");
    return 0;
}
