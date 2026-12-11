#ifndef FABLE_TEST_LINK_SUBJECT
#include "007c0ad0.cpp"
#else
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_BULLETTIMEOVERRIDE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_GETNUMBER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSTYPENAME
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingShotDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

#include "engine/ThingAlive.h"
#include "engine/GFDebugPDynamicCast.h"
#include "fable_assert.h"
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#include "engine/NThingShotHelpers.h"
#include "engine/NGlobalConsole.h"

#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

// Machine-word storage supplies engine objects whose constructors and unrelated virtual
// services are outside this test. The subject uses their actual retail class declarations.
static unsigned long shooterWords[64], weaponWords[64], targetWords[64], shotWords[64];
static unsigned long defWords[64], playerWords[16], managerWord, gameWord;
static unsigned long modeWord, shotComponentWord;
static unsigned long* const tcMapEntry[2] = {reinterpret_cast<unsigned long*>(49), &modeWord};
static bool creature;
static unsigned fallbacks, adds, inits, physicsCalls, factories, modeAdds, lookupCalls;
static C3DVector expectedPos;
static CRightHandedSet expectedSet;
static CDefPointer<const CMeleeCombatAbilityDef> ability;

struct Text { char* p; unsigned length; char data[80]; };
static Text textPool[48];
static unsigned nextText;
const char CCharString::NullChar = 0;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* s, long n) {
    assert(n == -1 && nextText < 48 && strlen(s) < 80);
    Text& text = textPool[nextText++];
    text.p = strcpy(text.data, s);
    text.length = strlen(s);
    PStringData = reinterpret_cast<CCharStringData*>(&text);
}
CCharString::CCharString(const CCharString& s) : PStringData(s.PStringData) {}
CCharString::~CCharString() {}
const CCharString& CCharString::operator=(const CCharString& s) { PStringData = s.PStringData; return *this; }
static CCharString concatenate(const CCharString& a, const char* b) {
    char buf[80];
    strcpy(buf, a.GetAsCharArray());
    strcat(buf, b);
    return CCharString(buf);
}
CCharString __fastcall operator+(const CCharString& a, const char* b) { return concatenate(a,b); }
CCharString __fastcall operator+(const CCharString& a, const CCharString& b) { return concatenate(a,b.GetAsCharArray()); }

