// Behaviour test for 0x00617BB0 CThingSearchTools::GetAllThings<CThingCreatureBase>(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>&,
// std::list<const CThingCreatureBase*>&) const, linked with the object of the row. The class list holds one thing for every value of the state
// byte (+0x91) and for several type words (+0x6C); a thing is appended when it is in the scans (0x04) and activated (0x08), not dead (0x01), not
// in limbo (0x20), has all four type bits 0xF and passes both filters. The filters are asked only then, the second only after the first.
#include <cstdio>
#include <cstring>

class CClass;
class CThing { public: unsigned char Bytes[0x98]; int Index; };
class CThingCreatureBase : public CThing { };
class CThingFilter_HasTC { public: long Type; bool operator()(const CThing& thing) const; };
class CThingFilter_InMap { public: long MapNumber; bool operator()(const CThing& thing) const; };
template <class A, class B> class CFilter_Bind2 { public: const A* First; const B* Second; };
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class list { public: struct SNode { SNode* Next; SNode* Prev; T Data; }; SNode* Node; };
}
class CThingSearchTools {
protected:
    const std::list<CClass*>& PeekClassList() const;                        // 0x0049C770
public:
    template <class T, class Container, class Filter> void GetAllThings(const Filter&, Container&) const;
};
typedef std::list<CClass*> TThings; typedef std::list<const CThingCreatureBase*> TResult;
static TThings g_things; static const void* g_tools = 0; static int g_peeks = 0;
const TThings& CThingSearchTools::PeekClassList() const { g_tools = this; ++g_peeks; return g_things; }

enum { kThings = 256 * 6 };
static const unsigned long kTypes[6] = { 0xF, 0xFFFFFFFF, 0x7, 0x1E, 0x12340F0F, 0xF0 };
static CThing g_thing[kThings]; static TThings::SNode g_node[kThings + 1];
static unsigned char g_first[kThings], g_second[kThings];                   // how often each filter saw the thing
static const CThingFilter_HasTC* g_f1 = 0; static const CThingFilter_InMap* g_f2 = 0; static int g_bad = 0; static int g_mode = 0;
static bool First(int i) { return g_mode == 1 || (g_mode == 0 && i % 3 != 0); }
static bool Second(int i) { return g_mode == 1 || i % 5 != 0; }
bool CThingFilter_HasTC::operator()(const CThing& thing) const { if (this != g_f1) ++g_bad; ++g_first[thing.Index]; return First(thing.Index); }
bool CThingFilter_InMap::operator()(const CThing& thing) const { if (this != g_f2 || g_first[thing.Index] != 1) ++g_bad; ++g_second[thing.Index]; return Second(thing.Index); }
// every value once in 256 things; the first thing is taken, and so are things with an even and with an odd number
static unsigned char State(int i) { return (unsigned char)((((i & 0xFF) >> 1) | ((i & 1) << 7)) ^ 0x0C); }
static bool Seen(int i)
{
    unsigned state = State(i); unsigned long type = kTypes[i >> 8];
    return (state & 0x0C) == 0x0C && (state & 0x21) == 0 && (type & 0xF) == 0xF;
}
static int Fail(int line) { std::printf("FAIL line %d\n", line); return 1; }
static int Run(int mode, int things)
{
    int i, expected = 0;
    CThingSearchTools tools; CThingFilter_HasTC f1; CThingFilter_InMap f2; CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> both;
    TResult result; TResult::SNode end, old; static CThingCreatureBase oldThing;
    f1.Type = 1; f2.MapNumber = 2; both.First = &f1; both.Second = &f2; g_f1 = &f1; g_f2 = &f2; g_mode = mode; g_peeks = 0; g_bad = 0;
    std::memset(g_first, 0, sizeof g_first); std::memset(g_second, 0, sizeof g_second);
    for (i = 0; i < things; ++i) {
        g_thing[i].Index = i; *(unsigned long*)(g_thing[i].Bytes + 0x6C) = kTypes[i >> 8]; g_thing[i].Bytes[0x91] = State(i);
        g_node[i].Data = (CClass*)&g_thing[i]; g_node[i].Next = &g_node[i + 1]; g_node[i].Prev = i ? &g_node[i - 1] : &g_node[things];
    }
    g_node[things].Next = &g_node[0]; g_node[things].Prev = things ? &g_node[things - 1] : &g_node[0]; g_node[things].Data = 0; g_things.Node = &g_node[things];
    end.Next = end.Prev = &old; end.Data = 0; old.Next = old.Prev = &end; old.Data = &oldThing; result.Node = &end;
    tools.GetAllThings<CThingCreatureBase>(both, result);
    if (g_tools != &tools || g_peeks != 1 || g_bad != 0 || result.Node != &end) return __LINE__;
    TResult::SNode* n = &end; TResult::SNode* prev;
    prev = n; n = n->Next; if (n != &old || n->Prev != prev || n->Data != &oldThing) return __LINE__;    // what stood there stays in front
    for (i = 0; i < things; ++i) {
        if (g_first[i] != (Seen(i) ? 1 : 0) || g_second[i] != (Seen(i) && First(i) ? 1 : 0)) return __LINE__;
        if (!Seen(i) || !First(i) || !Second(i)) continue;
        prev = n; n = n->Next; ++expected;
        if (n == &end || n->Prev != prev || n->Data != (const CThingCreatureBase*)&g_thing[i]) return __LINE__;
    }
    if (n->Next != &end || end.Prev != n) return __LINE__;
    if (things && mode != 2 && expected == 0) return __LINE__;
    for (i = 0; i < things; ++i) if (g_thing[i].Bytes[0x91] != State(i) || g_node[i].Next != &g_node[i + 1] || g_node[i].Data != (CClass*)&g_thing[i]) return __LINE__;
    return 0;
}
int main()
{
    int r;
    if ((r = Run(0, kThings)) != 0) return Fail(r);                          // both filters choose
    if ((r = Run(1, kThings)) != 0) return Fail(r);                          // both let everything through
    if ((r = Run(2, kThings)) != 0) return Fail(r);                          // the first one refuses everything
    if ((r = Run(1, 0)) != 0) return Fail(r);                                // no things at all
    std::printf("00617bb0_TEST PASS\n");
    return 0;
}
