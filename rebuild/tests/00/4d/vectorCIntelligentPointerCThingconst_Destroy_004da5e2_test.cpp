#include <stdio.h>
// Links the row object: std::__destroy_aux<CPrizeScoreDef*> called on four 0x30-byte elements whose vtable slot 0 is the test's own
// (the row calls slot 0 with the flag 0, as the virtual destructor call does). The class below is a test collaborator with the row
// class's name, key and size, so the call binds the row's symbol; the tag type and the template are declared as the shared header does.
class CPrizeScoreDef {
public:
    virtual void dtor_slot0(int flag);
    char pad[0x30 - sizeof(void*)];
};
namespace std {
struct __false_type { };
template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
}

void CPrizeScoreDef::dtor_slot0(int) { }

static int g_count = 0;
static int g_lastflag = -99;

class TestElem : public CPrizeScoreDef {
public:
    virtual void dtor_slot0(int flag) { g_count++; g_lastflag = flag; }
};

int main()
{
    TestElem arr[4];
    CPrizeScoreDef* first = arr;
    CPrizeScoreDef* last = arr + 4;
    std::__false_type tag;
    std::__destroy_aux<CPrizeScoreDef*>(first, last, tag);

    if (g_count == 4 && g_lastflag == 0)
        printf("DESTROY_OK count=%d flag=%d\n", g_count, g_lastflag);
    else
        printf("DESTROY_FAIL count=%d flag=%d\n", g_count, g_lastflag);

    // empty range must do nothing
    g_count = 0; g_lastflag = -99;
    std::__destroy_aux<CPrizeScoreDef*>(first, first, tag);
    if (g_count == 0)
        printf("EMPTY_OK\n");
    else
        printf("EMPTY_FAIL\n");

    return (g_count == 0 && g_lastflag == -99) ? 0 : 1;
}
