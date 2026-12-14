// Leaf: ?Copy@CAttackPatternDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CAttackPatternDef.h"

void CAttackPatternDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CAttackPatternDef*>(other);
}
