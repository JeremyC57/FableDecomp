// Behaviour test for 0x005F6793 CTCInventoryAbilities::CycleAssignedExpressions(bool), linked with the row's object: the buttons are cleared, the window of expressions moves by the number of buttons until it holds one,
// the buttons get that window and the menu sound is played.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CCharString { public: CCharString(const char* text, long length); ~CCharString(); const char* Data; };
CCharString::CCharString(const char* text, long length) : Data(text) { if (length != -1) Word("length? "); }
CCharString::~CCharString() { }
class CSoundInit { public: CSoundInit(); long Raw[8]; };
CSoundInit::CSoundInit() { memset(Raw, 0, sizeof Raw); }                                                                                                                             // 0x0041C930
class CASoundBank { public: long GetSoundIndexFromSymbol(const CCharString& symbol) const; }; static CASoundBank g_sounds;
long CASoundBank::GetSoundIndexFromSymbol(const CCharString& symbol) const { Word(this == &g_sounds ? "" : "bank? "); Word(symbol.Data); Word(" "); return 77; }                   // 0x00A01920
class CThing { public: CASoundBank& GetSampleBank() const; }; static CThing g_thing;
CASoundBank& CThing::GetSampleBank() const { Word(this == &g_thing ? "sound " : "sound? "); return g_sounds; }                                                                      // 0x004C7A80
class CASoundManager { public: void* Table; };
CASoundManager* PSoundManager = 0; static CASoundManager g_manager, g_emitter;
static CASoundManager* __fastcall Get2DEmitter(CASoundManager* self) { return self == &g_manager ? &g_emitter : 0; }
static void __fastcall PlaySample(CASoundManager* self, int, CASoundBank& bank, long sample, bool a, const CSoundInit& init, bool b)
{
    Word(self == &g_emitter && &bank == &g_sounds && a && !b && init.Raw[5] == 0x20 ? "play " : "play? "); Number(sample); Word("; ");
}
class CTCInventoryAbilities { public: void CycleAssignedExpressions(bool forward); long GetNumAssignableSpecialMoveButtons() const; void SetExpressionToButton(long expression, long button); };
static char g_component[0x1d8]; static long g_buttons = 3;
long CTCInventoryAbilities::GetNumAssignableSpecialMoveButtons() const { return g_buttons; }                                                                                         // 0x005EDCF0
void CTCInventoryAbilities::SetExpressionToButton(long expression, long button) { Word((char*)this == g_component ? "" : "this? "); Number(button); Word("="); Number(expression); Word(" "); }
static bool Is(bool forward, long level, const char* words)
{
    g_words[0] = 0; ((CTCInventoryAbilities*)g_component)->CycleAssignedExpressions(forward);
    if (AT(long, g_component, 0x1b8) == level && strcmp(g_words, words) == 0) return true;
    printf("level %ld, wanted %ld, wanted: %s\n", AT(long, g_component, 0x1b8), level, words); return false;
}

int main()
{
    static long order[7] = { 11, 0, 13, 0, 0, 16, 17 }; static void* table[10]; table[9] = (void*)Get2DEmitter; static void* emitter[4]; emitter[3] = (void*)PlaySample; g_manager.Table = table; g_emitter.Table = emitter;
    Put(g_component, 4, &g_thing); Put(g_component, 0x1bc, order); Put(g_component, 0x1c0, order);
    CHECK(Is(true, 0, ""));                                                                                        // no expressions: nothing happens
    Put(g_component, 0x1c0, order + 7); PSoundManager = &g_manager;
#define SOUND "sound SND_MENU_04 play 77; "
    CHECK(Is(true, 3, "0=0 1=0 2=0 0=0 1=0 2=16 " SOUND));
    CHECK(Is(true, 6, "0=0 1=0 2=0 0=17 " SOUND));                                                                 // the last window is short
    CHECK(Is(true, 0, "0=0 1=0 2=0 0=11 1=0 2=13 " SOUND));                                                        // round again
    CHECK(Is(false, 4, "0=0 1=0 2=0 0=0 1=16 2=17 " SOUND));                                                       // backwards from the front: the last three
    PSoundManager = 0; CHECK(Is(false, 1, "0=0 1=0 2=0 0=0 1=13 2=0 "));                                          // no sound manager
    static long gap[9] = { 21, 0, 0, 0, 0, 0, 27, 0, 0 }; Put(g_component, 0x1bc, gap); Put(g_component, 0x1c0, gap + 9); Put(g_component, 0x1b8, 0L);
    CHECK(Is(true, 6, "0=0 1=0 2=0 0=27 1=0 2=0 "));                                                               // an empty window is passed over
    static long none[4]; Put(g_component, 0x1bc, none); Put(g_component, 0x1c0, none + 4); Put(g_component, 0x1b8, 0L); PSoundManager = &g_manager;
    CHECK(Is(true, 0, "0=0 1=0 2=0 "));                                                                            // none to be had: once round, no sound
    puts("005f6793_TEST PASS");
    return 0;
}
