// Behaviour test for 0x0089A880 CGameScriptInterface::GetNearestWithDefName(const CScriptThing& from, const CCharString& defName) const, run on the object of the row.
// Of the things with the definition name (slot 80 of the interface fills a list) the one nearest to `from` in X and Y, without `from` itself, and only when there is more than one;
// the first of the list when no other thing counts; an empty thing when there is none. The best squared distance is kept as a whole number.
// Every copied thing gives its reference back, the list's storage is freed, and the result counts as one more reference.
// The class table of CScriptThing in the object (0x01238C8C in Fable.exe, 79 slots) is read slot by slot: the names below are the landed names of the 78 addresses
// that Fable.exe has in slots 1 to 78.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); g_bad = 1; } } while (0)

static int g_deletes = 0; static void* g_deleted[16];
void __cdecl operator delete(void* p) { if (g_deletes < 16) g_deleted[g_deletes] = p; ++g_deletes; }

static void* g_storage = 0; static int g_frees = 0;                           // the list's storage, and how often it is freed
extern "C" void __cdecl free(void* p) { if (p && p == g_storage) ++g_frees; }

class C3DVector { public: float X, Y, Z; };
class CCharString { public: void* PStringData; };
class CBaseClass { public: CBaseClass(); virtual ~CBaseClass(); };
static int g_bases = 0;                                                       // the live objects that the row has made
CBaseClass::CBaseClass() { ++g_bases; }
CBaseClass::~CBaseClass() { --g_bases; }
class CCPPointerInfo { public: long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CScriptThing : public CBaseClass { public:
    virtual ~CScriptThing();                                                  // in the object of the row
    CCountedPointer<CScriptThing> PImp;
protected: static C3DVector NullCoord;
public: static void SetNull(float x, float y) { NullCoord.X = x; NullCoord.Y = y; NullCoord.Z = 9; }
};
C3DVector CScriptThing::NullCoord;

// the other slots of the table: each name leads to a function of its own
static int g_traps = 0;
#define T(n) extern "C" void __cdecl Slot##n() { g_traps += 1##n; }
T(01) T(02) T(03) T(04) T(05) T(07) T(08) T(09)
T(10) T(11) T(12) T(13) T(14) T(15) T(16) T(17) T(18) T(19)
T(20) T(21) T(22) T(23) T(24) T(25) T(26) T(27) T(28) T(29)
T(30) T(31) T(32) T(33) T(34) T(35) T(36) T(37) T(38) T(39)
T(40) T(41) T(42) T(43) T(44) T(45) T(46) T(47) T(48) T(49)
T(50) T(51) T(52) T(53) T(54) T(55) T(56) T(57) T(58) T(59)
T(60) T(61) T(62) T(63) T(64) T(65) T(66) T(67) T(68) T(69)
T(70) T(71) T(72) T(73) T(74) T(75) T(76) T(77) T(78)
#undef T
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Slot01")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Slot02")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Slot03")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Slot04")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Slot05")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Slot07")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Slot08")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Slot09")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Slot10")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Slot11")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Slot12")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Slot13")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Slot14")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Slot15")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Slot16")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot17")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot18")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Slot19")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot20")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot21")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot22")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot23")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Slot24")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Slot25")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Slot26")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot27")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Slot28")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Slot29")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Slot30")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Slot31")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot32")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Slot33")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Slot34")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Slot35")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Slot36")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Slot37")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Slot38")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Slot39")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Slot40")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Slot41")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot42")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot43")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot44")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Slot45")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Slot46")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Slot47")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Slot48")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Slot49")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Slot50")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Slot51")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Slot52")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Slot53")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Slot54")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Slot55")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Slot56")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Slot57")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Slot58")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Slot59")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Slot60")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Slot61")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Slot62")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Slot63")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Slot64")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Slot65")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Slot66")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Slot67")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Slot68")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Slot69")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Slot70")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Slot71")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Slot72")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Slot73")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Slot74")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Slot75")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Slot76")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Slot77")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Slot78")
typedef void (__cdecl* Slot)();
static const Slot g_slots[79] = { 0, Slot01, Slot02, Slot03, Slot04, Slot05, 0, Slot07, Slot08, Slot09, Slot10, Slot11, Slot12, Slot13, Slot14, Slot15, Slot16, Slot17, Slot18, Slot19, Slot20, Slot21, Slot22, Slot23, Slot24, Slot25, Slot26, Slot27, Slot28, Slot29, Slot30, Slot31, Slot32, Slot33, Slot34, Slot35, Slot36, Slot37, Slot38, Slot39, Slot40, Slot41, Slot42, Slot43, Slot44, Slot45, Slot46, Slot47, Slot48, Slot49, Slot50, Slot51, Slot52, Slot53, Slot54, Slot55, Slot56, Slot57, Slot58, Slot59, Slot60, Slot61, Slot62, Slot63, Slot64, Slot65, Slot66, Slot67, Slot68, Slot69, Slot70, Slot71, Slot72, Slot73, Slot74, Slot75, Slot76, Slot77, Slot78 };

