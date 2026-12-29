// Behaviour test for 0x0059D65A: CTCInventoryTrade::FinalConstructSubtitlesPC
// linked with the row's own object: the text of the new component and where it is added.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SCount { long Count; void (__fastcall* Delete)(void*); void* Data; };                              // the block behind a CCountedPointer
struct SComponent;
struct SPointer { SComponent* Data; SCount* Info; };                                                      // CCountedPointer<NUISystem::CComponent>
struct SVector { SPointer* Start; SPointer* Finish; SPointer* EndOfStorage; };
struct SDeletion { long Method; void* List; };
struct SComponent { void** VTable; const char* Name; long Type; SDeletion Deletion; SVector Children; SPointer Items[6]; SComponent* Found; const char* Text; };
static void Note(const char* who, const char* what) { char line[128]; sprintf(line, "%s.%s", who, what); Log(line); }
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
static void* g_table[160];
static SComponent g_pool[24]; static int g_used;
static SComponent* New(const char* name, long type, long method)
{
    SComponent* c = g_pool + g_used++; memset(c, 0, sizeof(*c)); c->VTable = g_table; c->Name = name; c->Type = type; c->Deletion.Method = method; c->Children.Start = c->Children.Finish = c->Items; c->Children.EndOfStorage = c->Items + 6; return c;
}
static void Add(SComponent* parent, SComponent* child) { parent->Children.Finish->Data = child; ++parent->Children.Finish; }
static const void* g_live[32];                                                                            // the string objects alive, by address
static void Born(const void* p) { int i; for (i = 0; i < 32; ++i) CHECK(g_live[i] != p); for (i = 0; i < 32; ++i) if (!g_live[i]) { g_live[i] = p; return; } CHECK(!"room"); }
static bool Alive(const void* p) { for (int i = 0; i < 32; ++i) if (g_live[i] == p) return true; return false; }
static void Dies(const void* p) { CHECK(Alive(p)); for (int i = 0; i < 32; ++i) if (g_live[i] == p) g_live[i] = 0; }
static int g_names;                                                                                       // CCharString objects alive
extern "C" const char** __fastcall NameCtor(const char** self, int, const char* text, long length) { ++g_names; Born(self); CHECK(length == -1); *self = text; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameCtor@16")
static SCount g_count;
extern "C" void __fastcall Deleted(void*) { Log("deleted"); }
struct SNode { long Color; SNode* Parent; SNode* Left; SNode* Right; SComponent* Key; const char* Text; long Count; };         // the map's node, the key at +0x10
struct SMap { SNode* Header; unsigned long Count; };
static SMap g_map; static SNode g_header, g_node;
static void Map(SComponent* key) { memset(&g_header, 0, sizeof(g_header)); memset(&g_node, 0, sizeof(g_node)); g_map.Header = &g_header; g_header.Left = g_header.Right = key ? &g_node : &g_header; g_header.Parent = key ? &g_node : 0; g_node.Parent = &g_header; g_node.Key = key; g_map.Count = key != 0; }

static int g_texts; static char g_chars[32][64]; static int g_char;                                       // CWideString: one pointer to its text
extern "C" const char** __fastcall TextCtor(const char** self) { ++g_texts; Born(self); *self = ""; return self; }
extern "C" void __fastcall TextDtor(const char** self) { --g_texts; Dies(self); *self = 0; }
extern "C" const char** __fastcall TextAssign(const char** self, int, const char* const* from) { CHECK(Alive(self)); *self = *from; return self; }
extern "C" const char** __fastcall TextAppend(const char** self, int, const char* const* more) { CHECK(Alive(self) && Alive(more)); char* t = g_chars[g_char++ & 31]; sprintf(t, "%s%s", *self, *more); *self = t; return self; }
extern "C" const char** __fastcall GetX(const char** result) { ++g_texts; Born(result); *result = " x "; return result; }
extern "C" const char** __fastcall NumberText(const char** result, long number) { ++g_texts; Born(result); char* t = g_chars[g_char++ & 31]; sprintf(t, "%ld", number); *result = t; return result; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@TextCtor@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@TextDtor@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@TextAssign@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@TextAppend@12")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@GetX@4")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@NumberText@8")
static SComponent *C, *T;
extern "C" SComponent* __fastcall FirstOfType(SComponent* self, int, long type) { CHECK(type == 6); Note(self->Name, "first"); return T; }
extern "C" const char** __fastcall GetValue(SComponent* self) { Note(self->Name, "value"); return &self->Text; }
extern "C" void __fastcall SetValue(SComponent* self, int, const char* const* text, unsigned long a, unsigned long b) { CHECK((unsigned char)a == 1 && (unsigned char)b == 1); Note(self->Name, "set"); Note("", *text); }
static char g_self;
extern "C" void __fastcall NameDtor(const char** self) { --g_names; Dies(self); *self = 0; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameDtor@4")
static char g_manager; static SComponent* g_created;
extern "C" void* __fastcall GetManager() { return &g_manager; }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetManager@0")
extern "C" SComponent* __fastcall Create(void* self, int, const char** name, unsigned long flag) { CHECK(self == &g_manager && (unsigned char)flag == 0 && g_names == 1); Note(*name, "create"); return g_created; }
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
extern "C" SPointer* __fastcall MakePointer(SPointer* self, int, SComponent* component) { CHECK(component == g_created); self->Data = component; self->Info = &g_count; g_count.Count = 1; g_count.Delete = Deleted; g_count.Data = component; return self; }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@MakePointer@12")

extern "C" void __fastcall AddChild(SComponent* self, int, const SPointer* child) { CHECK(child->Data == g_created && child->Info == &g_count); ++child->Info->Count; Note(self->Name, "add"); }
static SComponent* P;
extern "C" void __fastcall AddPosition(SComponent* self, int, SComponent* child) { CHECK(child == g_created); Note(self->Name, "position"); }
extern "C" void __fastcall Function(void* self, int, SComponent* component, SMap* subtitles, SComponent* list);
#pragma comment(linker, "/alternatename:@Function@20=?FinalConstructSubtitlesPC@CTCInventoryTrade@@AAEXPAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@0@Z")
static void Run(const char* log) { g_names = g_texts = 0; g_count.Count = 0; Function(&g_self, 0, C, &g_map, P); EXPECT(log); CHECK(g_names == 0 && g_texts == 0 && g_count.Count == 1); }
int main()
{
    for (int i = 0; i < 160; ++i) g_table[i] = (void*)Unexpected;
    g_table[60] = (void*)AddChild; g_table[9] = (void*)FirstOfType; g_table[142] = (void*)GetValue; g_table[144] = (void*)SetValue; g_table[124] = (void*)AddPosition; P = New("P", 8, 0);
    C = New("C", 9, 0); T = New("T", 6, 0); T->Text = "child"; g_created = New("S", 6, 0);
    Map(0); Run("C.first T.value PC_SUBTITLE.create S.set .child C.add P.position ");                     // no entry: the text of the component's own text child
    Map(T); g_node.Text = "entry"; g_node.Count = 5; Run("C.first T.value PC_SUBTITLE.create S.set .child C.add P.position ");                                  // an entry of another component
    Map(C); g_node.Text = "entry"; g_node.Count = 0; Run("PC_SUBTITLE.create S.set .entry C.add P.position "); g_node.Count = -3; Run("PC_SUBTITLE.create S.set .entry C.add P.position ");
    g_node.Count = 1; Run("PC_SUBTITLE.create S.set .entry x 1 C.add P.position "); g_node.Count = 250; Run("PC_SUBTITLE.create S.set .entry x 250 C.add P.position ");                    // a number above 0 is written behind it
    CHECK(!strcmp(g_node.Text, "entry"));
    printf(g_fails ? "0059d65a_TEST FAIL\n" : "0059d65a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
