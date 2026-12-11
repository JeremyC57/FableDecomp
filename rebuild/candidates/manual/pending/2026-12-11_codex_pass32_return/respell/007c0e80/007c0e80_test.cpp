#ifndef FABLE_TEST_LINK_SUBJECT
#include "007c0e80.cpp"
#else
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingShotDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/NThingShotHelpers.h"
#include "engine/NGlobalConsole.h"
#include "engine/CTCWeapon.h"

#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned long defWords[64], shooterWords[64], weaponWords[64], shotWords[64], targetWords[64];
static unsigned long managerWord, gameWord, weaponComponent, shotComponentWord;
static long weaponDefIndex, expectedIndex;
static CThing* expectedShooter;
static CThing* expectedWeapon;
static const CThing* expectedTarget;
static unsigned lookups, inits, adds, weaponQueries;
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
    assert(this == reinterpret_cast<CDefinitionManager*>(&managerWord) && index == expectedIndex);
    ++lookups;
    CDefPointer<const CDefClassBase> handle;
    void* address = defWords;
    ++defWords[1];
    memcpy(&handle, &address, sizeof(address));
    return handle;
}
CCharString CDefStringTable::GetString(long pos) const {
    assert(this == &GDefStringTable && pos == expectedIndex + 100);
    return CCharString(pos == 116 ? "ARROW_TC" : "FIREBALL_TC");
}
long CTCWeapon::GetCreatedShotDefGlobalIndex() const {
    assert(this == reinterpret_cast<CTCWeapon*>(&weaponComponent));
    ++weaponQueries;
    return weaponDefIndex;
}
CTCBase* CThing::AddTC(const CCharString& name, bool active, const CTCParamsBase* params) {
    assert(this == reinterpret_cast<CThing*>(shotWords) && active && !params &&
           !strcmp(name.GetAsCharArray(), expectedIndex == 16 ? "ARROW_TC" : "FIREBALL_TC"));
    ++adds;
    return reinterpret_cast<CTCBase*>(&shotComponentWord);
}
void NThingShot::CTCShotDefinitionBase::Init(CDefPointer<const CThingShotDef> def, CThing* shooter, CThing* weapon,
    const CThing* target, float accuracy, float damage, float buildup, const CDefPointer<const CMeleeCombatAbilityDef>& selectedAbility) {
    ++inits;
    assert(this == reinterpret_cast<CTCShotDefinitionBase*>(&shotComponentWord) &&
           def.Get() == reinterpret_cast<CThingShotDef*>(defWords) && defWords[1] == 3 &&
           shooter == expectedShooter && weapon == expectedWeapon && target == expectedTarget &&
           accuracy == .625f && damage == 2.25f && buildup == .75f && &selectedAbility == &ability);
}
static void addWeaponComponent(unsigned long* words) {
    static unsigned long pair[] = {72, reinterpret_cast<unsigned long>(&weaponComponent)};
    words[0x28/4] = 1UL << 8;
    words[0x44/4] = reinterpret_cast<unsigned long>(pair);
    words[0x48/4] = reinterpret_cast<unsigned long>(pair + 2);
}
int main() {
    addWeaponComponent(shooterWords);
    addWeaponComponent(weaponWords);
    for (unsigned s = 0; s < 64; ++s) {
        NGlobalConsole::GEnableShots = (s & 1) != 0;
        expectedShooter = s & 2 ? reinterpret_cast<CThing*>(shooterWords) : 0;
        CThing* suppliedWeapon = s & 4 ? reinterpret_cast<CThing*>(weaponWords) : 0;
        expectedWeapon = suppliedWeapon ? suppliedWeapon : expectedShooter;
        expectedTarget = s & 8 ? reinterpret_cast<CThing*>(targetWords) : 0;
        long overrideIndex = s & 16 ? 17 : -1;
        weaponDefIndex = s & 32 ? 16 : -1;
        expectedIndex = overrideIndex > 0 ? overrideIndex : weaponDefIndex;
        unsigned query = NGlobalConsole::GEnableShots && expectedWeapon && overrideIndex <= 0;
        unsigned created = NGlobalConsole::GEnableShots && expectedWeapon && expectedIndex > 0;
        nextText = lookups = inits = adds = weaponQueries = 0;
        defWords[1] = 1;
        defWords[0x60/4] = expectedIndex + 100;
        CThing* result = NThingShot::CreateShot(*reinterpret_cast<CThing*>(shotWords), expectedShooter, suppliedWeapon,
            expectedTarget, .625f, 2.25f, .75f, ability, overrideIndex);
        assert(result == (created ? reinterpret_cast<CThing*>(shotWords) : 0) && weaponQueries == query &&
               inits == created && adds == created && lookups == created && defWords[1] == 1);
    }
    puts("007c0e80_TEST PASS");
}