// things as Fable.exe sees them through their tables: slot 0 destroys, slot 6 GetPos, slot 78 IsEqualTo
struct Imp { void** Table; void* PImp; void* Info; C3DVector Pos; int Id; };
static int g_equal = 0;
static const C3DVector* __fastcall ImpGetPos(Imp* p) { return &p->Pos; }
static bool __fastcall ImpIsEqualTo(Imp* p, int, const Imp* other) { ++g_equal; return p == other; }
static void* g_table[79];
static void Wrong() { printf("a wrong slot was called\n"); exit(1); }
static int g_released = 0; static void* g_releasedData = 0;
static void __fastcall Release(void* data) { ++g_released; g_releasedData = data; }

// the list: an array that malloc gave, as the row frees it
template <class T> struct Plain { T* First; T* Last; T* End; };
namespace std { template <class T> class allocator; template <class T, class A = allocator<T> > class vector { public: T* First; T* Last; T* End; }; }
static Imp* g_imp[8]; static CCPPointerInfo g_info[8]; static int g_count = 0, g_room = 0; static const CCharString* g_name = 0;
static void** g_thingTable = 0; static int g_things = 0, g_destroyed = 0;
// slot 0 of the things in the list
static void* __fastcall DestroyThing(CScriptThing* p, int, unsigned int flags) { CHECK(flags == 0); ++g_destroyed; if (p->PImp.Info) --p->PImp.Info->RefCount; return p; }
#define S(n) virtual void v##n() const { Wrong(); }
#define S10(n) S(n##0) S(n##1) S(n##2) S(n##3) S(n##4) S(n##5) S(n##6) S(n##7) S(n##8) S(n##9)
class CGameScriptInterface { public:
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S10(1) S10(2) S10(3) S10(4) S10(5) S10(6)
    S10(7)
    virtual long GetAllThingsWithDefName(const CCharString& name, std::vector<CScriptThing>& list) const;       // slot 80
    S(81)
    virtual CScriptThing GetNearestWithDefName(const CScriptThing& from, const CCharString& defName) const;
};
const CGameScriptInterface* g_self = 0;
long CGameScriptInterface::GetAllThingsWithDefName(const CCharString& name, std::vector<CScriptThing>& list) const
{
    CHECK(list.First == 0 && list.Last == 0 && list.End == 0);
    g_name = &name; g_self = this; g_storage = 0; g_frees = 0;
    if (!g_count && !g_room) return 0;
    CScriptThing* p = (CScriptThing*)malloc(sizeof(CScriptThing) * (g_count + 2)); g_storage = p;
    for (int i = 0; i < g_count; ++i) { *(void***)&p[i] = g_thingTable; p[i].PImp.Data = (CScriptThing*)g_imp[i]; p[i].PImp.Info = g_imp[i] ? &g_info[i] : 0; }
    list.First = p; list.Last = p + g_count; list.End = p + g_count + 2;
    return g_count;
}

struct NullOf : CScriptThing { static C3DVector& Get() { return NullCoord; } };
static C3DVector& g_null() { return NullOf::Get(); }
static Imp g_from, g_store[8];
static Imp* Set(int i, float x, float y, float z) { Imp* p = &g_store[i]; p->Table = g_table; p->Pos.X = x; p->Pos.Y = y; p->Pos.Z = z; p->Id = i; g_imp[i] = p; return p; }

