// Test: _encodepart -- n/dim vectors are each matched to their best codebook entry and encoded; the encoded bit counts are summed.
#include <cstdio>
#include <cstring>
// ---- The row's own object, with the real search local_book_besterror 0x00CA02B0. Every vector must get the entry that is nearest by plain distance
// and keep only the difference to it; some entries have no codeword and may not be chosen.
namespace row {
struct Thresholds { float* Limits; long* Map; int QuantVals, ThreshVals; };
struct StaticBook { long Dim, Entries; long* Lengths; int MapType; long Min, Delta; int Quant, SequenceP; long* QuantList; void* Nearest; Thresholds* Tree; void* Pigeon; int Allocated; };
struct Book { long Dim, Entries, Used; const StaticBook* C; float* Values; unsigned* Codes; int* Index; char* Lengths; unsigned* First; int FirstLength, MaxLength; };
enum { DIM = 2, LEVELS = 5, ENTRIES = LEVELS * LEVELS, VECTORS = 40, MORE = 1 };
static int chosen[VECTORS + 2], count, wrong; static Book book; static int writer;
}
extern "C" int __fastcall _encodepart(void* opb, float* vec, int n, row::Book* book, long* acc);
extern "C" int __fastcall vorbis_book_encode(row::Book* b, int entry, void* opb)
{ if (b != &row::book || opb != &row::writer || row::count > row::VECTORS) { ++row::wrong; return 0; } row::chosen[row::count++] = entry; return entry + 1; }
namespace row {
static bool RowObject()
{
    float limits[LEVELS - 1] = { -1.5f, -0.5f, 0.5f, 1.5f }, values[ENTRIES * DIM], vec[VECTORS * DIM + MORE], was[VECTORS * DIM + MORE]; long map[LEVELS] = { 4, 3, 2, 1, 0 }, lengths[ENTRIES], i, v; int bits = 0;
    Thresholds tree = { limits, map, LEVELS, LEVELS }; StaticBook s; std::memset(&s, 0, sizeof s); std::memset(&book, 0, sizeof book);
    s.Dim = book.Dim = DIM; s.Entries = book.Entries = ENTRIES; s.Lengths = lengths; s.Tree = &tree; book.C = &s; book.Values = values;
    for (i = 0; i < ENTRIES; ++i) { values[i * 2] = 2.0f - i % LEVELS; values[i * 2 + 1] = 2.0f - i / LEVELS; lengths[i] = i % 7 == 3 || i == 0 ? 0 : 1 + i % 4; }
    for (i = 0; i < VECTORS * DIM + MORE; ++i) was[i] = vec[i] = ((i * 37 + i / 9 * 11) % 101) / 101.0f * 5.0f - 2.5f;
    int got = _encodepart(&writer, vec, VECTORS * DIM + MORE, &book, 0);
    for (v = 0; v < VECTORS; ++v) {
        int best = -1; double least = 0;
        for (i = 0; i < ENTRIES; ++i) { double x = was[v * 2] - values[i * 2], y = was[v * 2 + 1] - values[i * 2 + 1], d = x * x + y * y; if (lengths[i] > 0 && (best < 0 || d < least)) { best = i; least = d; } }
        if (chosen[v] != best || vec[v * 2] != was[v * 2] - values[best * 2] || vec[v * 2 + 1] != was[v * 2 + 1] - values[best * 2 + 1]) return false;
        bits += best + 1;
    }
    return !wrong && count == VECTORS && got == bits && vec[VECTORS * DIM] == was[VECTORS * DIM];     // the value behind the last whole vector stays
}
}

// ---- the model
namespace model {
struct codebook { int dim; };
static int g_entries[8]; static int g_n = 0;
static int local_book_besterror(codebook* b, float* a) { return (int)a[0] + b->dim; }
static int vorbis_book_encode(codebook*, int entry, void*) { g_entries[g_n++] = entry; return entry + 1; }
static int _encodepart(void* opb, float* vec, int n, codebook* book, int*) {
    int i, bits = 0; int dim = book->dim; int step = n / dim;
    for (i = 0; i < step; i++) { int entry = local_book_besterror(book, vec + i * dim); bits += vorbis_book_encode(book, entry, opb); }
    return bits; }
static int Model()
{
    float vec[7] = { 1, 9, 3, 9, 5, 9, 7 }; codebook book; book.dim = 2;
    int bits = _encodepart(0, vec, 7, &book, 0);
    bool ok = g_n == 3 && g_entries[0] == 3 && g_entries[1] == 5 && g_entries[2] == 7 && bits == 18;
    std::printf(ok ? "00ca0620_TEST PASS\n" : "00ca0620_TEST FAIL\n");
    return ok ? 0 : 1;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00ca0620_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
