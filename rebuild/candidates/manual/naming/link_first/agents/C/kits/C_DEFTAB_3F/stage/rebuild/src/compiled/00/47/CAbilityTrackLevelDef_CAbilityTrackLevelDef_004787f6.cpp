// CAbilityTrackLevelDef::CAbilityTrackLevelDef(const CAbilityTrackLevelDef& other) -- copy constructor: the base definition, the class table, then every member
// Leaf: ??0CAbilityTrackLevelDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004787F6, 45 bytes.
// Name: Ego_r.pdb 0x0047C97A and FableWin.pdb 0x01A2D18F. Class table 0x01236504.
// Class: engine/CAbilityTrackLevelDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL
#include "engine/CAbilityTrackLevelDef.h"
#pragma optimize("s", on)

CAbilityTrackLevelDef::CAbilityTrackLevelDef(const CAbilityTrackLevelDef& other)
    : CParentDefClassBase(other)
    , ExperienceCost(other.ExperienceCost)
    , AbilityUnlocked(other.AbilityUnlocked)
    , Description(other.Description)
{
}
