// Behaviour test for 0x00AF1D70, std::__copy_ptrs for CParticleEmitterInfo. It links the row's object.
// Every record is assigned: the old resource loses a reference and is deleted with its last one, the new one gains one. The place behind the last record is given back.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@CopyRecords@16=??$__copy_ptrs@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABU__false_type@0@@Z")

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
extern "C" Record* __fastcall CopyRecords(Record* first, Record* last, Record* result, const void* tag);

int main()
{
    for (int n = 0; n <= 5; ++n) for (int shift = 0; shift < 8; ++shift) {
        Record from[6], to[6], sameFrom[6], sameTo[6];
        Reset(); Fill(from, 6, 0); Fill(to, 6, shift); Hold();
        std::memcpy(sameFrom, from, sizeof from); std::memcpy(sameTo, to, sizeof to); std::memcpy(sameTo, from, n * sizeof(Record));
        if (CopyRecords(from, from + n, to, 0) != to + n) { std::printf("00af1d70_TEST FAIL line %d\n", __LINE__); return 1; }
        if (std::memcmp(from, sameFrom, sizeof from) || std::memcmp(to, sameTo, sizeof to) || !Counted(from, 6, to, 6)) { std::printf("00af1d70_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00af1d70_TEST PASS\n");
    return 0;
}
