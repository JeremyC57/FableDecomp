// Behaviour test for 0x0065A686 CTCVillage::PlayerCanApologiseForCurrentCrimes(long), linked with the row's own object: not within 450 frames of the last
// apology; then only when no known crime is older than the seconds given and every one may be apologised for (bit 3 of the severity).
#pragma comment(linker, "/alternatename:@Row@12=?PlayerCanApologiseForCurrentCrimes@CTCVillage@@QAE_NJ@Z")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_main")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@8")
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@MyPlayer@8")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Creature@8")
#pragma comment(linker, "/alternatename:?GetDeedFromHandle@CTCHeroOpinionDeedLog@@QBEPBVCOpinionDeed@@J@Z=@Deed@12")
#pragma comment(linker, "/alternatename:?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z=@Effects@16")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
struct SRow { long Type; void* Part; };
struct SHero { char Pad[0x20]; char Bits[0x24]; SRow* First; SRow* Last; SRow* End; };   // CThing: the parts it has +0x20, their map +0x44
struct SCrime { bool Black; SCrime* Parent; SCrime* Left; SCrime* Right; long Handle; };
struct SThing { int Id; };
struct SVillage { void* Slots; SThing* Thing; char Pad08[0x5c]; SCrime* Crimes; unsigned long Count; long Less; char Pad70[0x10]; long LastSeen; char Pad84[0x54]; long LastApology; };   // CTCVillage: ParentThing +4, PlayersCrimes +0x64, FramePlayerLastSeenByGuard +0x80, LastFrameApologised +0xD8
struct SDeed { long Type; long Handle; float Pos[3]; long Frame; };          // COpinionDeed
struct SEffects { void** Slots; long Refs; char Pad08[0x34]; long Knowledge; char Pad40[0x3c]; long Severity; };   // COpinionDeedEffectsDef: KnowledgeLifeInSeconds +0x3C, CrimeSeverity +0x7C
struct SMain { char Pad[0x24]; void* World; };                                // CMainGameComponent
static int g_world, g_player, g_log_, g_other; static SMain g_mainGame = { {0}, &g_world }; static SThing g_place; static SVillage g_village; static SHero g_hero; static SHero* g_who = &g_hero; static bool g_has = true; static long g_frame;
extern "C" { SMain* g_main = &g_mainGame; long g_fps = 30; }
static SDeed g_deeds[6]; static SEffects g_effects[6]; static int g_deleted, g_asked; static SCrime g_head, g_crime[6];
static void __fastcall Delete(SEffects* self, int) { ++g_deleted; NEED(self->Refs == 0); }
static void* g_slots[2] = { (void*)Unexpected, (void*)Delete };
extern "C" long __fastcall Frame() { return g_frame; }                                                                     // 0x0049D870
extern "C" void* __fastcall World(SVillage* self, int) { NEED(self == &g_village); return &g_world; }                          // 0x00686A70
extern "C" void* __fastcall MyPlayer(void* self, int) { NEED(self == &g_world); return &g_player; }                           // 0x0049D9D0
extern "C" SHero* __fastcall Creature(void* self, int) { NEED(self == &g_player); return g_who; }                             // 0x00487DC0
extern "C" bool __fastcall Has(void* bits, int, unsigned int type) { NEED(bits == g_hero.Bits && type == 0x51); return g_has; }   // 0x00410DE0
extern "C" SDeed* __fastcall Deed(void* self, int, long handle) { NEED(self == &g_log_); ++g_asked; for (int i = 0; i < 6; ++i) if (g_deeds[i].Handle == handle) return &g_deeds[i]; return 0; }   // 0x006C58F0
extern "C" SEffects** __fastcall Effects(void* self, int, SEffects** result, long type) { NEED(self == &g_log_ && type >= 0 && type < 6); ++g_effects[type].Refs; *result = &g_effects[type]; return result; }   // 0x006C5630
static void Hero() { static SRow rows[3] = { { 3, &g_other }, { 0x51, &g_log_ }, { 0x70, &g_other } }; g_hero.First = rows; g_hero.Last = g_hero.End = rows + 3; }
static void Crimes(int count, const int* deed)                                // every crime of the village hangs to the right of the one before; -1 is a crime that the hero's log has lost
{
    g_village.Crimes = &g_head; g_village.Count = count; g_head.Black = false; g_head.Parent = count ? &g_crime[0] : 0; g_head.Left = count ? &g_crime[0] : &g_head; g_head.Right = count ? &g_crime[count - 1] : &g_head; g_head.Handle = 9999;
    for (int i = 0; i < count; ++i) { g_crime[i].Black = true; g_crime[i].Parent = i ? &g_crime[i - 1] : &g_head; g_crime[i].Left = 0; g_crime[i].Right = i + 1 < count ? &g_crime[i + 1] : 0; g_crime[i].Handle = deed[i] < 0 ? 5000 : 1000 + deed[i]; }
    for (int k = 0; k < 6; ++k) { g_deeds[k].Type = k; g_deeds[k].Handle = 1000 + k; g_effects[k].Slots = g_slots; g_effects[k].Refs = 1; }
    g_asked = g_deleted = 0;
}
static bool Kept() { for (int k = 0; k < 6; ++k) if (g_effects[k].Refs != 1) return false; return g_deleted == 0; }
extern "C" bool __fastcall Row(SVillage* village, int, long seconds);
static bool Can(long seconds) { bool can = Row(&g_village, 0, seconds); NEED(Kept()); return can; }
int main()
{
    Hero(); for (int k = 0; k < 6; ++k) { g_deeds[k].Frame = 900; g_effects[k].Severity = 8; }
    static const int one[] = { 0 }, three[] = { 0, -1, 1 }, bad[] = { 0, 2 }, old[] = { 3, 0 };
    g_frame = 1000; g_village.LastApology = 0;
    g_frame = 400; Crimes(0, 0); NEED(Can(10)); g_frame = 1000;               // no apology yet: the first 450 frames do not count
    Crimes(0, 0); NEED(Can(10) && g_asked == 0);
    Crimes(1, one); NEED(Can(10) && g_asked == 1);                            // 100 frames old, 300 allowed
    NEED(Can(4)); g_deeds[0].Frame = 880; NEED(Can(4)); g_deeds[0].Frame = 879; NEED(!Can(4)); g_deeds[0].Frame = 900;   // the limit itself still counts
    g_fps = 20; NEED(Can(5)); NEED(!Can(4)); g_fps = 30;
    Crimes(3, three); NEED(Can(10) && g_asked == 3);                          // a deed that is gone does not count
    g_effects[2].Severity = 0xf7; Crimes(2, bad); NEED(!Can(10) && g_asked == 2); g_effects[2].Severity = 0x18; NEED(Can(10));
    g_deeds[3].Frame = 100; Crimes(2, old); NEED(!Can(10) && g_asked == 1);   // the first bad one ends the search
    Crimes(1, one); g_village.LastApology = 551; NEED(!Can(10) && g_asked == 0); g_village.LastApology = 550; NEED(Can(10));
    g_deeds[0].Frame = 100; NEED(!Can(10)); g_who = 0; g_asked = 0; NEED(Can(10) && g_asked == 0); g_who = &g_hero;                 // no hero
    g_effects[0].Refs = 0; g_deeds[0].Frame = 900; NEED(Row(&g_village, 0, 10)); NEED(g_deleted == 1);                               // the last handle deletes the def
    return Done("0065a686_TEST PASS");
}
