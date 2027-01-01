// Test for _tr_flush_block (0x00C057D0, zlib 1.2.1 trees.c): with level > 0 an unknown s->data_type is classified first
// (binary when bin_freq > ascii_freq/4 over the literal tree), the block lengths are (opt_len+3+7)>>3 and
// (static_len+3+7)>>3 with the smaller kept; level 0 uses stored_len+5. The block is stored when stored_len+4 fits and a
// buffer exists, else sent with the static trees when they are no longer, else with the dynamic trees; eof winds up.
#include <cstdio>
enum { Z_BINARY = 0, Z_ASCII = 1, Z_UNKNOWN = 2 };
enum { STORED = 0, STATIC = 1, DYNAMIC = 2 };
struct State { int level; unsigned char data_type; unsigned short freq[256]; unsigned long opt_len, static_len; int windup; int resets; };
static void set_data_type(State* s)
{
    int n = 0; unsigned ascii_freq = 0, bin_freq = 0;
    while (n < 7)   bin_freq += s->freq[n++];
    while (n < 128) ascii_freq += s->freq[n++];
    while (n < 256) bin_freq += s->freq[n++];
    s->data_type = (unsigned char)(bin_freq > (ascii_freq >> 2) ? Z_BINARY : Z_ASCII);
}
static int tr_flush_block(State* s, const char* buf, unsigned long stored_len, int eof)
{
    unsigned long opt_lenb, static_lenb; int kind;
    if (s->level > 0) {
        if (s->data_type == Z_UNKNOWN) set_data_type(s);
        opt_lenb = (s->opt_len + 3 + 7) >> 3;
        static_lenb = (s->static_len + 3 + 7) >> 3;
        if (static_lenb <= opt_lenb) opt_lenb = static_lenb;
    } else {
        opt_lenb = static_lenb = stored_len + 5;
    }
    if (stored_len + 4 <= opt_lenb && buf != 0) kind = STORED;
    else if (static_lenb == opt_lenb) kind = STATIC;
    else kind = DYNAMIC;
    ++s->resets;
    if (eof) ++s->windup;
    return kind;
}
static State Make(int level) { State s; s.level = level; s.data_type = Z_UNKNOWN; for (int i = 0; i < 256; ++i) s.freq[i] = 0; s.opt_len = s.static_len = 0; s.windup = s.resets = 0; return s; }
// The row's own object: 96 streams of one to four blocks go through _tr_init, _tr_align and _tr_flush_block. The blocks are literals of few and of many values,
// matches of all lengths and distances, counts that grow like Fibonacci numbers (a code would be longer than 15 bits) and empty blocks; every seventh stream has
// level 0, a quarter of the blocks has no buffer. g_want holds a hash of the bytes, the data type and last_eob_len that the functions of Fable.exe
// (0x00C051C0, 0x00C055D0, 0x00C057D0) give for the same streams; those bytes unpack to the data.
extern "C" void __cdecl _tr_init(void* s);
extern "C" void __cdecl _tr_align(void* s);
extern "C" void __cdecl _tr_flush_block(void* s, char* buf, unsigned long stored_len, int eof);
static const unsigned g_want[96] = {
    0x57ebcfec,0xfcebf987,0x3827eb99,0x903cbf25,0x8c4ec23c,0x8f764775,0x93383414,0xa2346b6e,
    0x03bfd86a,0x89b4c470,0x5fe5c457,0x1627987d,0x06400c26,0xa983322a,0x284e5793,0x9ad0ea9b,
    0x4648b7dc,0xbceb39d6,0x696a35e2,0x1f9639fa,0x9d1358aa,0xdc65b3f7,0x743bdf02,0x34ae0a11,
    0x1c1c77e9,0x2f0b6303,0xfa7a8515,0x28ff8b48,0xd7c63ec0,0xfe522161,0x5d3c8509,0x0ce39cde,
    0xfca6399a,0x968a0305,0x6012b871,0x87a42481,0x67ef4580,0xe1e88a94,0x6ccb5461,0xf8a77a63,
    0x5289a1c5,0x1d7ad65e,0xcec9da0c,0xd05db08c,0x87ead3ff,0x6744746d,0xe4cd99ae,0xe906c559,
    0xdd4177c4,0xd142f9b6,0x5dc95268,0xda530d62,0x51f5c01e,0x6770fbb8,0xe6893c92,0xbd2ba609,
    0xe6d46aa6,0x150bcfa9,0xb187ae74,0x4d501217,0x20fd0b57,0x8f2a0b40,0x6b418eb7,0x32447b3c,
    0x5c5e3644,0x273f04b2,0x9eee14b4,0x07dc7f79,0xdea6d5e8,0x5aec7fb7,0xd05e034d,0xfebf8a1a,
    0x8ed7e072,0xc2706e59,0x0fef47e9,0x23dbc6ad,0x97a5b83e,0x09fd3112,0x1a82d91c,0x0e4e8329,
    0xaf5aa168,0x552d9329,0x03fa48c9,0xed1dc29a,0x07dc7f79,0x0fc8c952,0x38ff2b0c,0x4c1c5299,
    0xb5ebbbf4,0x6417a224,0x4869cbe5,0x82072cac,0x0d0e8b99,0xed11e71d,0xa514cd29,0x33fcde70 };
