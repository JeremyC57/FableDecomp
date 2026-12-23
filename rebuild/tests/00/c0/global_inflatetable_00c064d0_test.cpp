// Behaviour test for inflate_table 0x00C064D0 (zlib 1.2.1 inftrees.c): builds the fixed literal/length
// and distance tables, a CODES table and checks decoding, the incomplete / over-subscribed rejections and
// the sub-table linkage of the 9-bit root over the fixed length code.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c0/global_inflatetable_00c064d0.cpp"      // the row's own code

/* reverse the low n bits of v (deflate codes are stored LSB first) */
static unsigned rev(unsigned v, unsigned n)
{
    unsigned r = 0;
    for (unsigned i = 0; i < n; i++) { r = (r << 1) | (v & 1); v >>= 1; }
    return r;
}

static bool fail(const char* what) { std::printf("00c064d0_TEST FAIL (%s)\n", what); return false; }

int main()
{
    static unsigned short lens[320];
    static unsigned short work[288];
    static code codes[ENOUGH];
    code* next; unsigned bits; unsigned sym;

    /* fixed literal/length code (RFC 1951 3.2.6) */
    sym = 0;
    while (sym < 144) lens[sym++] = 8;
    while (sym < 256) lens[sym++] = 9;
    while (sym < 280) lens[sym++] = 7;
    while (sym < 288) lens[sym++] = 8;
    next = codes; bits = 9;
    std::memset(codes, 0xAA, sizeof(codes));
    if (inflate_table(LENS, lens, 288, &next, &bits, work) != 0) return fail("fixed lens"), 1;
    if (bits != 9 || next - codes != 512) return fail("fixed lens size"), 1;
    /* literal 0 is 8-bit code 00110000 (0x30) */
    { code c = codes[rev(0x30, 8)]; if (c.op != 0 || c.bits != 8 || c.val != 0) return fail("lit 0"), 1; }
    /* literal 'A' (65) = 0x30 + 65 = 0x71 */
    { code c = codes[rev(0x71, 8)]; if (c.op != 0 || c.bits != 8 || c.val != 65) return fail("lit A"), 1; }
    /* end of block 256 is 7-bit code 0000000 */
    { code c = codes[0]; if (c.op != 96 || c.bits != 7 || c.val != 0) return fail("eob"), 1; }
    /* length symbol 257 (code 0000001, 7 bits): base 3, 0 extra */
    { code c = codes[rev(1, 7)]; if (c.op != 16 || c.bits != 7 || c.val != 3) return fail("len 257"), 1; }
    /* length symbol 265: 9-bit? no: 265 is 7-bit code 0001001; base 11, 1 extra */
    { code c = codes[rev(9, 7)]; if (c.op != 17 || c.bits != 7 || c.val != 11) return fail("len 265"), 1; }
    /* literal 255 = 9-bit code 111111111 */
    { code c = codes[rev(0x1FF, 9)]; if (c.op != 0 || c.bits != 9 || c.val != 255) return fail("lit 255"), 1; }
    /* 285 = 8-bit 11000101: base 258 */
    { code c = codes[rev(0xC5, 8)]; if (c.op != 16 || c.bits != 8 || c.val != 258) return fail("len 285"), 1; }

    /* 286 and 287 exist in the fixed code but mean nothing: zlib 1.2.1 marks them with 76 and 66 (bit 6 = invalid) */
    { code c = codes[rev(0xC6, 8)]; if (c.op != 76 || c.bits != 8 || c.val != 0) return fail("len 286"), 1; }
    { code c = codes[rev(0xC7, 8)]; if (c.op != 66 || c.bits != 8 || c.val != 0) return fail("len 287"), 1; }

    /* fixed distance code: 30 codes of 5 bits */
    for (sym = 0; sym < 32; sym++) lens[sym] = 5;
    next = codes; bits = 5;
    if (inflate_table(DISTS, lens, 32, &next, &bits, work) != 0) return fail("fixed dists"), 1;
    if (bits != 5 || next - codes != 32) return fail("fixed dists size"), 1;
    { code c = codes[rev(4, 5)]; if (c.op != 17 || c.bits != 5 || c.val != 5) return fail("dist 4"), 1; }
    { code c = codes[rev(29, 5)]; if (c.op != 29 || c.bits != 5 || c.val != 24577) return fail("dist 29"), 1; }
    { code c = codes[rev(30, 5)]; if (c.op != 64 || c.bits != 5) return fail("dist 30 invalid"), 1; }

    /* a code-length code with a sub-table: lengths 1,2,3,3 over 4 symbols, root forced to 2 */
    lens[0] = 1; lens[1] = 2; lens[2] = 3; lens[3] = 3;
    next = codes; bits = 2;
    if (inflate_table(CODES, lens, 4, &next, &bits, work) != 0) return fail("codes"), 1;
    if (bits != 2 || next - codes != 4 + 2) return fail("codes size"), 1;
    /* symbol 0 = '0'; index 00 and 10 */
    if (codes[0].op != 0 || codes[0].val != 0 || codes[0].bits != 1) return fail("codes sym0"), 1;
    if (codes[2].op != 0 || codes[2].val != 0) return fail("codes sym0 dup"), 1;
    /* symbol 1 = '10' (reversed: index 01) */
    if (codes[1].op != 0 || codes[1].val != 1 || codes[1].bits != 2) return fail("codes sym1"), 1;
    /* index 11 links to the 1-bit sub-table at 4 */
    if (codes[3].op != 1 || codes[3].bits != 2 || codes[3].val != 4) return fail("codes link"), 1;
    if (codes[4].val != 2 || codes[4].bits != 1 || codes[5].val != 3 || codes[5].bits != 1) return fail("codes sub"), 1;

    /* incomplete set of lengths -> -1 (except a single code) */
    lens[0] = 1; lens[1] = 2; lens[2] = 0; lens[3] = 0;
    next = codes; bits = 7;
    if (inflate_table(CODES, lens, 4, &next, &bits, work) != -1) return fail("incomplete"), 1;
    /* over-subscribed -> -1 */
    lens[0] = 1; lens[1] = 1; lens[2] = 1; lens[3] = 0;
    next = codes; bits = 7;
    if (inflate_table(DISTS, lens, 4, &next, &bits, work) != -1) return fail("oversubscribed"), 1;
    /* no codes -> -1 */
    lens[0] = 0; lens[1] = 0;
    next = codes; bits = 7;
    if (inflate_table(DISTS, lens, 2, &next, &bits, work) != -1) return fail("no codes"), 1;
    /* a single distance code of length 1 is accepted (incomplete, but allowed for non-CODES) */
    lens[0] = 1; lens[1] = 0;
    next = codes; bits = 7;
    if (inflate_table(DISTS, lens, 2, &next, &bits, work) != 0 || bits != 1) return fail("single code"), 1;
    if (codes[1].op != 64) return fail("single code invalid marker"), 1;

    std::printf("00c064d0_TEST PASS\n");
    return 0;
}