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