static unsigned g_state[0x16b8 / 4];                                          // deflate_state of zlib 1.2.1
static unsigned char g_data[0x80000], g_out[0x80000], g_lits[0x5000];
static unsigned short g_dists[0x5000];
static unsigned g_seed, g_len, g_syms;
static unsigned& Word(int offset) { return g_state[offset / 4]; }
static unsigned char* Bytes() { return (unsigned char*)g_state; }
static unsigned Random() { g_seed = g_seed * 1103515245u + 12345u; return g_seed >> 16 & 0x7fff; }
static int CodeOf(const int* base, int count, int value) { int i = count - 1; while (base[i] > value) --i; return i; }
static void Symbol(unsigned dist, unsigned lc)                                // what _tr_tally does
{
    static const int lengths[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const int distances[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    unsigned short* tree = (unsigned short*)(Bytes() + 0x8c);
    g_dists[g_syms] = (unsigned short)dist; g_lits[g_syms++] = (unsigned char)lc;
    if (dist == 0) { ++tree[2 * lc]; g_data[g_len++] = (unsigned char)lc; return; }
    ++tree[2 * (257 + CodeOf(lengths, 29, lc + 3))]; ++tree[2 * (573 + CodeOf(distances, 30, dist))];
    for (unsigned i = 0; i < lc + 3; ++i, ++g_len) g_data[g_len] = g_data[g_len - dist];
}
static void Block(unsigned mode, unsigned count)
{
    g_syms = 0;
    if (mode == 3) { unsigned a = 1, b = 2; for (int k = 0; k < 18; ++k) { for (unsigned i = 0; i < a; ++i) Symbol(0, 33 + k); unsigned c = a + b; a = b; b = c; } return; }
    if (mode == 4) return;
    for (unsigned i = 0; i < count; ++i) {
        unsigned q = Random();
        if (mode == 0) Symbol(0, 97 + q % 5);
        else if (mode == 1) Symbol(0, q >> 3 & 255);
        else if (q % 3 && g_len > 300) {
            unsigned length = 3 + (q % 8 == 0 ? Random() % 256 : Random() % 9), reach = g_len < 32768 ? g_len : 32768;
            if (!(q % 2) && reach > 40) reach = 40;
            unsigned dist = 1 + Random() % reach;
            Symbol(count < 13 && q % 2 ? reach : dist, length - 3);          // the longest distance in a short block: a static code
        } else Symbol(0, 32 + (q >> 4) % (q % 5 ? 90 : 200));
    }
}
static unsigned Hash(unsigned h, const unsigned char* p, unsigned n) { while (n--) h = (h ^ *p++) * 16777619u; return h; }
static unsigned Stream(unsigned k)
{
    unsigned i; for (i = 0; i < sizeof(g_state); ++i) Bytes()[i] = 0x33;
    g_seed = k * 7919 + 1; g_len = 0;
    Word(8) = (unsigned)g_out; Word(0x14) = 0; Bytes()[0x1c] = 2; Word(0x7c) = k % 7 == 3 ? 0 : 6; Word(0x1690) = (unsigned)g_lits; Word(0x169c) = (unsigned)g_dists;
    _tr_init(g_state);
    unsigned blocks = 1 + Random() % 4; if (k >= 88) blocks = 4;             // the last eight: a short block behind 32K of data
    for (unsigned b = 0; b < blocks; ++b) {
        unsigned mode = Random() % 5, count = 1 + Random() % 3000;
        if (Random() % 3 == 0 || k >= 88) count = 1 + count % 12;
        if (k >= 88) mode = b == 3 ? 2 : 3;
        unsigned align = Random() % 3, bare = Random() % 4, start = g_len;
        Block(mode, count); Word(0x1698) = g_syms;
        if (align == 0) _tr_align(g_state);
        _tr_flush_block(g_state, bare ? (char*)g_data + start : 0, g_len - start, b == blocks - 1);
    }
    return Hash(Hash(Hash(2166136261u, g_out, Word(0x14)), Bytes() + 0x1c, 1), Bytes() + 0x16ac, 4);
}
int main()
{
    for (unsigned k = 0; k < 96; ++k) if (Stream(k) != g_want[k]) { std::printf("00c057d0_TEST FAIL stream %u\n", k); return 1; }
    char buf[4]; State s = Make(6);
    s.freq['a'] = 100; s.freq[200] = 10; s.opt_len = 800; s.static_len = 900;
    if (tr_flush_block(&s, buf, 200, 0) != DYNAMIC || s.data_type != Z_ASCII || s.windup != 0) { std::printf("00c057d0_TEST FAIL\n"); return 1; }
    s = Make(6); s.freq[0] = 30; s.freq['a'] = 100; s.opt_len = 800; s.static_len = 700;
    if (tr_flush_block(&s, buf, 200, 1) != STATIC || s.data_type != Z_BINARY || s.windup != 1) { std::printf("00c057d0_TEST FAIL\n"); return 1; }
    s = Make(6); s.data_type = Z_ASCII; s.freq[0] = 1000; s.opt_len = 8000; s.static_len = 9000;
    if (tr_flush_block(&s, buf, 100, 0) != STORED || s.data_type != Z_ASCII) { std::printf("00c057d0_TEST FAIL\n"); return 1; }
    if (tr_flush_block(&s, 0, 100, 0) != DYNAMIC) { std::printf("00c057d0_TEST FAIL\n"); return 1; }
    s = Make(0);
    if (tr_flush_block(&s, buf, 50, 1) != STORED || s.data_type != Z_UNKNOWN || tr_flush_block(&s, 0, 50, 0) != STATIC || s.resets != 2) { std::printf("00c057d0_TEST FAIL\n"); return 1; }
    std::printf("00c057d0_TEST PASS\n");
    return 0;
}