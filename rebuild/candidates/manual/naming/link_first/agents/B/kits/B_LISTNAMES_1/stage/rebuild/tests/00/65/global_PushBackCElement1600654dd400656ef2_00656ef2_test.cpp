// Behaviour test for 0x00656EF2: the row's push_back copies the element into the spare place; a full vector calls the overflow function once, for one element at the end.
#include "../src/compiled/00/65/global_PushBackCElement1600654dd400656ef2_00656ef2.cpp"
#include <stdio.h>
#include <string.h>

static int g_copies, g_grow; static TPositionAndName* g_pos; static unsigned int g_count; static bool g_atend;
CCharString::CCharString(const CCharString& o) { ++g_copies; *(void**)this = *(void* const*)&o; }
void std::vector<TPositionAndName>::_M_insert_overflow(TPositionAndName* pos, const TPositionAndName&, const std::__false_type&, unsigned int n, bool atend)
{
    ++g_grow; g_pos = pos; g_count = n; g_atend = atend;
}

int main()
{
    struct { float x, y, z; void* text; } room[2], item = { 1.0f, 2.0f, 3.0f, &item };
    memset(room, 0, sizeof(room));
    void* v[3] = { room, room, room + 1 };
    std::vector<TPositionAndName>& names = *(std::vector<TPositionAndName>*)v; const TPositionAndName& one = *(const TPositionAndName*)&item;
    names.push_back(one);
    bool ok = sizeof(TPositionAndName) == 16 && g_copies == 1 && g_grow == 0 && v[0] == room && v[1] == room + 1 && memcmp(room, &item, 16) == 0;
    names.push_back(one);
    ok = ok && g_copies == 1 && g_grow == 1 && g_pos == (TPositionAndName*)(room + 1) && g_count == 1 && g_atend && v[1] == room + 1;
    printf(ok ? "00656ef2_TEST PASS\n" : "00656ef2_TEST FAIL %d %d\n", g_copies, g_grow);
    return ok ? 0 : 1;
}
