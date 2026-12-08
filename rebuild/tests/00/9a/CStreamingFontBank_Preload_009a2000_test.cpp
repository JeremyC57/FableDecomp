// Behaviour test for 0x009A2000 CStreamingFontBank::Preload: the pending ring is drained while its head upload is finished
// (entry loading cleared, entry / texture dirty, pending count down, head advanced modulo 512); then each character other than
// '\n', ' ' and 0xA0 with a glyph is made resident: a slot holding another glyph is replaced by the oldest slot, zeroed and
// streamed from base + MemOffset * 1024 (unfinished -> ring tail advanced, pending up, result false; finished -> loading cleared);
// a resident slot is touched (still loading -> false); coarser mip cells are touched and cleared, finer ones per 2^n x 2^n block.
// The async flag is set for the call and restored. Self-contained model of the row's logic.
#include <cstdio>
#include <cstring>

struct Entry { unsigned glyphIndex; bool loading; int touched; };
struct Cache { unsigned width, height, entrySize; Entry e[16]; Cache* nextSmaller; Cache* nextBigger; unsigned oldest; };
struct Pending { bool hasData; bool finished; bool big; unsigned index; };
struct Lookup { unsigned short cachePos; unsigned glyphIndex; unsigned memOffset; bool big; };

static Cache small_, big_;
static Pending ring[512];
static unsigned head, tail, numPending;
static bool asyncFlag, texDirty;
static unsigned char mask[16];
static unsigned char mem[16 * 64];
static const unsigned base = 0x100;
static Lookup table[128];
static bool hasGlyph[128];
static bool streamFinishes;
static unsigned lastOffset, lastSize, streams;

static void Touch(Cache& c, unsigned short i) { c.e[i].touched++; }
static unsigned short InsertNew(Cache& c) { unsigned short i = (unsigned short)c.oldest; c.oldest = (c.oldest + 1) % (c.width * c.height); return i; }

static bool Preload(const unsigned short* pstr, bool async)
{
    bool result = true;
    while (head != tail) {
        Pending& p = ring[head];
        if (p.hasData && !p.finished) break;
        Cache& cd = p.big ? big_ : small_;
        cd.e[p.index].loading = false;
        p.hasData = false;
        texDirty = true; mask[p.index] = 1;
        numPending--;
        head = (head + 1) % 512;
    }
    bool save = asyncFlag; asyncFlag = async;
    while (*pstr) {
        unsigned short letter = *pstr++;
        if (letter == '\n' || letter == ' ' || letter == 0xa0) continue;
        if (letter >= 128 || !hasGlyph[letter]) continue;
        Lookup* lk = &table[letter];
        unsigned short cachePos = lk->cachePos;
        Cache& cd = lk->big ? big_ : small_;
        Entry* pe = &cd.e[cachePos];
        if (pe->glyphIndex != lk->glyphIndex) {
            lk->cachePos = InsertNew(cd);
            unsigned short c2 = lk->cachePos;
            pe = &cd.e[c2];
            pe->glyphIndex = lk->glyphIndex; pe->loading = true;
            memset(mem + c2 * cd.entrySize, 0, cd.entrySize);
            texDirty = true; mask[c2] = 1;
            Pending& p = ring[tail];
            streams++; lastOffset = lk->memOffset * 1024 + base; lastSize = cd.entrySize;
            p.hasData = true; p.finished = streamFinishes; p.big = lk->big; p.index = c2;
            if (p.hasData && !p.finished) { tail = (tail + 1) % 512; numPending++; result = false; }
            else pe->loading = false;
        } else {
            if (pe->loading) result = false;
            Touch(cd, cachePos);
        }
        Cache* d = cd.nextBigger;
        unsigned long x = cachePos % cd.width, y = cachePos / cd.width;
        while (d) { x >>= 1; y >>= 1; unsigned long n = y * d->width + x; Touch(*d, (unsigned short)n); d->e[n].glyphIndex = 0; d = d->nextBigger; }
        d = cd.nextSmaller; x = cachePos % cd.width; y = cachePos / cd.width;
        unsigned long s = 1;
        while (d) {
            x <<= 1; y <<= 1; s <<= 1;
            for (short sy = 0; sy < (short)s; ++sy)
                for (short sx = 0; sx < (short)s; ++sx) { unsigned long n = (sy + y) * d->width + x + sx; Touch(*d, (unsigned short)n); d->e[n].glyphIndex = 0; }
            d = d->nextSmaller;
        }
    }
    asyncFlag = save;
    return result;
}

