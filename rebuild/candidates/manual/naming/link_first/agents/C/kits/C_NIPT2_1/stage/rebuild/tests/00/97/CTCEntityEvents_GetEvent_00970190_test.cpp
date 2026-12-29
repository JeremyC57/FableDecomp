// Behaviour test for 0x00970190 CTCEntityEvents::GetEvent<CEventHitBy, CIsHitEventHitAndKnockedDownBy>(), linked with the row's object: the newest event of type 1 that the held thing caused and that knocked the owner down is handed out; without one the result is false and the pointer stays; every counted pointer is let go again.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

class CThing { public: int Id; };
static CThing g_attacker, g_other;
struct SEvent { virtual ~SEvent() {} virtual long GetType() const { ++Asked; return Type; } long Type; CThing* HitBy; bool KnockDown; mutable int Asked; };   // an event of the test; GetType is slot 1
namespace NEntityEvents {
class CEventBase; class CEventHitBase { public: CThing* GetPHitBy() const; bool IsKnockDown() const; };
class CEventHitBy;
class CIsHitEventHitAndKnockedDownBy { public: CThing* HitBy; };
}
CThing* NEntityEvents::CEventHitBase::GetPHitBy() const { return ((const SEvent*)this)->HitBy; }                     // 0x00810FC0
bool NEntityEvents::CEventHitBase::IsKnockDown() const { return ((const SEvent*)this)->KnockDown; }                  // 0x00810F00
struct SCount { long Count; void (__fastcall* Delete)(void*); void* Data; };
static int g_deleted; static void* g_deletedData;
static void __fastcall DeleteEvent(void* data) { ++g_deleted; g_deletedData = data; }
struct SNode { SNode* Next; SNode* Prev; SEvent* Event; SCount* Count; };                                             // STLport list node with a CCountedPointer<CEventBase>
class CTCEntityEvents {
public:
    template <class TEvent, class TFilter> bool GetEvent(TEvent** out, const TFilter& filter) const;
    char Base[0x0c]; SNode* End;                                                                                      // the list +0x0c
};
static SEvent g_event[6]; static SNode g_node[6], g_end; static CTCEntityEvents g_events;
static NEntityEvents::CEventHitBy* g_out;
static SEvent* const g_before = (SEvent*)&g_other;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)

static bool Get()                                                                                                    // asks with the attacker
{
    NEntityEvents::CIsHitEventHitAndKnockedDownBy filter; filter.HitBy = &g_attacker;
    g_out = (NEntityEvents::CEventHitBy*)g_before; g_deleted = 0;
    for (int i = 0; i < 6; ++i) g_event[i].Asked = 0;
    return g_events.GetEvent(&g_out, filter);
}
static SEvent* Out() { return (SEvent*)g_out; }
static void Fill(int count)                                                                                         // oldest first; every event fits; the odd ones have no count block
{
    g_end.Next = g_end.Prev = &g_end; g_events.End = &g_end;
    for (int i = 0; i < count; ++i) {
        g_event[i].Type = 1; g_event[i].HitBy = &g_attacker; g_event[i].KnockDown = true;
        SCount* c = 0; if (!(i & 1)) { c = (SCount*)malloc(sizeof(SCount)); c->Count = 1; c->Delete = DeleteEvent; c->Data = &g_event[i]; }
        SNode* n = &g_node[i]; n->Event = &g_event[i]; n->Count = c; n->Next = &g_end; n->Prev = g_end.Prev; n->Prev->Next = n; g_end.Prev = n;
    }
}
static bool Counted(int count) { for (int i = 0; i < count; i += 2) if (g_node[i].Count->Count != 1) return false; return g_deleted == 0; }

int main()
{
    Fill(0); CHECK(!Get() && Out() == g_before);                                                                     // no event
    Fill(6); CHECK(Get() && Out() == &g_event[5] && g_event[5].Asked == 1 && g_event[4].Asked == 0 && Counted(6));   // the newest, and no older one is asked
    g_event[5].Type = 0x1d; CHECK(Get() && Out() == &g_event[4] && Counted(6));                                      // another type
    g_event[4].HitBy = &g_other; CHECK(Get() && Out() == &g_event[3] && Counted(6));                                 // hit by another
    g_event[3].KnockDown = false; CHECK(Get() && Out() == &g_event[2] && Counted(6));                                // not knocked down
    g_event[2].Type = 0; g_event[1].HitBy = 0; CHECK(Get() && Out() == &g_event[0] && g_event[0].Asked == 1 && Counted(6));   // the oldest is reached too
    g_event[0].KnockDown = false; CHECK(!Get() && Out() == g_before && g_event[0].Asked == 1 && Counted(6));         // none
    g_node[2].Count->Count = 0; CHECK(!Get() && g_deleted == 1 && g_deletedData == &g_event[2]);                     // the last pointer calls the delete function with the event
    puts("00970190_TEST PASS");
    return 0;
}
