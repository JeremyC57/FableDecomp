// Behaviour test for 0x007B8CC0: CTCTavernTable::GetServingPoint(...) -- the first seat that needs a drink or food, or has food to take away, and for which a place to stand is free
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }

// Text: one pointer to letters and length, 0 for an empty one. A parameter by value belongs to the function that gets it.
struct Text { const char* Chars; long Length; char Letters[40]; }; static int g_texts;
static Text* New(const char* a, const char* b) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Letters, a); strcat(t->Letters, b); t->Chars = t->Letters; t->Length = strlen(t->Letters); ++g_texts; return t; }
static void Free(Text* t) { if (t) { CHECK(t->Length >= 0 && g_texts > 0); --g_texts; t->Length = -1; t->Letters[0] = '?'; free(t); } }
extern "C" void* __fastcall MakeText(Text** self, void*, const char* text, long length) { CHECK(length == -1); *self = New(text, ""); return self; }
extern "C" void* __fastcall NoText(Text** self) { *self = 0; return self; }
extern "C" void* __fastcall CopyText(Text** self, void*, Text* const* other) { *self = New((*other)->Chars, ""); return self; }
extern "C" void __fastcall FreeText(Text** self) { Free(*self); *self = (Text*)4; }
extern "C" void* __fastcall AddText(Text** self, void*, Text* const* other) { Text* t = New((*self)->Chars, (*other)->Chars); Free(*self); *self = t; return self; }
extern "C" void* __fastcall Join(Text** out, const char* a, Text* const* b) { *out = New(a, (*b)->Chars); return out; }
extern "C" void* __fastcall Part(Text* const* self, void*, Text** out, unsigned long start, unsigned long count) { CHECK(count == (unsigned long)(*self)->Length && start <= count); *out = New((*self)->Chars + start, ""); return out; }
extern "C" long __fastcall ToNumber(Text* const* text) { return atol((*text)->Chars); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@NoText@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeText@4")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@Join@12")
#pragma comment(linker, "/alternatename:?GetSubString@CCharString@@QBE?AV1@KK@Z=@Part@20")
#pragma comment(linker, "/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=@ToNumber@4")

// The named points of the table: which are in use is a bit of g_full. A point for the maid is there or not, by the bit of its number.
static const char* const g_lists[8][5] = { { 0 }, { "SIT_1" }, { "SIT_2", "SIT_3", "SIT_12", "GAME_MASTER_1" }, { "GAME_MASTER_2", "SIT_1", "GAME_MASTER_3", "MAID_01" }, { "SIT_0", "SIT_1" }, { "SIT_13" }, { "SIT_4", "SIT_5", "SIT_6", "SIT_7" }, { "SIT_11", "GAME_MASTER_12", "GAME_MASTER_1" } };
static const char* const* g_list; static int g_full, g_maids; static char g_pointsRoom[1024], g_thing[4], g_pos[12], g_facing[24];
static char* g_points;        // the low byte of its address is the flag "occupied": Fable.exe takes the pointer from the place of that parameter when the thing has no named points
static int Find(const char* prefix, bool full, int start) { for (int i = start; i < 5 && g_list[i]; ++i) if (!strncmp(g_list[i], prefix, strlen(prefix)) && ((g_full >> i & 1) != 0) == full) return i; return -1; }
static void Say(const char* what, const char* name, int number) { char text[80]; sprintf(text, "%s:%s:%d", what, name, number); Log(text); }
static bool Look(Text* name, bool full, long* index, long start)
{
    CHECK(!strncmp(name->Chars, "ACTION_POINT_", 13)); char part[40]; strcpy(part, name->Chars + 13); Free(name); Say(full ? "full" : "free", part, start); int i;
    if (!strncmp(part, "MAID_", 5)) { i = atoi(part + 5); CHECK(!full); if (!(g_maids >> i & 1)) return false; *index = 90 + i; return true; }
    i = Find(part, full, start); if (i < 0) return false; *index = i; return true;
}
extern "C" bool __fastcall FindFull(void* self, void*, void* thing, Text* name, long* index, long start) { CHECK(self == g_points && thing == g_thing); return Look(name, true, index, start); }
extern "C" bool __fastcall FindFree(void* self, void*, void* thing, void* pos, void* facing, Text* name, long* index, long start, long reserve) { CHECK(self == g_points && thing == g_thing && pos == g_pos && facing == g_facing && reserve == 1); return Look(name, false, index, start); }
extern "C" void __fastcall SetFree(void* self, void*, long index) { CHECK(self == g_points); Say("release", "", index); }
extern "C" void __fastcall GetName(void* self, void*, long index, Text** name) { CHECK(self == g_points && *name == 0 && index >= 0 && index < 5 && g_list[index]); *name = New("ACTION_POINT_", g_list[index]); }
#pragma comment(linker, "/alternatename:?GetFullNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@VCCharString@@AAJJ@Z=@FindFull@24")
#pragma comment(linker, "/alternatename:?GetFreeNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@VCCharString@@AAJJ_N@Z=@FindFree@36")
#pragma comment(linker, "/alternatename:?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z=@SetFree@12")
#pragma comment(linker, "/alternatename:?GetName@CTCNamedUserActionPoints@@QAEXJAAVCCharString@@@Z=@GetName@16")

