// Leaf: ?IsConflicting@CTattooDef@@QBE_NABV1@@Z
// Flags: /O2 /Oy /W3
// The const-reference member appears in both PDBs and at FableWin 023070A2.
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CTattooDef.h"
#pragma optimize("s",on)
inline bool CTattooDef::IsConflicting(const CTattooDef& other) const
{
    unsigned long common = other.CoversBodyAreaFlags & CoversBodyAreaFlags;
    if (common) {
        if (common != 8) return true;
        if (other.SpecificCoversBodyAreaFlags & SpecificCoversBodyAreaFlags) return true;
        if (SpecificCoversBodyAreaFlags == 0) return true;
        if (other.SpecificCoversBodyAreaFlags == 0) return true;
    }
    return false;
}

// Preserve the out-of-line inline member used by the inventory trade TU.
namespace {
typedef bool (CTattooDef::*ConflictPredicate)(const CTattooDef&) const;
ConflictPredicate conflictPredicate = &CTattooDef::IsConflicting;
}
