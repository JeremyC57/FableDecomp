// Behaviour test for 0x0082C920: std::list<CMiniMapDisplay::CMarkerInfo>::insert(position, value) -- a new node before the position with a copy of the marker
// The pointer, the word at +8 and the byte at +0x0C are copied; the iterator is returned through the first address.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void** result, void* position, const void* value);
#pragma comment(linker, "/alternatename:@Function@20=?insert@?$list@VCMarkerInfo@CMiniMapDisplay@@V?$allocator@VCMarkerInfo@CMiniMapDisplay@@@std@@@std@@QAE?AU?$_List_iterator@VCMarkerInfo@CMiniMapDisplay@@U?$_Nonconst_traits@VCMarkerInfo@CMiniMapDisplay@@@std@@@2@U32@ABVCMarkerInfo@CMiniMapDisplay@@@Z")
struct Marker { long table; long item; long word; unsigned char flag; unsigned char rest[3]; }; struct Node { Node *next, *prev; Marker marker; }; static Marker* g_made;
extern "C" void* __fastcall Base(Marker* self) { g_made = self; self->table = 1; self->item = 0; Log("base"); return self; }
extern "C" long __fastcall GetItem(const Marker* self) { return self->item; }
extern "C" void __fastcall SetItem(Marker* self, void*, long item) { CHECK(self == g_made && self->table != 1); self->item = item; Log("set"); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
int main()
{
    char* const level = Here();
    Node head, other, third; Node* list = &head; Node* result; for (int k = 0; k < 3; ++k) { head.next = third.prev = &other; other.next = head.prev = &third; third.next = other.prev = &head; Marker value; memset(&value, 0x33, sizeof value); value.item = 500 + k; value.word = 600 + k; value.flag = (unsigned char)(k + 1); Node* at = k ? &other : &head; Node* before = at->prev;
        CHECK((Dirty(), Function(&list, 0, (void**)&result, at, &value)) == &result); EXPECT("base set "); CHECK(result->next == at && result->prev == before && at->prev == result && before->next == result && &result->marker == g_made && _msize(result) == 0x18);
        CHECK(result->marker.item == 500 + k && result->marker.word == 600 + k && result->marker.flag == k + 1 && result->marker.table != value.table && value.item == 500 + k); free(result); }
    CHECK(Here() == level);
    printf(g_fails ? "0082c920_TEST FAIL\n" : "0082c920_TEST PASS\n");
    return g_fails ? 1 : 0;
}
