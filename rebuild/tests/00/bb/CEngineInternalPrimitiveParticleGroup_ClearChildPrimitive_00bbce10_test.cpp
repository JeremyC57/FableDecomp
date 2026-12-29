// Behaviour test for 0x00BBCE10 CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive, linked with the row object: for an id in range whose slot is
// in use the handle's node leaves the list, the handle is destroyed, the node is freed, the slot is marked unused, and the id is removed from the list of
// free ids (list<long>::remove, a recorder here) and appended to it; an id out of range or an unused one changes nothing.
#include <cstdio>

static int g_step = 0, g_destroyStep = 0, g_freeStep = 0, g_removeStep = 0, g_mallocStep = 0; static const void* g_destroyed; static const void* g_freed; static long g_removed;
static long g_newNode[3]; static unsigned int g_asked;
static bool g_on = false;                                           // the run-time library asks too, before and after: it gets its own room
static long g_library[16384]; static unsigned int g_used = 0;
static void* Library(unsigned int size) { void* p = &g_library[g_used]; g_used += (size + 15) / 16 * 4; return g_used <= 16384 ? p : 0; }
extern "C" void* __cdecl malloc(unsigned int size) { if (!g_on) return Library(size); g_asked = size; g_mallocStep = ++g_step; return g_newNode; }
extern "C" void __cdecl free(void* p) { if (!g_on) return; g_freed = p; g_freeStep = ++g_step; }

class CEnginePrimitiveHandle { public: virtual ~CEnginePrimitiveHandle(); void* Data; };
CEnginePrimitiveHandle::~CEnginePrimitiveHandle() { g_destroyed = this; g_destroyStep = ++g_step; }
struct Links { Links* Next; Links* Prev; };
struct HandleNode : Links { long Handle[2]; };
struct IdNode : Links { long Id; };
struct Slot { unsigned char Used; HandleNode* Node; };
namespace std {
template <class T> class allocator;
template <class T, class A> class list { public: IdNode* _M_node; void remove(const T& value); };
template <> void list<long, allocator<long> >::remove(const long& value) { g_removed = value; g_removeStep = ++g_step; }
}
class CEngineInternalPrimitiveParticleGroup {
public:
    virtual void ClearChildPrimitive(unsigned long id);             // the row
    char _pad04[0x44];
    HandleNode* Primitives;                                         // +0x48
    Slot* First; Slot* Last; Slot* End;                             // +0x4c
    std::list<long, std::allocator<long> > FreePrimitiveIDs;        // +0x58
};

static HandleNode g_head, g_node[3]; static Slot g_slot[4]; static IdNode g_ids; static CEnginePrimitiveHandle g_like;
static void Join(Links& a, Links& b) { a.Next = &b; b.Prev = &a; }

int main()
{
    static long room[0x5c / 4]; CEngineInternalPrimitiveParticleGroup& g = *(CEngineInternalPrimitiveParticleGroup*)room;
    Join(g_head, g_node[0]); Join(g_node[0], g_node[1]); Join(g_node[1], g_node[2]); Join(g_node[2], g_head); Join(g_ids, g_ids);
    for (int i = 0; i < 4; ++i) { g_slot[i].Used = i != 2; g_slot[i].Node = i < 2 ? &g_node[i] : &g_node[2]; }
    for (int i = 0; i < 3; ++i) { g_node[i].Handle[0] = *(long*)&g_like; g_node[i].Handle[1] = 0; }   // a handle: the table of the class, no data
    g.Primitives = &g_head; g.First = g_slot; g.Last = g_slot + 3; g.End = g_slot + 4; g.FreePrimitiveIDs._M_node = &g_ids;

    g_on = true;
    g.CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(2);        // not in use
    g.CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(3);        // past the last slot (the room behind it says "used")
    g.CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(0xffffffff);
    bool ok = g_step == 0 && g_head.Next == &g_node[0] && g_slot[3].Used;
    g.CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(1);
    int step = g_step; IdNode* added = (IdNode*)g_newNode;
    ok = ok && step == 4 && g_destroyStep == 1 && g_destroyed == g_node[1].Handle && g_freeStep == 2 && g_freed == &g_node[1] && g_removeStep == 3 && g_removed == 1
        && g_mallocStep == 4 && g_asked == 12;
    ok = ok && g_head.Next == &g_node[0] && g_node[0].Next == &g_node[2] && g_node[2].Prev == &g_node[0] && g_node[2].Next == &g_head && g_head.Prev == &g_node[2];
    ok = ok && !g_slot[1].Used && g_slot[0].Used && g_ids.Next == added && g_ids.Prev == added && added->Next == &g_ids && added->Prev == &g_ids && added->Id == 1;
    g.CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(1);        // now unused
    ok = ok && g_step == step;
    g_on = false;
    printf(ok ? "00bbce10_TEST PASS\n" : "00bbce10_TEST FAIL\n");
    return ok ? 0 : 1;
}
