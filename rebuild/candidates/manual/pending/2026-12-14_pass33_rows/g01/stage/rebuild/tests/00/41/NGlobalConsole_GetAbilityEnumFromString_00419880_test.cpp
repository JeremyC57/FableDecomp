#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_GLOBALCONSOLE_ABILITY_PASS32
#include "fable_string.h"
#include "engine/NGlobalConsole.h"

static const char* const names[] = {
    "HERO_ABILITY_NULL", "HERO_ABILITY_FORCE_PUSH", "HERO_ABILITY_TIME_SPELL",
    "HERO_ABILITY_ENFLAME_SPELL", "HERO_ABILITY_PHYSICAL_SHIELD_SPELL",
    "HERO_ABILITY_TURNCOAT_SPELL", "HERO_ABILITY_DRAIN_LIFE_SPELL",
    "HERO_ABILITY_RAISE_DEAD_SPELL", "HERO_ABILITY_BERSERK",
    "HERO_ABILITY_DOUBLE_STRIKE", "HERO_ABILITY_SUMMON_SPELL",
    "HERO_ABILITY_LIGHTNING_SPELL", "HERO_ABILITY_BATTLE_CHARGE",
    "HERO_ABILITY_ASSASSIN_RUSH", "HERO_ABILITY_HEAL_LIFE_SPELL",
    "HERO_ABILITY_GHOST_SWORD_SPELL", "HERO_ABILITY_FIREBALL_SPELL",
    "HERO_ABILITY_MULTI_ARROW", "HERO_ABILITY_DIVINE_WRATH_SPELL",
    "HERO_ABILITY_UNHOLY_POWER_SPELL"
};

static unsigned cases, hits;

// The lookup borrows its input. Supply the packed VC7.1 string representation
// directly so the test does not have to define the landed allocation owners.
static void check(const char* text, unsigned expected)
{
    char buffer[96] = {0};
    if (text)
        strcpy(buffer, text);
    char* data = buffer;
    unsigned long length = strlen(buffer);
    unsigned long capacity = sizeof(buffer);
    long references = 1;
    unsigned char storage[sizeof(CCharStringData)] = {0};
    if (sizeof(storage) != 17 || sizeof(CCharString) != sizeof(void*))
        exit(2);
    memcpy(storage, &data, sizeof(data));
    memcpy(storage + 4, &length, sizeof(length));
    memcpy(storage + 8, &capacity, sizeof(capacity));
    memcpy(storage + 13, &references, sizeof(references));
    const void* block = text ? storage : 0;
    const CCharString& input = *reinterpret_cast<const CCharString*>(&block);
    unsigned actual = NGlobalConsole::GetAbilityEnumFromString(input);
    if (actual != expected || (text && strcmp(buffer, text) != 0)) {
        printf("case %u, expected %u, got %u\n", cases, expected, actual);
        exit(1);
    }
    ++cases;
    if (actual)
        ++hits;
}

int main()
{
    check(0, 0);
    check("", 0);
    check("HERO_ABILITY", 0);
    check("?", 0);
    for (unsigned id = 0; id < sizeof(names) / sizeof(*names); ++id) {
        const char* name = names[id];
        // Raise Dead is skipped between Drain Life and Berserk.
        check(name, id != 7 && id <= 17 ? id : 0);
        for (unsigned i = 0; i < strlen(name); ++i) {
            char changed[96];
            strcpy(changed, name);
            changed[i] = 0;
            check(changed, 0);
            changed[i] = 'x';
            check(changed, 0);
            changed[i] = char(0xff);
            check(changed, 0);
        }
        char extra[96];
        strcpy(extra, name);
        strcat(extra, "x");
        check(extra, 0);
    }
    if (hits != 16)
        return 3;
    printf("%u lookups, %u recognized\n", cases, hits);
    puts("00419880_TEST PASS");
    return 0;
}
