// CTCEnemy::AreThingsAllies(const CThing& thing1, const CThing& thing2) -- resolve each thing's governing enemy component (and the thing it speaks for) and report whether each side counts the other as an ally; false when either side has no enemy component or is friends with everything
// Leaf: ?AreThingsAllies@CTCEnemy@@SI_NABVCThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076D4F0, 176 bytes, static `__fastcall` (thing1 in ecx, thing2 in edx), `ret`.
// Name: FableWin.pdb `?AreThingsAllies@CTCEnemy@@SI_NABVCThing@@0@Z`; landed callers declare `AreThingsAllies @ 0x0076D4F0
//   (__fastcall)` (five call sites: 0x0064A2A5, 0x006A7A46, 0x00744D79, 0x0090F18F, 0x00936B5C). The catalog name is right;
//   the class is CTCEnemy.
// Callees: CTCEnemy::CalculateEnemyTC(const CThing&, const CTCEnemy**, const CThing*&, bool) 0x0076CFE0 (private static
//   __fastcall: `?CalculateEnemyTC@CTCEnemy@@CI_NABVCThing@@PAPBV1@AAPBV2@_N@Z`); CTCEnemy::IsAllyOf(const CThing&) const
//   0x0076D460 (landed).
// Layout: CThing's class type byte +0x10 (Ego_r.pdb CClass::Type; 2 is tested); CTCEnemy FriendsWithEverythingFlag +0x0c
//   (IsFriendsWithEverything() inlined).
// Shape: both enemy pointers start null and both owner pointers start at the things; each lookup's flag is "the OTHER
//   thing is of class type 2" (the constant 2 lives in bl); the two ally answers are computed into named bools before the
//   `return ally1 && ally2;` (`mov eax,1` / `xor eax,eax`), the early rejections are `return false` (`xor al,al`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCENEMY_QUERIES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCEnemy.h"

bool FABLE_FASTCALL CTCEnemy::AreThingsAllies(const CThing& thing1, const CThing& thing2)
{
    const CTCEnemy* enemy1;
    const CTCEnemy* enemy2;
    const CThing* owner1;
    const CThing* owner2;
    {   // the out-parameters live in their own scope, as in the sibling AreThingsEnemies 0x0076D2F0; CalculateEnemyTC stays declared only
        const CTCEnemy* enemy_tc1 = 0;
        const CTCEnemy* enemy_tc2 = 0;
        const CThing* enemy_thing1 = &thing1;
        const CThing* enemy_thing2 = &thing2;
        CalculateEnemyTC(thing1, &enemy_tc1, enemy_thing1, thing2.GetType() == 2);
        CalculateEnemyTC(thing2, &enemy_tc2, enemy_thing2, thing1.GetType() == 2);
        enemy1 = enemy_tc1; enemy2 = enemy_tc2; owner1 = enemy_thing1; owner2 = enemy_thing2;
    }
    if (enemy1 == 0 || enemy1->IsFriendsWithEverything())
        return false;
    if (enemy2 == 0 || enemy2->IsFriendsWithEverything())
        return false;
    bool ally1 = enemy1->IsAllyOf(*owner2);
    bool ally2 = enemy2->IsAllyOf(*owner1);
    return ally1 && ally2;
}
