// CMusicManager::CacheMusicSet(long music_set) -- compiled out of the release build: an empty body (`ret 4`)
// Leaf: ?CacheMusicSet@CMusicManager@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BD890, 3 bytes: `ret 4`.
// NF558 (2026-11-30, target self NAME_FIX): the CGameScriptInterface slot 698 CacheMusicSet (0x00891310) tail-jumps here with the
//   world's music manager (CWorld +0x6C), as Ego_r 0x008CE090 jumps to ?CacheMusicSet@CMusicManager@@QAEXJ@Z at Ego_r 0x006FA110, the
//   same 3-byte `ret 4` (FableWin.pdb 0x02462310 is the debug body: an assert, then CacheMusic of the set's two music entries). Ego_r
//   0x006FA110 sits in its CMusicManager stub run between ClearCinematicOverridingMusicSet 0x006FA100 and SetUIOverridingMusicSet
//   0x006FA120 (the header's declaration order); retail 0x006BD890 sits in the CMusicManager TU between ResetMusicEntriesOffsets
//   0x006BD870 and UpdateCurrentMusicOffset 0x006BD8A0, and its only reference is the slot's `jmp` at 0x00891316 (no absolute
//   reference: not a folded stub). Was the gap-scan junk self ?Hook@T@@QAEXH@Z.
// Header: engine/CMusicManager.h declares CacheMusicSet(long) (Ego_r / FableWin name set); its includes as the landed 0x006BD9B0 sets them.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CMusicManager.h"

void CMusicManager::CacheMusicSet(long music_set)
{
}