static int fails;
static void check(bool c, const char* what) { if (!c) { std::printf("FAIL %s\n", what); fails++; } }

int main()
{
    small_.width = 4; small_.height = 2; small_.entrySize = 8; small_.nextBigger = &big_; small_.nextSmaller = 0;
    big_.width = 2; big_.height = 1; big_.entrySize = 32; big_.nextSmaller = &small_; big_.nextBigger = 0;
    // drain: two finished, one still loading
    head = 510; tail = 1; numPending = 3;
    ring[510].hasData = true; ring[510].finished = true; ring[510].index = 3; small_.e[3].loading = true;
    ring[511].hasData = false; ring[511].big = true; ring[511].index = 1; big_.e[1].loading = true;
    ring[0].hasData = true; ring[0].finished = false; ring[0].index = 5;
    asyncFlag = true;
    unsigned short empty[] = { 0 };
    check(Preload(empty, false) == true, "empty text is true");
    check(head == 0 && numPending == 1, "drain stops at the unfinished head, wraps modulo 512");
    check(!small_.e[3].loading && !big_.e[1].loading && mask[3] && mask[1] && texDirty, "drained entries cleared and dirty");
    check(asyncFlag == true, "async flag restored");
    // resident glyph: touch + mip
    head = tail = 0; numPending = 0;
    hasGlyph['A'] = true; table['A'].cachePos = 6; table['A'].glyphIndex = 77; small_.e[6].glyphIndex = 77; big_.e[1].glyphIndex = 9;
    unsigned short t1[] = { '\n', ' ', 0xa0, 'Z', 'A', 0 };
    check(Preload(t1, false) == true, "resident glyph is true");
    check(small_.e[6].touched == 1 && big_.e[1].touched == 1 && big_.e[1].glyphIndex == 0, "resident touch and coarser mip cleared");
    small_.e[6].loading = true;
    check(Preload(t1, true) == false, "resident but loading is false");
    small_.e[6].loading = false;
    // fresh glyph in the big cache, stream unfinished then finished
    hasGlyph['B'] = true; table['B'].big = true; table['B'].cachePos = 0; table['B'].glyphIndex = 5; table['B'].memOffset = 3;
    big_.e[0].glyphIndex = 4; big_.oldest = 1; mem[32 + 3] = 0xff; mask[1] = 0;
    unsigned short t2[] = { 'B', 0 };
    streamFinishes = false;
    check(Preload(t2, false) == false, "unfinished stream is false");
    check(table['B'].cachePos == 1 && big_.e[1].glyphIndex == 5 && big_.e[1].loading, "fresh slot taken and loading");
    check(mem[32 + 3] == 0 && mask[1] == 1 && lastOffset == 3 * 1024 + base && lastSize == 32, "slot zeroed, streamed from base + 3K");
    check(tail == 1 && numPending == 1 && ring[0].big && ring[0].index == 1, "ring tail advanced");
    // finer mip of big slot 0 (x0,y0) -> small 2x2 block at (0,0)
    check(small_.e[0].touched >= 1 && small_.e[1].touched >= 1 && small_.e[4].touched >= 1 && small_.e[5].touched >= 1, "finer mip block touched");
    table['B'].glyphIndex = 6; streamFinishes = true; big_.oldest = 0;
    ring[0].finished = true;
    check(Preload(t2, false) == true && !big_.e[0].loading && head == 1, "finished stream clears loading, drain retires");
    if (fails) { std::printf("009a2000_TEST FAIL (%d)\n", fails); return 1; }
    std::printf("009a2000_TEST PASS\n");
    return 0;
}