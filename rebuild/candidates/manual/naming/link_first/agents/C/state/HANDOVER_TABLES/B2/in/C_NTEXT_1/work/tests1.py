def EMPTY(what,row,sig='extern "C" void __fastcall Function(void* self, void*, void* argument);',n=12,call='Function(g_object, 0, g_argument);'):
    T[row]=((what+' -- does nothing','Many calls: the object and the argument stay as they were and the stack stays level (a call that left bytes on it would run out of stack).'),n,sig+'''
static unsigned char g_object[0x40], g_argument[0x40];
int main()
{
    int i; for (i = 0; i < 0x40; ++i) g_object[i] = g_argument[i] = (unsigned char)(i * 7 + 1);
    for (i = 0; i < 1000000; ++i) '''+call+'''
    for (i = 0; i < 0x40; ++i) CHECK(g_object[i] == (unsigned char)(i * 7 + 1) && g_argument[i] == g_object[i]);
}
''')
EMPTY('CUserProfileManager::DeleteTempSavesForProfile(const CWideString&)','00406770')
EMPTY('CDisplayEngine::ChangeTextureColourDepth(long)','00434dc0','extern "C" void __fastcall Function(void* self, void*, long depth);',12,'Function(g_object, 0, i);')
EMPTY('CThingManager::AddToPhysicalList(CThingPhysical&)','0051df60')
EMPTY('CThingManager::AddToGameObjectList(CThingGameObject&)','0051df70')
EMPTY('CThingManager::RemoveFromGameObjectList(CThingGameObject&)','0051dff0')
T['004048e0']=(('CRGBColour::CRGBColour() -- returns the colour and leaves its four bytes as they are','Two objects with different bytes.'),4,'''
extern "C" void* __fastcall Function(void* self);
int main()
{
    unsigned char colour[2][8]; int i; for (i = 0; i < 16; ++i) colour[0][i] = (unsigned char)(i * 11 + 3);
    CHECK(Function(colour[0]) == colour[0] && Function(colour[1]) == colour[1]); for (i = 0; i < 16; ++i) CHECK(colour[0][i] == (unsigned char)(i * 11 + 3));
}
''')
T['00406800']=(('CUserProfileManager::OnPostDeviceReset() -- always true','Whatever stands in the object.'),4,'''
extern "C" int __fastcall Function(void* self);
int main()
{
    unsigned char object[0x40]; for (int fill = 0; fill < 256; fill += 51) { memset(object, fill, sizeof object); CHECK((unsigned char)Function(object) == 1); for (int i = 0; i < 0x40; ++i) CHECK(object[i] == fill); }
}
''')
for r,nm,o in (('00445ba0','IsToggleSneak','0x4A'),('00445bb0','IsToggleExpressionShift','0x4C'),('00445bc0','IsRequireAttackButtonHeldForFlourish','0x4D')):
    T[r]=(('CGamePlayerInterface::%s() const -- the flag at +%s of the controls definition (+0x7A0)'%(nm,o),'Only that byte counts.'),4,'''
extern "C" bool __fastcall Function(const void* self);
static unsigned char g_interface[0x800], g_def[0x80];
int main()
{
    memset(g_interface, 0x5A, sizeof g_interface); At<void*>(g_interface, 0x7A0) = g_def;
    for (int other = 0; other < 2; ++other) for (int flag = 0; flag < 2; ++flag) { memset(g_def, other, sizeof g_def); g_def[%s] = (unsigned char)flag; CHECK(Function(g_interface) == (flag != 0)); }
}
'''%o)
T['0040e1e0']=(('CPersistContext::GetDefaultVal<CCharString>() -- an empty string: made, copied into the result, destroyed','The order of the three calls and the two objects.'),4,'''
extern "C" void* __fastcall Function(void* result);
static long g_result[2]; static void* g_local;
extern "C" void* __fastcall Construct(void* self) { CHECK(self != g_result); g_local = self; *(long*)self = 0x1234; Log("construct"); return self; }
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { CHECK(self == g_result && other == g_local && *(const long*)other == 0x1234); *(long*)self = 0x1234; Log("copy"); return self; }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_local); Log("destroy"); }
ALT ??0CCharString@@QAE@XZ = Construct/4
ALT ??0CCharString@@QAE@ABV0@@Z = Copy/12
ALT ??1CCharString@@QAE@XZ = Destroy/4
int main()
{
    g_result[1] = 7; for (int i = 0; i < 3; ++i) { g_result[0] = 0; CHECK(Function(g_result) == g_result); EXPECT("construct copy destroy "); CHECK(g_result[0] == 0x1234 && g_result[1] == 7); }
}
''')
T['0041ce6a']=(('NUISystem::CManager::ClearErrorMessage() -- takes the flag back (+0x9C), hides the message (+0xA0), deletes it and forgets it','A message that takes itself away while it is hidden is not deleted a second time.'),4,'''
extern "C" void __fastcall Function(void* self);
static unsigned char g_manager[0xB0]; static void* g_table[0x40]; static void** g_messages[2] = { g_table, g_table }; static bool g_gone; static int g_which;
#define g_message g_messages[g_which]                                 // two addresses, one with and one without the bit 4
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void* __fastcall Delete(void* self, void*, unsigned int flags) { CHECK(self == &g_message && flags == 1 && g_manager[0x9C] == 0); Log("delete"); return self; }
static void __fastcall ChangeState(void* self, void*, unsigned long state) { CHECK(self == &g_message && state == 0 && g_manager[0x9C] == 0); if (g_gone) At<void*>(g_manager, 0xA0) = 0; Log("hide"); }
int main()
{
    int i; for (i = 0; i < 0x40; ++i) g_table[i] = (void*)Wrong; g_table[0] = (void*)Delete; g_table[0x30] = (void*)ChangeState;
    for (int k = 0; k < 4; ++k) { g_gone = k & 1; g_which = k >> 1; memset(g_manager, 0x5A, sizeof g_manager); At<void*>(g_manager, 0xA0) = &g_message; Function(g_manager); EXPECT(g_gone ? "hide " : "hide delete ");
        for (i = 0; i < 0xB0; ++i) CHECK(g_manager[i] == (i == 0x9C || (i >= 0xA0 && i < 0xA4) ? 0 : 0x5A)); }
}
''')
T['0041e61b']=(('ShowErrorMessage(ERRORMESSAGE_TYPE) -- hands the type to the one user interface manager','Both types and a third number.'),4,'''
extern "C" void __fastcall Function(long type);
static long g_manager, g_type;
extern "C" void* __fastcall GetInstance() { Log("instance"); return &g_manager; }
extern "C" void __fastcall Show(void* self, void*, long type) { CHECK(self == &g_manager && type == g_type); Log("show"); }
ALT ?GetInstance@CManager@NUISystem@@SIPAV12@XZ = GetInstance/0
ALT ?ShowErrorMessage@CManager@NUISystem@@QAEXW4ERRORMESSAGE_TYPE@@@Z = Show/12
int main()
{
    for (g_type = 0; g_type < 3; ++g_type) { Function(g_type); EXPECT("instance show "); }
}
''')
T['004379f0']=(('CPlayerGui::HideScreenshotMessage() -- the counter (+0x2C) of the drawer of the NPC names (+0x248) becomes -1','Nothing else changes.'),4,'''
extern "C" void __fastcall Function(void* self);
static unsigned char g_gui[0x260]; static long g_drawer[0x20];
int main()
{
    int i; memset(g_gui, 0x5A, sizeof g_gui); memset(g_drawer, 0x5A, sizeof g_drawer); At<void*>(g_gui, 0x248) = g_drawer; Function(g_gui);
    for (i = 0; i < 0x20; ++i) CHECK(g_drawer[i] == (i == 11 ? -1 : 0x5A5A5A5A)); for (i = 0; i < 0x260; ++i) CHECK((i >= 0x248 && i < 0x24C) || g_gui[i] == 0x5A); CHECK(At<void*>(g_gui, 0x248) == g_drawer);
}
''')
for r,arg in (('0044a5a0',0),('0048bd00',1)):
    T[r]=(('CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(%s) -- the base constructor, then the class table%s'%('CThingPlayerCreature*' if arg else '',', then the item through SetPItem' if arg else ''),'The table that is written holds the deleting destructor of this class in slot 0.'),12 if arg else 4,'''
extern "C" void* __fastcall Function(void* self%s);
static long g_pointer[4], g_item;
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_pointer); g_pointer[0] = 1; g_pointer[1] = 0; Log("base"); return self; }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { CHECK(self == g_pointer && item == &g_item && g_pointer[0] != 1 && g_pointer[1] == 0); g_pointer[1] = (long)item; Log("set"); }
extern "C" void* __fastcall DestroyBase(void* self) { CHECK(self == g_pointer); Log("destroy"); return self; }
ALT ??0CBaseIntelligentPointer@@QAE@XZ = Base/4
ALT ??1CBaseIntelligentPointer@@UAE@XZ = DestroyBase/4
%sint main()
{
    g_pointer[2] = 0x5A5A5A5A; CHECK(Function(g_pointer%s) == g_pointer); EXPECT("base %s"); CHECK(g_pointer[1] == %s && g_pointer[2] == 0x5A5A5A5A && g_pointer[0] != 1);
    typedef void* (__fastcall* Slot)(void*, void*, unsigned int); void** table = (void**)g_pointer[0]; CHECK(((Slot)table[0])(g_pointer, 0, 0) == g_pointer); EXPECT("destroy ");
}
'''%((', void*, void* item','ALT ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z = SetItem/12\n',', 0, &g_item','set ','(long)&g_item') if arg else ('','','','','0')))
T['0045c549']=(('CSoundThemeDef::Copy(const CDefClassBase*) -- the assignment of the class','Object and argument go on as they are.'),12,'''
extern "C" void __fastcall Function(void* self, void*, const void* other);
static long g_def, g_other;
extern "C" void* __fastcall Assign(void* self, void*, const void* other) { CHECK(self == &g_def && other == &g_other); Log("assign"); return self; }
ALT ??4CSoundThemeDef@@QAEAAV0@ABV0@@Z = Assign/12
int main()
{
    Function(&g_def, 0, &g_other); EXPECT("assign ");
    for (int i = 0; i < 1000000; ++i) { Function(&g_def, 0, &g_other); g_log[0] = 0; }
}
''')
T['0048bc40']=(('CThing::IsIncludedInThingScans() const -- in the scans (4) and activated (8), not dead (1), not in limbo (0x20)','Every value of the byte at +0x91, with the bytes round it full and empty.'),4,'''
extern "C" bool __fastcall Function(const void* self);
static unsigned char g_thing[0xA0];
int main()
{
    for (int round = 0; round < 2; ++round) for (int state = 0; state < 256; ++state) { memset(g_thing, round ? 0xFF : 0, sizeof g_thing); g_thing[0x91] = (unsigned char)state; CHECK(Function(g_thing) == ((state & 0x2D) == 0x0C)); }
}
''')
T['0049dbd0']=(('CWorld::PopDontPopulateNextLoadedRegion() -- gives the flag at +0xD8 and takes it back','A second question gets false.'),4,'''
extern "C" bool __fastcall Function(void* self);
static unsigned char g_world[0x100];
int main()
{
    for (int flag = 0; flag < 2; ++flag) { memset(g_world, 0x5A, sizeof g_world); g_world[0xD8] = (unsigned char)flag; CHECK(Function(g_world) == (flag != 0)); CHECK(!Function(g_world)); for (int i = 0; i < 0x100; ++i) CHECK(g_world[i] == (i == 0xD8 ? 0 : 0x5A)); }
}
''')
T['004ae9d0']=(('CNetworkClient::Update(long, unsigned long, unsigned long) -- a local game (+0x2662) keeps the frame and the two checksums','A game over the network keeps nothing.'),20,'''
extern "C" void __fastcall Function(void* self, void*, long frame, unsigned long checksum1, unsigned long checksum2);
static unsigned char g_client[0x2680];
int main()
{
    for (int local = 0; local < 2; ++local) { memset(g_client, 0x5A, sizeof g_client); g_client[0x2662] = (unsigned char)local; Function(g_client, 0, 0x11111111, 0x22222222, 0x33333333);
        for (int i = 0; i < 0x2680; ++i) CHECK(g_client[i] == (i == 0x2662 ? local : !local || i < 0x266C || i >= 0x2678 ? 0x5A : i < 0x2670 ? 0x11 : i < 0x2674 ? 0x22 : 0x33)); }
}
''')
T['004c7770']=(('CThing::SetAsActivated(bool) -- bit 3 of the state byte +0x91','The other bits and bytes stay, for every start value.'),12,'''
extern "C" void __fastcall Function(void* self, void*, bool activated);
static unsigned char g_thing[0xA0];
int main()
{
    for (int state = 0; state < 256; ++state) for (int on = 0; on < 2; ++on) { memset(g_thing, 0x5A, sizeof g_thing); g_thing[0x91] = (unsigned char)state; Function(g_thing, 0, on != 0); for (int i = 0; i < 0xA0; ++i) CHECK(g_thing[i] == (i == 0x91 ? (state & ~8) | on * 8 : 0x5A)); }
}
''')
T['004d4033']=(('CShopItem::CShopItem() -- price multiplier and restock period 1, the five others 0','Every word of the object.'),4,'''
extern "C" void* __fastcall Function(void* self);
int main()
{
    long item[10]; float one = 1.0f; memset(item, 0x5A, sizeof item); CHECK(Function(item) == item);
    for (int i = 0; i < 10; ++i) CHECK(item[i] == (i == 1 ? *(long*)&one : i == 3 ? 1 : i < 7 ? 0 : 0x5A5A5A5A));
}
''')
T['005191e0']=(('NThingMap::CThingMapManager::CThingMapManager() -- the base, the class table, no numbers, an empty list of maps and an empty set of active maps','Every word of the object; the head of the set is one block of 20 bytes that names itself on both sides.'),4,'''
extern "C" void* __fastcall Function(void* self);
#include <malloc.h>
static long g_manager[12];
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_manager); g_manager[0] = 1; Log("base"); return self; }
ALT ??0CBaseClassNonCopyable = Base/4
int main()
{
    memset(g_manager, 0x5A, sizeof g_manager); Litter(20); CHECK(Function(g_manager) == g_manager); EXPECT("base "); CHECK(g_manager[0] != 1); const long* head = (const long*)g_manager[8]; CHECK(head && _msize((void*)head) == 20 && !(head[0] & 0xFF) && head[1] == 0 && head[2] == (long)head && head[3] == (long)head);
    for (int i = 1; i < 12; ++i) CHECK(g_manager[i] == (i == 1 || i > 9 ? 0x5A5A5A5A : i == 8 ? (long)head : 0));
}
''')
T['00557840']=(('NUISystem::CKeyRedefiner::ResetButtonCounts() -- both counters become 0','The words beside them stay.'),0,'''
extern "C" void __fastcall Function();
extern "C" { long g_context[3] = { 5, 6, 7 }; long g_quick[3] = { 8, 9, 10 }; }
extern "C" long g_contextAt; extern "C" long g_quickAt;
ALTD ?ContextButtonCount@CKeyRedefiner@NUISystem@@0JA = g_context
ALTD ?QuickAccessButtonCount@CKeyRedefiner@NUISystem@@0JA = g_quick
int main()
{
    Function(); CHECK(g_context[0] == 0 && g_context[1] == 6 && g_quick[0] == 0 && g_quick[1] == 9 && g_context[2] == 7 && g_quick[2] == 10);
}
'''.replace('extern "C" long g_contextAt; extern "C" long g_quickAt;\n',''))
T['0057a5b6']=(('CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault() -- the flag at +0x174 becomes true','Nothing else changes.'),4,'''
extern "C" void __fastcall Function(void* self);
static unsigned char g_stats[0x200];
int main()
{
    for (int flag = 0; flag < 2; ++flag) { memset(g_stats, 0x5A, sizeof g_stats); g_stats[0x174] = (unsigned char)flag; Function(g_stats); for (int i = 0; i < 0x200; ++i) CHECK(g_stats[i] == (i == 0x174 ? 1 : 0x5A)); }
}
''')
T['0082a460']=(('CMiniMapDisplay::CMiniMapDisplay() -- one map handle, an empty marker list, no mini-maps, a closed flash to opaque black','Every byte that the constructor writes, against a model; the head of the marker list is a block of 0x18 bytes that names itself on both sides; the order of the calls.'),4,'''
#include <malloc.h>
extern "C" void* __fastcall Function(void* self);
static unsigned char g_display[0xD0], g_model[0xD0];
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_display); At<long>(g_display, 0) = 1; Log("base"); return self; }
extern "C" void* __fastcall Handles(void* self, void*, unsigned int count) { CHECK(self == g_display + 4 && count == 1 && At<long>(g_display, 0) != 1); Log("handles"); return self; }
extern "C" void* __fastcall Region(void* self) { CHECK(self == g_display + 0x54); Log("region"); return self; }
ALT ??0CBaseClassNonCopyable@@IAE@XZ = Base/4
ALT ??0?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@I@Z = Handles/12
ALT ??0CRegionMinimap@@QAE@XZ = Region/4
int main()
{
    int i; for (int round = 0; round < 4; ++round) {
        memset(g_display, 0x5A, sizeof g_display); Litter(0x18); Dirty(); CHECK(Function(g_display) == g_display); EXPECT("base handles region ");
        memset(g_model, 0x5A, sizeof g_model); static const unsigned char zero[] = { 0x10, 16, 0x24, 1, 0x30, 2, 0x34, 8, 0x40, 20, 0xB8, 5 }; for (i = 0; i < (int)sizeof zero; i += 2) memset(g_model + zero[i], 0, zero[i + 1]); At<unsigned long>(g_model, 0x3C) = 0xFF000000;
        long* head = At<long*>(g_display, 0x20); CHECK(head && _msize(head) == 0x18 && head[0] == (long)head && head[1] == (long)head); At<long*>(g_model, 0x20) = head; CHECK(At<long>(g_display, 0) != 1); At<long>(g_model, 0) = At<long>(g_display, 0);
        for (i = 0; i < 0xD0; ++i) if (g_display[i] != g_model[i]) { printf("byte +%x\\n", i); ++g_fails; } free(head);
    }
}
''')
T['0082a500']=(('CMiniMapDisplay::AddAutoMarker(thing, graphic_index) -- puts a marker for the thing at the end of the list','A graphic index of 0 or less adds nothing; the marker names the thing, keeps the index and is an automatic one; the temporary is destroyed after the insertion.'),16,'''
#include <malloc.h>
extern "C" void __fastcall Function(void* self, void*, void* thing, long graphic_index);
struct Node { Node* next; Node* prev; char marker[16]; };
static char g_display[0xC0], g_thing[8]; static Node g_end; static int g_alive;
extern "C" void* __fastcall Construct(void* self) { At<void*>(self, 4) = 0; ++g_alive; Log("construct"); return self; }
extern "C" void* __fastcall GetItem(void* self) { Log("get"); return At<void*>(self, 4); }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { At<void*>(self, 4) = item; Log("set"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(At<void*>(self, 4) == g_thing); At<void*>(self, 4) = 0; --g_alive; Log("destroy"); }
ALT ??0CBaseIntelligentPointer@@ = Construct/4
ALT ?GetPItem@CBaseIntelligentPointer@@ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@ = SetItem/12
ALT ??1CBaseIntelligentPointer@@ = Destroy/4
int main()
{
    static const long index[] = { 1, 7, 0, -1, 0x7FFFFFFF, (long)0x80000000, 300 };
    for (int round = 0; round < 4; ++round) {
        memset(g_display, 0x5A, sizeof g_display); At<Node*>(g_display, 0x20) = &g_end; g_end.next = g_end.prev = &g_end; Node* last = &g_end; g_alive = 0;
        for (int i = 0; i < 7; ++i) {
            Dirty(); Litter(0x18); Function(g_display, 0, g_thing, index[i]);
            if (index[i] <= 0) { EXPECT(""); CHECK(g_end.prev == last && last->next == &g_end); continue; }
            EXPECT("construct set construct get set destroy "); Node* made = g_end.prev;
            CHECK(made != last && last->next == made && made->prev == last && made->next == &g_end && _msize(made) == 0x18);
            CHECK(At<void*>(made->marker, 4) == g_thing && At<long>(made->marker, 8) == index[i] && At<unsigned char>(made->marker, 12) == 1); last = made;
        }
        CHECK(g_alive == 4 && At<Node*>(g_display, 0x20) == &g_end); for (int b = 0; b < 0xC0; ++b) if (b < 0x20 || b > 0x23) CHECK(g_display[b] == 0x5A);
        while (g_end.next != &g_end) { Node* gone = g_end.next; g_end.next = gone->next; free(gone); }
    }
}
''')
T['0082c4c0']=(('CMiniMapDisplay::CMarkerInfo::CMarkerInfo(thing, graphic_index, auto_marker) -- a marker of the mini-map for the thing','The pointer base is made, then gets the thing; index and flag are kept, nothing behind the flag is written.'),20,'''
extern "C" void* __fastcall Function(void* self, void*, void* thing, long graphic_index, unsigned int auto_marker);
static unsigned char g_marker[24], g_thing[8];
extern "C" void* __fastcall Construct(void* self) { CHECK(self == g_marker); At<long>(g_marker, 0) = 1; At<void*>(g_marker, 4) = 0; Log("construct"); return self; }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { CHECK(self == g_marker && At<long>(g_marker, 0) != 1); At<void*>(self, 4) = item; Log("set"); }
extern "C" void* __fastcall GetItem(void*) { Log("get"); return 0; }
extern "C" void __fastcall Destroy(void*) { Log("destroy"); }
ALT ??0CBaseIntelligentPointer@@ = Construct/4
ALT ?GetPItem@CBaseIntelligentPointer@@ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@ = SetItem/12
ALT ??1CBaseIntelligentPointer@@ = Destroy/4
int main()
{
    static const long index[] = { 42, -1, 0, 0x7FFFFFFF };
    for (int i = 0; i < 4; ++i) for (int on = 0; on < 2; ++on) {
        memset(g_marker, 0x5A, sizeof g_marker); Dirty(); CHECK(Function(g_marker, 0, g_thing, index[i], on) == g_marker); EXPECT("construct set ");
        CHECK(At<void*>(g_marker, 4) == g_thing && At<long>(g_marker, 8) == index[i] && g_marker[12] == on);
        for (int b = 13; b < 24; ++b) CHECK(g_marker[b] == 0x5A);
    }
}
''')
def ALLOC(r,cls,size,ctor,thing=1):
    T[r]=(('%s::Alloc(%s) -- a new object of %s bytes%s'%(cls,'CThing&' if thing else '',size,', made for the thing' if thing else ''),'Without memory the answer is 0 and nothing is constructed.'),4 if thing else 0,'''
extern "C" void* __fastcall Function(%s);
static long g_memory[4], g_thing; static void* g_block;
void* operator new(unsigned int size) { CHECK(size == %s); Log("new"); return g_block; }
extern "C" void* __fastcall Construct(void* self%s) { CHECK(self == g_memory%s); Log("construct"); return self; }
ALT %s = Construct/%d
int main()
{
    g_block = g_memory; CHECK(Function(%s) == g_memory); EXPECT("new construct "); g_block = 0; CHECK(!Function(%s)); EXPECT("new ");
}
'''%(('void* thing',size,', void*, void* thing',' && thing == &g_thing',ctor,12,'&g_thing','&g_thing') if thing else ('',size,'','',ctor,4,'','')))
import glob as _g
for r in ('004d4759','004d4a99','004d4acc','004d4b12','004d5896','004d5aaa','004d8942','004daf4b','004db124','004dc821'):
    t=open(L+'nx1/v/%s.cpp'%r).read(); c=re.search(r'FASTCALL (\w+)::Alloc',t)[1]; ALLOC(r,c,re.search(r'operator new\((0x\w+)\)',t)[1],'??0%s@@QAE@AAVCThing@@@Z'%c)
ALLOC('004d805c','CChestDef','0x3c','??0CChestDef@@QAE@XZ',0)
