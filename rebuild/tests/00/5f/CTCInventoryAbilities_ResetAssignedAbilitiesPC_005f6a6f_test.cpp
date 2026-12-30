// Behaviour test for 0x005F6A6F CTCInventoryAbilities::ResetAssignedAbilitiesPC(), linked with the row's object: the assigned abilities are saved and become the received order, the level goes one page back (never
// below minus one page) and the abilities are cycled forward.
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
static int g_live = 0;
CCharString::CCharString(const char* text, long length) : Data(text) { if (length != -1) Word("length? "); ++g_live; }
CCharString::~CCharString() { --g_live; }
static long g_def[2]; static void* g_defTable[2];
class CDefClassBase;
template <class T> class CDefPointer { public: CDefPointer(T* object) : Object(object) { ++g_def[1]; } ~CDefPointer(); T* Object; };
class CDefinitionManager { public: long GetGlobalIndexFromClassIndex(const CCharString& name, long index) const; CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long index) const; };
class CGameDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };
static char g_manager[4]; CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { return *(CGameDefinitionManager*)g_manager; }
long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& name, long index) const { Word((char*)this == g_manager ? "" : "manager? "); Word(name.Data); Word(" "); Number(index); Word("; "); return 4711; }
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const { Word(index == 4711 ? "def; " : "def? "); return CDefPointer<const CDefClassBase>((const CDefClassBase*)g_def); }
static void __fastcall DeleteDef(void* self) { Word(self == g_def ? "def gone; " : "gone? "); }
enum EHeroAbility { ABILITY };
namespace std { template <class T> class allocator; template <class T, class A> class vector { public: T* erase(T* first, T* last); void push_back(const T& value); T* Start; T* Finish; T* Limit; }; }
typedef std::vector<EHeroAbility, std::allocator<EHeroAbility> > ABILITIES;
template <> EHeroAbility* ABILITIES::erase(EHeroAbility* first, EHeroAbility* last) { Word(first == Start && last == Finish ? "clear; " : "erase? "); Finish = first; return first; }
template <> void ABILITIES::push_back(const EHeroAbility& value) { *Finish++ = value; }
class CTCInventoryAbilities { public: void ResetAssignedAbilitiesPC(); long GetNumAssignableSpecialMoveButtons() const; void CycleAssignedAbilities(bool forward); };
static char g_component[0x1d8]; static long g_buttons = 4;
long CTCInventoryAbilities::GetNumAssignableSpecialMoveButtons() const { return g_buttons; }                                                                                         // 0x005EDCF0
void CTCInventoryAbilities::CycleAssignedAbilities(bool forward) { Word((char*)this == g_component && forward ? "cycle from " : "cycle? "); Number(AT(long, g_component, 0x144)); Word("; "); }
static void Three(int at, long* b, int n) { Put(g_component, at, b); Put(g_component, at + 4, b + n); Put(g_component, at + 8, b + n); }

int main()
{
    static long order[8] = { 1, 2, 3 }, assigned[5] = { 10, 11, 12, 13, 14 }, saved[6] = { 0, 0, 0, 99, 99, 99 };
    g_defTable[0] = g_defTable[1] = (void*)DeleteDef; g_def[0] = (long)g_defTable; g_def[1] = 1;
    Three(0x154, order, 3); Three(0x17c, assigned, 5); Three(0x188, saved, 3); Put(g_component, 0x144, 9L);
    ((CTCInventoryAbilities*)g_component)->ResetAssignedAbilitiesPC();
    CHECK(strcmp(g_words, "UI_MISC_THINGS_DEF 1; def; clear; cycle from 5; ") == 0 && g_live == 0 && g_def[1] == 1);
    CHECK(AT(long*, g_component, 0x158) == order + 3 && order[0] == 10 && order[1] == 11 && order[2] == 12);         // as many as both lists hold
    CHECK(saved[0] == 10 && saved[1] == 11 && saved[2] == 12 && saved[3] == 99 && assigned[0] == 10);
    g_words[0] = 0; Three(0x17c, assigned, 1); Put(g_component, 0x144, -3L);
    ((CTCInventoryAbilities*)g_component)->ResetAssignedAbilitiesPC();
    CHECK(strcmp(g_words, "UI_MISC_THINGS_DEF 1; def; clear; cycle from -4; ") == 0 && AT(long*, g_component, 0x158) == order + 1);
    puts("005f6a6f_TEST PASS");
    return 0;
}
