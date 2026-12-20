// CTCKraken::OnDie() -- the dying Kraken kills its tentacles and ends its head effects
// Leaf: ?OnDie@CTCKraken@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FB230, 16 bytes: `call 0x007FB1C0` (KillTentacles), then the tail jump to EndHeadEffects 0x007FB150.
// Name evidence: Ego_r.pdb 0x007F7230 + FableWin.pdb 0x02776E00 ?OnDie@CTCKraken@@UAEXXZ; retail symbol map tier P1 (vt, cdx: the retail RTTI
//   vftable of CTCKraken). Was the made-up `?Dest_val@@YIXPAX@Z` (3 definers: group-1 collision). Callees: Ego_r / FableWin
//   ?KillTentacles@CTCKraken@@AAEXXZ and ?EndHeadEffects@CTCKraken@@QAEXXZ (both landed under those spellings).
// Class: engine/CTCKraken.h (declares OnDie, KillTentacles, EndHeadEffects), the define set of the landed 0x007FB120.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCKraken.h"

void CTCKraken::OnDie()
{
    KillTentacles();
    EndHeadEffects();
}
