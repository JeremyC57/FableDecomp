// CFireheartMinigameDef::Transfer(CPersistContext& context) -- transfer the two effect names (MoonFX, SunFX) and the three text ids (Quit, Yes, No)
// Leaf: ?Transfer@CFireheartMinigameDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF6F4, 68 bytes, thiscall, `ret 4`; reached only through vftable slot 18.
// Callees: CPersistContext::Transfer<CCharString> @ 0x00431143 (twice), CPersistContext::Transfer<unsigned long> @ 0x00431020 (three times).
// NF563 (2026-12-01, NF554-1 slot-named row, slot 18 of vftable 0x0123E584, RTTI .?AVCFireheartMinigameDef@@): onto
//   engine/CFireheartMinigameDef.h (FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_VIRTUAL_MODEL, slot 18 declaration) as the landed slot 20 row 0x004D665A,
//   with engine/CPersistContext.h (Transfer<T>(T&)) as the landed CShopItemDef::Transfer 0x004DE3AF; Ego_r.pdb 0x004F9A81 / FableWin.pdb
//   0x01BC107F ?Transfer@CFireheartMinigameDef@@UAEXAAVCPersistContext@@@Z. Second check (NF542-2): both twins call the CCharString transfer
//   twice, then the unsigned long transfer three times, at the same points (their named forms carry the debug name argument). Members
//   MoonFX +0x28, SunFX +0x2C (CCharString), QuitText +0x30, YesText +0x34, NoText +0x38 (the header's names).
//   Was the row-local stand-in ?Transfer@CContextSensitiveItemDef@@QAEXAAVCPersistContext@@@Z.
#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CFireheartMinigameDef.h"
#pragma optimize("s",on)

void CFireheartMinigameDef::Transfer(CPersistContext& context)
{
    context.Transfer(*(CCharString*)(&MoonFX_PStringData));
    context.Transfer(*(CCharString*)(&SunFX_PStringData));
    context.Transfer(QuitText);
    context.Transfer(YesText);
    context.Transfer(NoText);
}
