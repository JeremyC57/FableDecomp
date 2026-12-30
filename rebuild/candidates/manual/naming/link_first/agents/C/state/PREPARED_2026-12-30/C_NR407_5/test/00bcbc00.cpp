// Behaviour test for 0x00BCBC00: CEngineInternalPrimitiveSpriteTrail::Update(primitive, flags) -- the description is taken over; the new points start the trail, or go round in it when it is kept up, and the points that are there move by the offset
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0xC0], g_from[0x90];
extern "C" void __fastcall SetFade(void* self, void*, float start) { CHECK(self == g_self && start == 77.5f); Log("fade"); }
#pragma comment(linker, "/alternatename:?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z=@SetFade@12")
struct Entry { float X, Y, Z, Width; }; struct Entries { Entry* First; Entry* Last; Entry* End; }; struct Node { Node* Next; Node* Previous; Entry Point; }; extern "C" { extern const float g_delta; const float g_delta = 1e-4f; } static Entry g_store[24];
extern "C" Entry* __fastcall Erase(Entries* self, void*, Entry* first, Entry* last) { CHECK(self == &At<Entries>(g_self, 0x68) && last == self->Last && first >= self->First && first < last); self->Last = first; Log("erase"); return first; }
extern "C" void __fastcall Insert(Entries* self, void*, Entry* at, unsigned int count, const Entry* value) { CHECK(self == &At<Entries>(g_self, 0x68) && at == self->Last && self->Last + count <= g_store + 24); while (count--) { self->Last->X = self->Last->Y = self->Last->Z = self->Last->Width = -9; ++self->Last; } Log("insert"); }
extern "C" void __fastcall Resize(Entries* self, void*, unsigned int count) { CHECK(self == &At<Entries>(g_self, 0x68) && count <= 24); self->Last = self->First + count; Log("resize"); }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_delta")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@V?$allocator@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@@std@@@std@@QAEPAVCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@PAV34@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@V?$allocator@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@@std@@@std@@QAEXPAVCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@IABV34@@Z=@Insert@20")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@V?$allocator@VCSpriteTrailEntry@CEngineInternalPrimitiveSpriteTrail@@@std@@@std@@QAEXI@Z=@Resize@12")
extern "C" void __fastcall Function(void* self, void*, const void* primitive, unsigned long flags);
#pragma comment(linker, "/alternatename:@Function@16=?Update@CEngineInternalPrimitiveSpriteTrail@@UAEXABVCEnginePrimitive@@K@Z")

int main()
{
    static const float offsets[7][3] = { { 0, 0, 0 }, { 5e-5f, 5e-5f, 5e-5f }, { 2, 0, 0 }, { 0, -3, 0 }, { 0, 0, 4 }, { 6e-5f, 6e-5f, 6e-5f }, { 0, 0, 0 } }; float none[3] = { 0, 0, 0 }; *(unsigned long*)none = 0x7FC00000;        // none: no number
    for (int k = 0; k < 2 * 7 * 5 * 5 * 3 * 2; ++k) {
        bool keep = (k & 1) != 0; const float* offset = k / 2 % 7 == 6 ? none : offsets[k / 2 % 7]; int had = k / 14 % 5, fresh = k / 70 % 5, longest = 2 + k / 350 % 3 * 2, next = k / 1050 ? had + 5 : had / 2, i; bool moves = k / 2 % 7 >= 2 && k / 2 % 7 != 6;
        for (i = 0; i < (int)sizeof g_from; ++i) g_from[i] = (char)(i * 3 + k); memset(g_self, 0x5A, sizeof g_self);
        for (i = 0; i < 24; ++i) { g_store[i].X = 100.0f + i; g_store[i].Y = 200.0f + i; g_store[i].Z = 300.0f + i; g_store[i].Width = 400.0f + i; } Entries start = { g_store, g_store + had, g_store + 24 }; At<Entries>(g_self, 0x68) = start; At<long>(g_self, 0x74) = next;
        static Node head, node[5]; Node* last = &head; for (i = 0; i < fresh; ++i) { node[i].Point.X = 10.0f + i; node[i].Point.Y = 20.0f + i; node[i].Point.Z = 30.0f + i; node[i].Point.Width = 40.0f + i; last->Next = &node[i]; last = &node[i]; } last->Next = &head;
        At<void*>(g_from, 0xC) = &head; g_from[0x10] = keep; At<long>(g_from, 0x14) = longest; At<float>(g_from, 0x34) = 77.5f; memcpy(g_from + 0x38, offset, 12);
        char want[sizeof g_self]; memcpy(want, g_self, sizeof want); At<long>(want, 0xC) = 0x1234 + k; memcpy(want + 0x48, g_from + 0x14, 0x20); memcpy(want + 0x78, g_from + 0x44, 2); memcpy(want + 0x80, g_from + 0x48, 4); memcpy(want + 0x7C, g_from + 0x4C, 4); memcpy(want + 0x84, g_from + 0x50, 48);
        // the same on plain arrays
        Entry model[24]; memcpy(model, g_store, sizeof model); int size, at = 0; const char* steps = "resize fade ";
        if (keep) { if (moves) for (i = 0; i < had; ++i) { model[i].X += offset[0]; model[i].Y += offset[1]; model[i].Z += offset[2]; }
            size = had + fresh > longest ? longest : had + fresh; steps = size < had ? "erase fade " : "insert fade "; for (i = had; i < size; ++i) model[i].X = model[i].Y = model[i].Z = model[i].Width = -9; at = next % longest; }
        else size = fresh;
        for (i = 0; i < fresh; ++i) { if (keep && at >= size) at = 0; model[at++] = node[i].Point; }
        Function(g_self, 0, g_from, 0x1234 + k); EXPECT(steps); CHECK(At<Entries>(g_self, 0x68).Last == g_store + size && At<long>(g_self, 0x74) == at && !memcmp(model, g_store, size * sizeof(Entry)));
        memcpy(want + 0x68, g_self + 0x68, 0x10); CHECK(!memcmp(want, g_self, sizeof want));
    }
    printf(g_fails ? "00bcbc00_TEST FAIL\n" : "00bcbc00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