// runs the row and looks at everything around it; the answer is the place of the nearest thing, -1 for the empty thing
static int Ask(int count, long references = 5)
{
    static CGameScriptInterface gsi; static CCharString name; int i, answer = -1;
    struct { void** Table; void* Data; void* Info; } from = { 0, 0, 0 };
    static void* fromTable[79]; for (i = 0; i < 79; ++i) fromTable[i] = (void*)Wrong;
    struct FromPos { static const C3DVector* __fastcall Get(void*) { return &g_from.Pos; } }; fromTable[6] = (void*)FromPos::Get;
    from.Table = fromTable; from.Data = &g_from; g_from.Table = g_table;
    g_count = count; g_bases = 0; g_deletes = 0; g_released = 0; g_destroyed = 0; g_equal = 0;
    for (i = 0; i < 8; ++i) { g_info[i].RefCount = references; g_info[i].DeleteFunc = Release; g_info[i].Data = g_imp[i]; }
    union { char Bytes[sizeof(CScriptThing)]; void* Align; } room; CScriptThing* r = (CScriptThing*)room.Bytes; memset(room.Bytes, 0xCC, sizeof room.Bytes);
    new (r) CScriptThing(gsi.CGameScriptInterface::GetNearestWithDefName(*(CScriptThing*)&from, name));
    CHECK(g_self == &gsi && g_name == &name); CHECK(g_frees == (g_storage ? 1 : 0)); CHECK(g_destroyed == count);
    if (r->PImp.Data) { for (i = 0; i < count; ++i) if (r->PImp.Data == (CScriptThing*)g_imp[i]) answer = i; CHECK(answer >= 0 && r->PImp.Info == &g_info[answer]); }
    else CHECK(r->PImp.Info == 0);
    void** t = *(void***)r;                                                   // the class table in the object of the row
    CHECK(t[0] != 0); for (i = 1; i < 79; ++i) if (i != 6) CHECK(t[i] == (void*)g_slots[i]);
    CHECK(((const C3DVector* (__fastcall*)(void*))t[6])(r) == (answer >= 0 ? &g_imp[answer]->Pos : (const C3DVector*)&g_null()));
    CHECK(g_traps == 0); CHECK(g_bases == (count ? -count : 1));                // every copy is destroyed to the end
    return answer;
}

int main()
{
    int i; for (i = 0; i < 79; ++i) g_table[i] = (void*)Wrong;
    g_table[6] = (void*)ImpGetPos; g_table[78] = (void*)ImpIsEqualTo;
    static void* things[79]; for (i = 0; i < 79; ++i) things[i] = (void*)Wrong; things[0] = (void*)DestroyThing; g_thingTable = things;
    CScriptThing::SetNull(100, 0);

    CHECK(Ask(0) == -1); CHECK(g_storage == 0);                               // nothing with the name
    g_room = 1; CHECK(Ask(0) == -1); CHECK(g_storage != 0); g_room = 0;       // the same with an empty list that has storage
    g_from.Pos.X = 1; g_from.Pos.Y = 2; g_from.Pos.Z = 3;
    g_imp[0] = &g_from; CHECK(Ask(1) == 0 && g_equal == 1);                   // only `from` itself: the first of the list
    Set(0, 11, 2, 3); g_imp[1] = &g_from; Set(2, 4, 6, 900); Set(3, -1, 0, 3); CHECK(Ask(4) == 3);   // 100, itself, 25 (Z does not count), 8
    CHECK(g_info[3].RefCount == 5 && g_info[0].RefCount == 4 && g_info[2].RefCount == 4);           // the list gave one back, the result holds one
    Set(3, 4, 6.4f, 0); CHECK(Ask(4) == 2);                                   // 28.36 is farther than 25
    Set(0, 6, 2.5f, 0); Set(1, 6, 2.2f, 0); CHECK(Ask(2) == 0);               // 25.25 is kept as 25, and 25.04 is not less
    Set(1, 6, 2, 0); CHECK(Ask(2) == 0); Set(1, 5.9f, 2, 0); CHECK(Ask(2) == 1);   // equal is not nearer
    Set(0, 1000, 2, 0); Set(1, 900, 2, 0); CHECK(Ask(2) == 0 && g_equal == 0);     // 100000 is the upper end
    Set(1, 301, 102, 0); CHECK(Ask(2) == 0);                                  // 300 * 300 + 100 * 100 is not below it
    Set(1, 900, 2, 0); Set(2, 317, 2, 0); CHECK(Ask(3) == 2);                                    // 316 * 316 = 99856 is below it
    Set(2, 318, 2, 0); CHECK(Ask(3) == 0);                                    // 317 * 317 = 100489 is not
    Set(0, 1, 2, 0); Set(1, 1, 2, 0); CHECK(Ask(2) == 0);                     // distance 0 is a distance
    CScriptThing::SetNull(1000, 0); Set(0, 200, 2, 0); g_imp[1] = 0; Set(2, 190, 2, 0); CHECK(Ask(3) == 2);   // an empty thing stands at NullCoord
    // the last reference of a thing: the object is released, its count deleted
    Set(0, 50, 2, 0); Set(1, 3, 2, 0); CHECK(Ask(2, 0) == 1); CHECK(g_released == 2 && g_deletes == 2); CHECK(g_releasedData == g_imp[1]);
    for (i = 0; i < g_deletes; ++i) CHECK(g_deleted[i] == &g_info[0] || g_deleted[i] == &g_info[1]);
    if (g_bad) { printf("0089a880_TEST FAIL\n"); return 1; }
    printf("0089a880_TEST PASS\n");
    return 0;
}
