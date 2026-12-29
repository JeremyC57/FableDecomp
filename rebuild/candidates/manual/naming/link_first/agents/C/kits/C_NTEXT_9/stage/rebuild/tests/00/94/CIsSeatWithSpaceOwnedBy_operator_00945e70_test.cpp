// Takes in the source of the row, whose class stands in the unnamed namespace of that file: CIsSeatWithSpaceOwnedBy: an object that is a seat (property 16 or 17) of the owner, or of nobody when there is no owner, with a free action point.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/94/CIsSeatWithSpaceOwnedBy_operator_00945e70.cpp"
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((void**)this)[1]; }

static unsigned long g_props; static int g_bad; static bool g_free; static const void* g_points;
static unsigned long __fastcall Props(void*) { return g_props; }
bool CTCUserActionPointBase::IsActionPointFree() const { if ((const void*)this != g_points) ++g_bad; return g_free; }
#define CHECK(x) if (!(x)) { std::printf("00945e70_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static void* table[0x100 / 4]; for (int i = 0; i < 0x40; ++i) table[i] = 0; table[0xc0 / 4] = (void*)Props;
    static unsigned long thing[64], points[16], owner[2][4]; static unsigned char owned[64]; void* pointer[2] = { 0, thing }; struct Entry { long key; void* tc; } entries[2];
    entries[0].key = 0x2d; entries[0].tc = points; entries[1].key = 0x33; entries[1].tc = owned; g_points = points;
    thing[0] = (unsigned long)table; thing[17] = (unsigned long)entries; thing[18] = (unsigned long)(entries + 2);
    const CIntelligentPointer<CThing>& item = *(const CIntelligentPointer<CThing>*)pointer; CHECK(sizeof(CIsSeatWithSpaceOwnedBy) == 4)
    for (int c = 0; c < 256; ++c) for (int who = 0; who < 3; ++who) {
        bool object = (c & 1) != 0, a = (c & 2) != 0, b = (c & 4) != 0, has_owner = (c & 8) != 0, has_points = (c & 16) != 0; g_free = (c & 32) != 0;
        ((unsigned char*)thing)[0x10] = object ? 5 : 4; g_props = (a ? 0x10000 : 0) | (b ? 0x20000 : 0) | (c & 64 ? 0x48000 : 0);
        thing[9] = (has_owner ? 0x80000 : 0) | (has_points ? 0x2000 : 0) | (c & 128 ? 0x41000 : 0); *(void**)(owned + 0x11) = owner[0];
        CIsSeatWithSpaceOwnedBy seat; seat.POwner = who ? (CThing*)owner[who - 1] : 0;
        bool right_owner = who == 0 ? !has_owner : who == 1 && has_owner;
        CHECK(seat(item) == (object && (a || b) && right_owner && has_points && g_free))
    }
    CHECK(g_bad == 0)
    std::printf("00945e70_TEST PASS\n");
    return 0;
}
