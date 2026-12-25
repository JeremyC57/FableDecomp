// CWhisperBattleDef::Copy(const CDefClassBase* other) -- copy every member of another CWhisperBattleDef
// Leaf: ?Copy@CWhisperBattleDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4648.
// Name: slot 19 of the class table 0x01242D6C; FableWin.pdb 0x01BA1245 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWHISPERBATTLEDEF_ALLOC
#define FABLE_RETAIL_CWHISPERBATTLEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CWhisperBattleDef.h"
#pragma optimize("s", on)

void CWhisperBattleDef::Copy(const CDefClassBase* other)
{
    const CWhisperBattleDef& source = *(const CWhisperBattleDef*)other;
    CParentDefClassBase::operator=(source);
    NumGetHitsBeforeSommersault = source.NumGetHitsBeforeSommersault;
    NumPhase2Potions = source.NumPhase2Potions;
}
