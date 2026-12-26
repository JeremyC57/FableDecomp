// Leaf: ??1CHeroCombatDef@@UAE@XZ
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_DTOR
#include "engine/CHeroCombatDef.h"
namespace {   // Fidelity: scaffolding, not retail
void EmitHeroCombatDefDestructor(CHeroCombatDef* definition) { definition->CHeroCombatDef::~CHeroCombatDef(); }
}