CWideString::CWideString() {}
CWideString::~CWideString() {}
CDefStringTable GDefStringTable;
bool NGlobalConsole::GEnableShots;
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(&gameWord);
const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const {
    assert(this == reinterpret_cast<CMainGameComponent*>(&gameWord));
    return *reinterpret_cast<CGameDefinitionManager*>(&managerWord);
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const {
    assert(this == reinterpret_cast<CDefinitionManager*>(&managerWord) && index == 11);
    ++lookupCalls;
    CDefPointer<const CDefClassBase> handle;
    void* address = defWords;
    ++defWords[1];
    memcpy(&handle, &address, sizeof(address));
    return handle;
}
CDefString CDefinitionManager::GetDefClassTypeNameFromGlobalIndex(long index) const {
    assert(index == 27 && this == reinterpret_cast<CDefinitionManager*>(&managerWord));
    CDefString name;
    long tableIndex = 100;
    memcpy(&name, &tableIndex, sizeof(tableIndex));
    return name;
}
CCharString CDefStringTable::GetString(long pos) const {
    assert(this == &GDefStringTable && (pos == 100 || pos == 101));
    return CCharString(pos == 100 ? (creature ? "CREATURE" : "OBJECT") : "SHOT_TC");
}
CPlayer& CThing::GetPlayer() {
    assert(this == reinterpret_cast<CThing*>(shooterWords));
    return *reinterpret_cast<CPlayer*>(playerWords);
}
void __fastcall NThingShot::GetCreatureFirePosAndOrientation(const CThing& thing, C3DVector& pos, CRightHandedSet& rhs) {
    assert(&thing == reinterpret_cast<CThing*>(shooterWords));
    ++fallbacks;
    pos = expectedPos;
    rhs = expectedSet;
}
CThingAICreatureInit::CThingAICreatureInit(CThingPhysical* a, CThingPhysical* b, bool pc,
    const CCharString& name, const CCharString& brain, bool drawable)
    : OriginalThing(a), PreviousThing(b), ScriptName(name), OverridingBrainName(brain), PlayerCharacter(pc), Drawable(drawable) {}
static void factory(long index, const C3DVector& pos, long player) {
    ++factories;
    assert(index == 27 && player == 17 && !memcmp(&pos, &expectedPos, sizeof(pos)));
}
CThingObject* __fastcall CThingObject::Create(long index, const C3DVector& pos, long player,
        const CRightHandedSet* rhs, unsigned long flags, const CCharString& name) {
    factory(index,pos,player);
    assert(!creature && !flags && !*name.GetAsCharArray() && rhs && !memcmp(rhs,&expectedSet,sizeof(*rhs)));
    return reinterpret_cast<CThingObject*>(shotWords);
}
CThingAICreature* __fastcall CThingAICreature::Create(long index, const C3DVector& pos, long player, const CThingAICreatureInit& init) {
    factory(index,pos,player);
    assert(creature && !init.OriginalThing && !init.PreviousThing && !init.PlayerCharacter && init.Drawable &&
           !*init.ScriptName.GetAsCharArray() && !*init.OverridingBrainName.GetAsCharArray());
    return reinterpret_cast<CThingAICreature*>(shotWords);
}
bool CTCCreatureModeManager::AddMode(unsigned long n) {
    assert(this == reinterpret_cast<CTCCreatureModeManager*>(&modeWord) && n == 57);
    ++modeAdds;
    return true;
}
class PhysicsFixture {
public:
    void** table;
    void Set(const CRightHandedSet& rhs) {
        assert(!memcmp(&rhs, &expectedSet, sizeof(rhs)));
        ++physicsCalls;
    }
};
static PhysicsFixture physics;
static void* slots[76];
CTCBase* CThing::AddTC(const CCharString& name, bool active, const CTCParamsBase* params) {
    assert(this == reinterpret_cast<CThing*>(shotWords) && !strcmp(name.GetAsCharArray(),"SHOT_TC") && active && !params);
    ++adds;
    return reinterpret_cast<CTCBase*>(&shotComponentWord);
}
void NThingShot::CTCShotDefinitionBase::Init(CDefPointer<const CThingShotDef> def, CThing* shooter,
    CThing* weapon, const CThing* target, float accuracy, float damage, float buildup,
    const CDefPointer<const CMeleeCombatAbilityDef>& selectedAbility) {
    ++inits;
    assert(this == reinterpret_cast<CTCShotDefinitionBase*>(&shotComponentWord) &&
           def.Get() == reinterpret_cast<CThingShotDef*>(defWords) && defWords[1] == 3 &&
           shooter == reinterpret_cast<CThing*>(shooterWords) && weapon == reinterpret_cast<CThing*>(weaponWords) &&
           target == reinterpret_cast<CThing*>(targetWords) && accuracy == .625f && damage == 2.25f &&
           buildup == .75f && &selectedAbility == &ability);
}
int main() {
    void (PhysicsFixture::*set)(const CRightHandedSet&) = &PhysicsFixture::Set;
    assert(sizeof(set) == sizeof(slots[75]));
    memcpy(&slots[75], &set, sizeof(set));
    physics.table = slots;
    C3DVector suppliedPos(3,4,5);
    CRightHandedSet suppliedSet;
    float axes[] = {1,0,0,0,-1,0};
    memcpy(&suppliedSet,axes,sizeof(axes));
    for (unsigned scenario = 0; scenario < 32; ++scenario) {
        creature = (scenario & 1) != 0;
        bool dead = (scenario & 2) != 0, usePos = (scenario & 4) != 0, useSet = (scenario & 8) != 0;
        NGlobalConsole::GEnableShots = (scenario & 16) != 0;
        nextText = fallbacks = adds = inits = factories = physicsCalls = modeAdds = lookupCalls = 0;
        memset(shotWords,0,sizeof(shotWords));
        memset(shooterWords,0,sizeof(shooterWords));
        memset(defWords,0,sizeof(defWords));
        defWords[1] = 1;
        defWords[0x60/4] = 101;
        defWords[0x7c/4] = 27;
        playerWords[0x28/4] = 17;
        shotWords[0x24/4] = 1UL << 17;
        shotWords[0x44/4] = reinterpret_cast<unsigned long>(tcMapEntry);
        shotWords[0x48/4] = reinterpret_cast<unsigned long>(tcMapEntry + 2);
        shotWords[0x60/4] = reinterpret_cast<unsigned long>(&physics);
        reinterpret_cast<unsigned char*>(shooterWords)[0x91] = dead;
        CCharString shooterName("Briar");
        memcpy(shooterWords + 0x74/4, &shooterName, sizeof(shooterName));
        expectedPos = suppliedPos;
        expectedSet = suppliedSet;
        if (!usePos || !useSet) {
            expectedPos = C3DVector(-7,8,9);
            float fallbackAxes[] = {0,1,0,0,0,1};
            memcpy(&expectedSet,fallbackAxes,sizeof(fallbackAxes));
        }
        CThing* result = NThingShot::CreateShot(11, reinterpret_cast<CThing*>(shooterWords), reinterpret_cast<CThing*>(weaponWords),
            reinterpret_cast<CThing*>(targetWords), .625f, 2.25f, .75f, ability,
            usePos ? &suppliedPos : 0, useSet ? &suppliedSet : 0);
        unsigned enabled = NGlobalConsole::GEnableShots ? 1 : 0;
        assert(result == (enabled ? reinterpret_cast<CThing*>(shotWords) : 0) && inits == enabled &&
               adds == enabled && factories == enabled && lookupCalls == enabled && defWords[1] == 1 &&
               fallbacks == (enabled && (!usePos || !useSet)) && modeAdds == (enabled && creature) &&
               physicsCalls == (enabled && creature));
        if (enabled && creature)
            assert(!strcmp(reinterpret_cast<CCharString*>(shotWords + 0x74/4)->GetAsCharArray(),
                           dead ? "creature_shot" : "Briar_creature_shot"));
    }
    puts("007c0ad0_TEST PASS");
}
