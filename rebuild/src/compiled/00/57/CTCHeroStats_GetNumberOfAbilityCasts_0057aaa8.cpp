// Leaf: ?GetNumberOfAbilityCasts@CTCHeroStats@@QBEJXZ
// CTCHeroStats::GetNumberOfAbilityCasts() const -- total number of times the hero has used any ability
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AAA8, 49 bytes.
//
// Shape: GetFavouriteAbility's (0x0057AA5B) loop shape over NumberOfTimesUsedAbility (+0x130): `i != size()` with the
// entry test folded into `test edx,0FFFFFFFCh`; here nothing is stored in the loop, so size() and the first pointer
// are hoisted after the entry test and the body is a bare `add eax,[ecx] ; inc esi ; add ecx,4`. The vector is
// addressed through one materialised pointer (`add ecx,130h`).
// Layout: NumberOfTimesUsedAbility +0x130 in retail (PDB +0x140; see GetFavouriteAbility).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"

long CTCHeroStats::GetNumberOfAbilityCasts() const
{
    long casts = 0;
    for (unsigned long ability = 0; ability != NumberOfTimesUsedAbility.size(); ++ability)
        casts += NumberOfTimesUsedAbility[ability];
    return casts;
}