struct Pointer { void* Table; void* Item; }; extern "C" void* __fastcall GetItem(const Pointer* self) { return self->Item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")

// A thing: the bit of a component type (+0x20, 32 types a word) and the sorted pairs of type and component (+0x44). The named points are type 0x2E, the tankard 0xBA.
struct Pair { long Type; void* Component; };
static void MakeThing(char* thing, Pair* pairs, int count) { memset(thing, 0, 0x54); for (int i = 0; i < count; ++i) At<unsigned long>(thing, 0x20 + pairs[i].Type / 32 * 4) |= 1ul << pairs[i].Type % 32; At<Pair*>(thing, 0x44) = pairs; At<Pair*>(thing, 0x48) = pairs + count; }
extern "C" bool __fastcall Function(void* self, void*, void* thing, void* pos, void* facing, long* index, long* seat, void** tankard, long mode, void* occupied);
#pragma comment(linker, "/alternatename:@Function@40=?GetServingPoint@CTCTavernTable@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ3PAPAVCThingObject@@W4ServingMode@1@_N@Z")

int main()
{
    enum { TANKARDS = 12, FOOD = 11, SEATS = 10 };
    for (int k = 0; k < 8 * 4 * 2 * 4 * 5 * 4 * 3; ++k) {
        int mode = k / 8 % 4, tank = k / 256 % 5, bits = k / 1280 % 4, i; bool occupied = (k / 32 & 1) != 0, open = k % 97 != 0; g_list = g_lists[k % 8]; g_full = k / 64 % 4 == 0 ? 31 : k / 64 % 4 == 1 ? 0 : k / 64 % 4 == 2 ? 0x15 : 0x1A; g_maids = k / 5120 == 0 ? 0x1FFF : k / 5120 == 1 ? 0 : 0x1555;
        static char parent[0x60], mug[TANKARDS][0x60], cup[TANKARDS][0x10], table[0x60]; static Pair parts[12], held[TANKARDS][6]; static Pointer tankards[TANKARDS + 3], food[FOOD]; static unsigned char used[SEATS + 4]; g_points = g_pointsRoom + ((unsigned long)-(long)g_pointsRoom & 0xFF) + occupied; int named = k / 3 % 7;        // named: 0 to 4 the named points are there, 5 only their bit, 6 nothing
        { static const Pair all[3] = { { 5, 0 }, { 0x2E, 0 }, { 0x90, 0 } }; for (i = 0; i < 12; ++i) { parts[i].Type = 0x10; parts[i].Component = 0; } memcpy(parts, all, sizeof all); parts[1].Component = g_points; MakeThing(parent, parts, 3); if (named == 5) { parts[1].Type = 0x31; At<Pair*>(parent, 0x48) = parts + 2; parts[1].Component = g_points + 256; parts[2].Component = g_points; } else if (named == 6) { parts[1].Type = 0x2A; MakeThing(parent, parts, 3); } } int state[TANKARDS];        // of the tankard: 0 none, 1 a thing that is no tankard, 2 not empty (or no number), 3 empty, 4 empty with the bit but no entry: the entry behind the last one is read
        for (i = 0; i < TANKARDS; ++i) { state[i] = (tank + i * 2) % 5; Pair all[6] = { { 7, 0 }, { 0xBA, cup[i] }, { 0xC0, 0 }, { 0xC1, state[i] == 1 ? (void*)cup[i] : table }, { 0xC2, table }, { 0xC3, table } }; memcpy(held[i], all, sizeof all); if (state[i] == 1) held[i][1].Type = i & 1 ? 0xA2 : 0xB9; MakeThing(mug[i], held[i], 3); if (state[i] == 4) { held[i][1].Type = 0xBC; held[i][1].Component = table; At<Pair*>(mug[i], 0x48) = held[i] + 2; held[i][2].Component = cup[i]; } At<float>(cup[i], 0xC) = state[i] == 2 ? i & 1 ? 0.5f : -1.0f : 0.0f; if (state[i] == 2 && i % 3 == 0) At<long>(cup[i], 0xC) = 0x7FC00000; tankards[i].Item = state[i] ? mug[i] : 0; }
        for (i = 0; i < FOOD; ++i) food[i].Item = i + bits & 1 ? mug[0] : 0; for (i = 0; i < SEATS; ++i) used[i] = (unsigned char)(i / 2 + bits & 1);
        for (i = 0; i < 3; ++i) tankards[TANKARDS + i].Item = mug[0]; for (i = 0; i < 4; ++i) used[SEATS + i] = 1; memset(table, 0x5A, sizeof table); At<void*>(table, 0x24) = tankards + TANKARDS + 3; At<void*>(table, 0x3C) = used + SEATS + 4; At<void*>(table, 4) = parent; At<Pointer*>(table, 0x1C) = tankards; At<Pointer*>(table, 0x20) = tankards + TANKARDS; At<Pointer*>(table, 0x28) = food; At<Pointer*>(table, 0x2C) = food + FOOD; At<unsigned char*>(table, 0x34) = used; At<unsigned char*>(table, 0x38) = used + SEATS; At<long>(table, 0x48) = 17; At<long>(table, 0x4C) = 25; table[0x5C] = open; char before[0x60]; memcpy(before, table, sizeof before);
        // What should happen, seat by seat.
        long wantIndex = -7, wantSeat = -8; void* wantMug = 0; bool wantResult = false; static char want[2048]; want[0] = 0; char step[80]; int start = 0;
        while (open) {
            int point = Find("SIT_", occupied, start); sprintf(step, "%s:SIT_:%d ", occupied ? "full" : "free", start); strcat(want, step);
            if (occupied && point < 0) { sprintf(step, "full:GAME_MASTER_:%d ", start); strcat(want, step); point = Find("GAME_MASTER_", true, start); } wantIndex = point; if (point < 0) break;
            if (!occupied) { sprintf(step, "release::%d ", point); strcat(want, step); }
            int number = atoi(strrchr(g_list[point], '_') + 1), seat = number - 1; bool needs = false;
            if (mode < 3 && (number < 1 || number > (mode == 0 ? TANKARDS : FOOD))) break;
            if (mode == 0) { if (state[seat] < 2) break; needs = state[seat] > 2 && (seat < SEATS && used[seat]) == occupied; } else if (mode < 3) needs = (food[seat].Item != 0) == (mode == 2);
            if (needs) { if (mode == 0) wantMug = mug[seat]; sprintf(step, "free:MAID_%02d:0 ", number); strcat(want, step); if (g_maids >> number & 1) { wantIndex = 90 + number; wantSeat = seat; wantResult = true; break; } }
            start = point + 1;
        }
        long index = -7, seat = -8; void* got = 0; bool result = Function(table, 0, g_thing, g_pos, g_facing, &index, &seat, &got, mode, named == 6 ? g_points : g_points + 256);
        EXPECT(want); CHECK(result == wantResult && index == wantIndex && seat == wantSeat && got == wantMug && g_texts == 0 && !memcmp(before, table, sizeof before)); g_texts = 0;
    }
    printf(g_fails ? "007b8cc0_TEST FAIL\n" : "007b8cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
