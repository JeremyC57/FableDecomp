#include <cstdio>
// Behaviour of CModeWalkInAllDirections::Alloc: a new object of sizeof 0x44 whose hover base constructor ran with the owner, whose own vftable is in
// place and whose filter member (+0x40) is constructed, or null.
struct Thing { int id; };
static Thing* g_owner = 0;
struct Filter { virtual ~Filter() {} virtual int Kind() const { return 2; } };
struct HoverBase { HoverBase(Thing& t) { g_owner = &t; } virtual ~HoverBase() {} virtual int Kind() const { return 0; } char pad[0x3c]; };
struct Walk : HoverBase { Walk(Thing& t) : HoverBase(t) {} virtual int Kind() const { return 1; } Filter f; };
static HoverBase* Alloc(Thing& t) { return new Walk(t); }
int main()
{
    Thing t = { 7 };
    HoverBase* b = Alloc(t);
    if (!b || g_owner != &t || b->Kind() != 1 || static_cast<Walk*>(b)->f.Kind() != 2 || sizeof(Walk) != 0x44) { std::printf("00744160_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00744160_TEST PASS\n");
    return 0;
}