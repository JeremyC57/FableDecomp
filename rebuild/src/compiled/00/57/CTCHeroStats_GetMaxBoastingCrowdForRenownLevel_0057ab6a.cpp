// Leaf: ?GetMaxBoastingCrowdForRenownLevel@CTCHeroStats@@QBEJJ@Z
// CTCHeroStats::GetMaxBoastingCrowdForRenownLevel(long) const -- the largest boasting crowd allowed at the hero's renown level (the table's last entry past its end, 0 for an empty table)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AB6A, 86 bytes. The stack argument is not read (`ret 4`); the level
// used is the RenownLevel member.
// Callee: CTCBase::GetDefinitionManager() @ 0x006869D0 (ParentThing's definition holder; +0xDC its CDefPointer<CHeroStatsDef>).
//
// Shape: three separate size() evaluations of CHeroStatsDef::RenownLevelMaxBoastingCrowd (`sub ; sar 2` each): the
// guard (`sar ; je` to a trailing `xor eax,eax`), the unsigned clamp test (`cmp ; jb`), and `size() - 1` (`dec ecx`) in
// the clamp arm -- a ternary `level < size() ? level : size() - 1` indexing the first pointer. The guard is
// `if (size() > 0) { ... return ...; } return 0;` -- the early-out `if (size() == 0) return 0;` emits
// `test ecx,0FFFFFFFCh ; jne` with the zero arm first.
// Layout: RenownLevel +0x70 in retail (PDB +0x78); CHeroStatsDef::RenownLevelMaxBoastingCrowd +0xC4 (PDB +0xD4: the
// definition head is 4 bytes smaller and three 12-byte vectors precede it).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
#define FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroStats.h"

long CTCHeroStats::GetMaxBoastingCrowdForRenownLevel(long renown_level) const
{
    const CHeroStatsDef* def = GetDefinitionManager().PHeroStatsDef;
    if (def->RenownLevelMaxBoastingCrowd.size() > 0) {
        unsigned long level = (unsigned long)RenownLevel < def->RenownLevelMaxBoastingCrowd.size()
            ? RenownLevel : def->RenownLevelMaxBoastingCrowd.size() - 1;
        return def->RenownLevelMaxBoastingCrowd[level];
    }
    return 0;
}
