// Behaviour test for 0x006C0FD0 CTCBuyableHouse::Evict, linked with the row's object: the money bags go first; every villager the search finds loses this house as home and as work place, is no longer kept with game or level, leaves its shop and the village; the list of them is let go.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SPointer { void* Table; void* Data; };                           // CBaseIntelligentPointer
struct STC { long Table; struct SThing* Thing; }; struct SPair { long Type; STC* TC; };
struct SThing { char Pad[0x20]; unsigned long Flags[9]; SPair* First; SPair* Last; char Pad2[0x46]; unsigned char Persist; char Pad3[0xd5]; SPointer Home, Work; };      // map +0x44, flags +0x92, home +0x168, work +0x170
struct SNode { SNode* Next; SNode* Prev; SPointer Pointer; }; struct SVillage { char Pad[0x2c]; SNode* People; };
static SVillage* g_village; static int g_count, g_pointers; static SThing* g_found[3]; static SNode g_nodes[3]; static SNode* g_list; static SPair g_row[3]; static STC g_tc[3];
extern "C" void __fastcall Bags(void* self, void*, bool give) { LOG('M', self, give, 0); }
extern "C" void* __fastcall Village(void* self) { LOG('V', self, 0, 0); return g_village; }
extern "C" SNode*** __fastcall CopyIf(SNode*** result, void*, SNode* first, SNode* last, SNode** to, void* house)      // finds what the test tells it to
{
    LOG('c', first, last, house); g_list = *to; if (g_list->Next != g_list || g_list->Prev != g_list) LOG('?', 0, 0, 0);
    for (int i = 0; i < g_count; ++i) { SNode* n = g_nodes + i; n->Pointer.Data = g_found[i]; n->Next = g_list; n->Prev = g_list->Prev; g_list->Prev->Next = n; g_list->Prev = n; }
    *result = to; return result;
}
extern "C" void* __fastcall MakePointer(SPointer* self) { ++g_pointers; self->Data = 0; return self; }
extern "C" void __fastcall DropPointer(SPointer* self) { --g_pointers; self->Data = 0; }
extern "C" void* __fastcall DeletePointer(SPointer* self, void*, unsigned int) { LOG('?', self, 0, 0); return self; }
extern "C" void* __fastcall GetItem(SPointer* self) { return self->Data; }
extern "C" void __fastcall SetItem(SPointer* self, void*, void* item) { self->Data = item; }
extern "C" void __fastcall SetPersisted(void* self, void*, bool on) { LOG('G', self, on, 0); }
extern "C" void __fastcall LeaveShop(void* self) { LOG('s', self, 0, 0); }
extern "C" void __fastcall LeaveVillage(void* self, void*, void* thing) { LOG('v', self, thing, 0); }
extern "C" void __fastcall ClearList(SNode** self) { LOG('C', *self, 0, 0); (*self)->Next = (*self)->Prev = *self; }
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
#pragma NAME("?DestroyMoneyBags@CTCBuyableHouse@@AAEX_N@Z", "@Bags@12")
#pragma NAME("?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ", "@Village@4")
#pragma NAME("??$copy_if@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@V?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@2@VHasBuildingAsHomeOrWork@@@std@@YI?AV?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@0@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@0@0V10@VHasBuildingAsHomeOrWork@@@Z", "@CopyIf@24")
#pragma NAME("?copy_if@std@@YI?AV?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@1@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@1@0V21@VHasBuildingAsHomeOrWork@@@Z", "@CopyIf@24")
#pragma NAME("??0CBaseIntelligentPointer@@QAE@XZ", "@MakePointer@4")
#pragma NAME("??1CBaseIntelligentPointer@@UAE@XZ", "@DropPointer@4")
#pragma NAME("??_G?$CIntelligentPointer@VCThingBuilding@@@@UAEPAXI@Z", "@DeletePointer@12")
#pragma NAME("?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ", "@GetItem@4")
#pragma NAME("?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z", "@SetItem@12")
#pragma NAME("?SetAsGameStatePersisted@CThing@@QAEX_N@Z", "@SetPersisted@12")
#pragma NAME("?DetachFromShop@CTCShopKeeper@@QAEXXZ", "@LeaveShop@4")
#pragma NAME("?DetachFromDummyVillager@CTCVillage@@QAEXPAVCThing@@@Z", "@LeaveVillage@12")
#pragma NAME("?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ", "@ClearList@4")
extern "C" void __fastcall Evict(void* self);
#pragma NAME("@Evict@4", "?Evict@CTCBuyableHouse@@AAEXXZ")

int main()
{
    static SThing house, creatures[3]; static STC member; static SVillage village; static SNode people; static SPair pairs[4]; STC self; int none;
    for (int state = 0; state < 3; ++state) for (int count = 0; count <= 3; ++count) for (int bits = 0; bits < 64; ++bits) {
        g_case = state * 1000 + count * 100 + bits; g_calls = 0; int i, k = 1; memset(&house, 0, sizeof house); self.Thing = &house;
        house.Flags[1] = state ? 8 : 0xfffffff7; pairs[0].Type = 5; pairs[0].TC = 0; pairs[1].Type = 0x23; pairs[1].TC = &member; house.First = pairs; house.Last = pairs + 2;
        g_village = state == 2 ? &village : 0; village.People = &people; people.Next = people.Prev = &people; g_count = count;
        for (i = 0; i < 3; ++i) {
            SThing& c = creatures[i]; memset(&c, 0, sizeof c); int b = bits >> (i * 2) & 3; g_row[i].Type = 0x90; g_row[i].TC = (STC*)&g_tc[i];
            c.Home.Data = b & 1 ? &house : (void*)&none; c.Work.Data = b & 2 ? &house : (void*)&none; c.Flags[4] = (b ^ i) & 1 ? 0x10000 : 0xfffeffff; c.Persist = 0xff; c.First = g_row + i; c.Last = g_row + i + 1; g_found[i] = i == 1 && bits == 63 ? 0 : &c;
        }
        Evict(&self);
        CHECK(IS(0, 'M', &self, 1, 0));
        if (state != 0) { CHECK(IS(1, 'V', &member, 0, 0)); k = 2; }
        if (state == 2) {
            CHECK(IS(k, 'c', &people, &people, &house)); ++k;
            for (i = 0; i < count; ++i) if (g_found[i]) {
                SThing& c = creatures[i]; int b = bits >> (i * 2) & 3;
                if (b & 1) { CHECK(IS(k, 'G', &c, 0, 0)); ++k; } if (b & 2) { CHECK(IS(k, 'G', &c, 0, 0)); ++k; }
                if ((b ^ i) & 1) { CHECK(IS(k, 's', &g_tc[i], 0, 0)); ++k; } CHECK(IS(k, 'v', &village, &c, 0)); ++k;
                CHECK(c.Home.Data == (b & 1 ? 0 : (void*)&none) && c.Work.Data == (b & 2 ? 0 : (void*)&none) && c.Persist == (b ? 0xef : 0xff));
            }
            CHECK(IS(k, 'C', g_list, 0, 0) && IS(k + 1, 'F', g_list, 0, 0)); k += 2;
        }
        CHECK(g_calls == k && g_pointers == 0);
    }
    puts("006c0fd0_TEST PASS");
    return 0;
}
