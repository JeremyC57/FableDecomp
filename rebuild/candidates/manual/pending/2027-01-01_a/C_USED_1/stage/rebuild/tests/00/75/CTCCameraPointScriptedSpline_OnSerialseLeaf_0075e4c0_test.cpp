// Behaviour test for 0x0075E4C0: CTCCameraPointScriptedSpline::OnSerialseLeaf
// Written as text and as binary: every field by name and value, the keys relative to the thing. Read as binary (mode 2): the same values in the same order out of the stream. Read as text: the keys are appended, the selection is the end, defaults come in when asked for. No string is left over.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@VCCharString@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@VCCharString@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unused")
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x60000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Str { char* Text; }; struct Key { float Delta, Pos[3], Look[3], View, Roll, Speed, Duration, Pause; Str Event; float Fraction; };
extern "C" void __fastcall Function(char* self, void*, char* context);
#pragma comment(linker, "/alternatename:@Function@12=?OnSerialseLeaf@CTCCameraPointScriptedSpline@@UAEXAAVCPersistContext@@@Z")
static char g_all[8192]; static int g_strings, g_grown; static void Say(const char* text) { strcat(g_all, text); } static const char* g_name = "";
static char* Copy(const char* text) { char* p = (char*)malloc(strlen(text) + 1); strcpy(p, text); return p; }
extern "C" Str* __fastcall Empty(Str* self) { ++g_strings; self->Text = Copy(""); return self; }
extern "C" Str* __fastcall CopyStr(Str* self, void*, const Str* x) { ++g_strings; self->Text = Copy(x->Text); return self; }
extern "C" const Str* __fastcall AssignStr(Str* self, void*, const Str* x) { CHECK(self->Text != 0); self->Text = Copy(x->Text); return self; }
extern "C" void __fastcall FreeStr(Str* self) { --g_strings; CHECK(self->Text != 0 && self->Text != (char*)0x5B5B5B5B); self->Text = 0; }
extern "C" const char* __fastcall Chars(const Str* self) { return self->Text; }
static Str* Join(Str* r, const char* a, const char* b) { char t[200]; strcpy(t, a); strcat(t, b); ++g_strings; r->Text = Copy(t); return r; }
extern "C" Str* __fastcall AddText(Str* r, const Str* a, const char* b) { return Join(r, a->Text, b); }
extern "C" Str* __fastcall AddStr(Str* r, const char* a, const Str* b) { return Join(r, a, b->Text); }
extern "C" Str* __fastcall Number(Str* r, long n) { char t[20]; sprintf(t, "%ld", n); return Join(r, t, ""); }
static char g_self[0xD0], g_context[0x30], g_world[0x40]; static int g_bank, g_thing, g_out; static float g_place[3] = { 10, 20, 30 };
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return g_world; }
extern "C" Str* __fastcall Symbol(void* bank, void*, Str* r, unsigned long index) { CHECK(bank == &g_bank); char t[20]; sprintf(t, "anim%lu", index); return Join(r, t, ""); }
extern "C" float* __fastcall Place(void* thing) { CHECK(thing == &g_thing); return g_place; }
extern "C" void __fastcall Check(void* c, void*, const char* name) { CHECK(c == g_context); g_name = name; }
static bool Ends(const char* s, const char* e) { return strlen(s) >= strlen(e) && !strcmp(s + strlen(s) - strlen(e), e); }
static void Value(const char* name, const void* p) { char t[200]; const float* f = (const float*)p; if (Ends(name, "Position") || Ends(name, "LookDirection")) sprintf(t, "%s=%g,%g,%g ", name, f[0], f[1], f[2]); else if (Ends(name, "Event")) sprintf(t, "%s=%s ", name, ((const Str*)p)->Text); else if (Ends(name, "NumKeyCameras")) sprintf(t, "%s=%ld ", name, *(const long*)p); else sprintf(t, "%s=%g ", name, f[0]); Say(t); }
struct Item { void* Table; void* Object; };
extern "C" void __fastcall SaveText(void* c, void*, const char* name, const Item* item) { CHECK(c == g_context && !strcmp(name, g_name)); Value(name, item->Object); }
extern "C" void __fastcall WriteFloat(void* out, void*, float v) { CHECK(out == &g_out); Value(g_name, &v); }
extern "C" void __fastcall WriteLong(void* out, void*, long v) { CHECK(out == &g_out); Value(g_name, &v); }
extern "C" void __fastcall WriteVector(void* out, void*, const float* v) { CHECK(out == &g_out); Value(g_name, v); }
extern "C" void __fastcall WriteString(void* out, void*, const Str* v) { CHECK(out == &g_out); Value(g_name, v); }
static int g_keys; static bool g_there, g_missing;                                             // what the text to be read holds
extern "C" void __fastcall LoadText(void* c, void*, const char* name, Item* item)
{
    static const char* const field[] = { "Position", "LookDirection", "FOV", "ShuttleSpeed", "Duration", "PauseTime", "Event", "AnimationSpeed", "RollAngle" };
    CHECK(c == g_context && !strcmp(name, g_name)); float* f = (float*)item->Object; if (g_there && !strcmp(name, "NumKeyCameras")) { *(long*)f = g_keys; return; } if (!g_there || g_missing) { Value(name, f); return; }
    if (!strcmp(name, "TimeToPlay")) { *f = 71; return; } if (!strcmp(name, "Tension")) { *f = 72; return; }
    int n = -1, k; char rest[40]; CHECK(sscanf(name, "KeyCameras[%d].%39s", &n, rest) == 2); for (k = 0; k < 9 && strcmp(rest, field[k]); ++k) ; CHECK(k < 9); float v = 100.0f * n + 10 * k; if (k < 2) { f[0] = v; f[1] = v + 1; f[2] = v + 2; } else if (k == 6) { char t[20]; sprintf(t, "event%d", n); ((Str*)f)->Text = Copy(t); } else *f = v;
}
static char* Grow(Vec* v, int size) { int n = v->Last - v->First; char* p = (char*)malloc(2 * n + size); memcpy(p, v->First, n); v->First = p; v->Last = p + n; v->End = p + 2 * n + size; ++g_grown; return p + n; }
extern "C" void __fastcall GrowStr(Vec* v, void*, char* at, const Str* x, const void* tag, unsigned int n, bool end) { CHECK(at == v->Last && tag != 0 && n == 1 && end); CopyStr((Str*)Grow(v, 4), 0, x); v->Last += 4; }
extern "C" Key* __fastcall MakeKey(Key* k, void*, const float* pos, const float* look, float view, float roll, float speed, float duration, float pause) { memset(k, 0, sizeof *k); memcpy(k->Pos, pos, 12); memcpy(k->Look, look, 12); k->View = view; k->Roll = roll; k->Speed = speed; k->Duration = duration; k->Pause = pause; Empty(&k->Event); return k; }
extern "C" Key* __fastcall CopyKey(Key* k, void*, const Key* x) { *k = *x; CopyStr(&k->Event, 0, &x->Event); return k; }
extern "C" void __fastcall GrowKey(Vec* v, void*, char* at, const Key* x, const void* tag, unsigned int n, bool end) { CHECK(at == v->Last && tag != 0 && n == 1 && end); CopyKey((Key*)Grow(v, 56), 0, x); v->Last += 56; }
class CCharString; namespace std { template<class T> class allocator; template<class T, class A> class vector; } class CPersistContext { public: template<class T> void TransferVector(const char* name, std::vector<T, std::allocator<T> >& v); };
template<> void CPersistContext::TransferVector<CCharString>(const char* name, std::vector<CCharString, std::allocator<CCharString> >& vector) { Vec* v = (Vec*)&vector; CHECK((char*)this == g_context); Say(name); Say("="); for (Str* s = (Str*)v->First; s != (Str*)v->Last; ++s) { Say(s->Text); Say(","); } Say(" "); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Empty@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyStr@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignStr@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeStr@4")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@Chars@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@AddText@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@AddStr@12")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z=@Symbol@16")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Place@4")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Check@12")
#pragma comment(linker, "/alternatename:?TransferObjectSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=@SaveText@16")
#pragma comment(linker, "/alternatename:?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=@LoadText@16")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z=@WriteVector@12")
#pragma comment(linker, "/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=@WriteString@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z=@GrowStr@28")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@IAEXPAVCKeyCamera@CTCCameraPointScriptedSpline@@ABV34@ABU__false_type@2@I_N@Z=@GrowKey@28")
#pragma comment(linker, "/alternatename:??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABVC3DVector@@0MMMMM@Z=@MakeKey@36")
#pragma comment(linker, "/alternatename:??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABV01@@Z=@CopyKey@12")
struct SetNode { bool Color; SetNode* Parent; SetNode* Left; SetNode* Right; long Value; }; static SetNode g_sets[7], g_head;
static SetNode* Half(int a, int b, SetNode* up) { if (a >= b) return 0; int k = (a + b) / 2; SetNode* n = &g_sets[k]; n->Value = 3 * k + 1; n->Parent = up; n->Left = Half(a, k, n); n->Right = Half(k + 1, b, n); return n; }
static Key g_store[4];
static void Setup(int keys, int room, int anims, int mode)
{
    memset(g_self, 0, sizeof g_self); memset(g_context, 0, sizeof g_context); At<void*>(g_self, 4) = &g_thing; At<void*>(g_world, 0x3C) = &g_bank; At<float>(g_self, 0xA4) = 0.25f; At<float>(g_self, 0xAC) = 4.5f; At<long>(g_context, 0x18) = mode; At<void*>(g_context, 0x28) = &g_out; Fresh(); g_strings = g_grown = 0; g_all[0] = 0;
    for (int i = 0; i < keys; ++i) { Key& k = g_store[i]; float b = 1000.0f * (i + 1); k.Delta = -1; for (int j = 0; j < 3; ++j) { k.Pos[j] = b + j; k.Look[j] = b + 10 + j; } k.View = b + 20; k.Roll = b + 30; k.Speed = b + 40; k.Duration = b + 50; k.Pause = b + 60; k.Fraction = b + 70; char t[20]; sprintf(t, "e%d", i); k.Event.Text = Copy(t); ++g_strings; }
    At<Vec>(g_self, 0x68).First = (char*)g_store; At<Vec>(g_self, 0x68).Last = (char*)(g_store + keys); At<Vec>(g_self, 0x68).End = (char*)(g_store + room); At<void*>(g_self, 0x74) = (void*)0x66; At<SetNode*>(g_self, 0xC0) = &g_head; g_head.Parent = Half(0, anims, &g_head); g_head.Left = anims ? g_sets : &g_head; g_head.Right = anims ? &g_sets[anims - 1] : &g_head;
}
// binary load: table, position +0x04, current pointer +0x0C, size +0x10, bytes left of the chunk +0x14; the values stand in the stream one after the other, chunks end anywhere
static char g_bytes[2048]; static int g_length, g_chunk, g_refills; static char g_stream[0x1C]; static void* g_streamTable[8];
static void Add(const void* p, int n) { memcpy(g_bytes + g_length, p, n); g_length += n; } static void AddFloat(float v) { Add(&v, 4); }
static void Chunk(char* s, int taken) { long& position = At<long>(s, 4); position += taken; At<char*>(s, 0xC) = g_bytes + position; long& left = At<long>(s, 0x14); left -= taken; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Overflow(char* s, void*, char* to, long n) { CHECK(s == g_stream && n > At<long>(s, 0x14)); ++g_refills; memcpy(to, g_bytes + At<long>(s, 4), n); Chunk(s, n); }
extern "C" float* __fastcall ReadVector(char* s, void*, float* r) { CHECK(s == g_stream); memcpy(r, g_bytes + At<long>(s, 4), 12); Chunk(s, 12); return r; }
static Str* __fastcall ReadString(char* s, void*, Str* r) { CHECK(s == g_stream); const char* p = g_bytes + At<long>(s, 4); ++g_strings; r->Text = Copy(p); Chunk(s, strlen(p) + 1); return r; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=@ReadVector@12")
static void Binary(int had, int room, int keys, int chunk, int defaults)
{
    int i, j; Setup(had, room, 2, 2); g_length = 0; AddFloat(71); AddFloat(72); long n = keys; Add(&n, 4);
    for (i = 0; i < keys; ++i) { float b = 100.0f * i; for (j = 0; j < 3; ++j) AddFloat(b + j); for (j = 0; j < 3; ++j) AddFloat(b + 10 + j); AddFloat(b + 20); AddFloat(b + 30); AddFloat(b + 40); AddFloat(b + 50); char t[20]; sprintf(t, "event%d", i); Add(t, strlen(t) + 1); AddFloat(b + 70); AddFloat(b + 80); }
    g_chunk = chunk; g_refills = 0; memset(g_stream, 0, sizeof g_stream); g_streamTable[6] = (void*)ReadString; At<void**>(g_stream, 0) = g_streamTable; At<char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x10) = g_length; At<long>(g_stream, 0x14) = chunk; At<void*>(g_context, 0x24) = g_stream; g_context[0x14] = (char)defaults;
    Poison(); Function(g_self, 0, g_context); Vec v = At<Vec>(g_self, 0x68); CHECK(g_all[0] == 0 && At<long>(g_stream, 4) == g_length && (chunk > 3 || g_refills > 0)); CHECK(At<float>(g_self, 0xAC) == 71 && At<float>(g_self, 0xA4) == 72 && v.Last == v.First + 56 * (had + keys)); CHECK(At<char*>(g_self, 0x74) == (keys ? v.Last : (char*)0x66)); CHECK((g_grown > 0) == (had + keys > room));
    if (v.Last == v.First + 56 * (had + keys)) for (i = 0; i < keys; ++i) { const Key& k = ((Key*)v.First)[had + i]; float b = 100.0f * i; char t[20]; sprintf(t, "event%d", i); for (j = 0; j < 3; ++j) CHECK(k.Pos[j] == b + j && k.Look[j] == b + 10 + j); CHECK(k.View == b + 20 && k.Speed == b + 30 && k.Duration == b + 40 && k.Pause == b + 50 && !strcmp(k.Event.Text, t) && k.Fraction == b + 70 && k.Roll == b + 80); }
    if (!g_grown) CHECK(g_strings == had + keys);
}
int main()
{
    int i, n; char want[8192];
    for (int mode = 1; mode < 4; mode += 2) for (n = 0; n < 4; ++n) for (int anims = 0; anims < 8; ++anims) {
        Setup(n, n, anims, mode); strcpy(want, "TimeToPlay=4.5 Tension=0.25 ValidAnims="); for (i = 0; i < anims; ++i) sprintf(want + strlen(want), "anim%d,", 3 * i + 1); sprintf(want + strlen(want), " NumKeyCameras=%d ", n);
        for (i = 0; i < n; ++i) { int b = 1000 * (i + 1); const char* p = "KeyCameras["; sprintf(want + strlen(want), "%s%d].Position=%d,%d,%d %s%d].LookDirection=%d,%d,%d ", p, i, b - 10, b - 19, b - 28, p, i, b + 10, b + 11, b + 12); sprintf(want + strlen(want), "%s%d].FOV=%d %s%d].ShuttleSpeed=%d %s%d].Duration=%d %s%d].PauseTime=%d ", p, i, b + 20, p, i, b + 40, p, i, b + 50, p, i, b + 60); sprintf(want + strlen(want), "%s%d].Event=e%d %s%d].AnimationSpeed=%d %s%d].RollAngle=%d ", p, i, i, p, i, b + 70, p, i, b + 30); }
        Poison(); Function(g_self, 0, g_context); if (strcmp(g_all, want)) { ++g_fails; printf("ran      %s\nexpected %s\n", g_all, want); } CHECK(g_frees == (anims > 0)); CHECK(g_strings == n && At<void*>(g_self, 0x74) == (void*)0x66 && At<Vec>(g_self, 0x68).Last == (char*)(g_store + n));
    }
    for (int defaults = 0; defaults < 2; ++defaults) for (int had = 0; had < 2; ++had) for (int room = had; room < 5; ++room) for (g_keys = 0; g_keys < 4; ++g_keys) {
        g_there = true; Setup(had, room, 2, 0); g_context[0x14] = (char)defaults; Poison(); Function(g_self, 0, g_context); Vec v = At<Vec>(g_self, 0x68); CHECK(At<float>(g_self, 0xAC) == 71 && At<float>(g_self, 0xA4) == 72 && v.Last == v.First + 56 * (had + g_keys)); CHECK(At<char*>(g_self, 0x74) == (g_keys ? v.Last : (char*)0x66)); CHECK((g_grown > 0) == (had + g_keys > room));
        for (i = 0; i < g_keys; ++i) { const Key& k = ((Key*)v.First)[had + i]; float b = 100.0f * i; char t[20]; sprintf(t, "event%d", i); for (int j = 0; j < 3; ++j) CHECK(k.Pos[j] == b + j && k.Look[j] == b + 10 + j); CHECK(k.View == b + 20 && k.Speed == b + 30 && k.Duration == b + 40 && k.Pause == b + 50 && !strcmp(k.Event.Text, t) && k.Fraction == b + 70 && k.Roll == b + 80); } if (!g_grown) CHECK(g_strings == had + g_keys);
    }
    g_missing = true; g_keys = 2; Setup(0, 4, 0, 0); g_context[0x14] = 1; Poison(); Function(g_self, 0, g_context); strcpy(want, "TimeToPlay=1 Tension=0.8 ");      // the number of keys is there, their fields are not
    for (i = 0; i < 2; ++i) { static const char* const field[] = { "Position=0,0,0", "LookDirection=0,0,0", "FOV=0", "ShuttleSpeed=0", "Duration=0", "PauseTime=0", "Event=", "AnimationSpeed=0", "RollAngle=0" }; for (n = 0; n < 9; ++n) sprintf(want + strlen(want), "KeyCameras[%d].%s ", i, field[n]); const Key& k = g_store[i]; CHECK(k.Pos[0] == 0 && k.Pos[1] == 0 && k.Pos[2] == 0 && k.Look[0] == 0 && k.Look[1] == 0 && k.Look[2] == 0 && k.View == 0 && k.Roll == 0 && k.Speed == 0 && k.Duration == 0 && k.Pause == 0 && k.Fraction == 0 && k.Event.Text[0] == 0); }
    CHECK(!strcmp(g_all, want)); CHECK(At<Vec>(g_self, 0x68).Last == (char*)(g_store + 2) && g_strings == 2);
    g_there = false; Setup(1, 1, 0, 0); g_context[0x14] = 1; Poison(); Function(g_self, 0, g_context); strcpy(want, "TimeToPlay=1 Tension=0.8 NumKeyCameras=0 "); CHECK(!strcmp(g_all, want)); CHECK(At<float>(g_self, 0xAC) == 1.0f && At<float>(g_self, 0xA4) == 0.8f && At<void*>(g_self, 0x74) == (void*)0x66);
    Setup(1, 1, 0, 4); At<float>(g_self, 0xAC) = 9; Poison(); Function(g_self, 0, g_context); CHECK(g_all[0] == 0 && At<float>(g_self, 0xAC) == 1.0f && At<float>(g_self, 0xA4) == 0.8f && At<Vec>(g_self, 0x68).Last == (char*)(g_store + 1));      // the mode that sets the defaults
    for (int chunk = 1; chunk < 40; chunk += chunk < 9 ? 1 : 15) for (int held = 0; held < 2; ++held) for (int place = held; place < 5; ++place) for (n = 0; n < 4; ++n) Binary(held, place, n, chunk, n & 1);
    printf(g_fails ? "0075e4c0_TEST FAIL\n" : "0075e4c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
