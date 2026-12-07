// CCreatureAction_BanditKingAttack::IsToFaceTarget() const -- returns the FaceTarget flag (+0x114) the constructor stored
// Leaf: ?IsToFaceTarget@CCreatureAction_BanditKingAttack@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C94B0, 7 bytes: mov al,[ecx+0x114] ; ret. Vftable 0x01281B0C slot 73 (its only reference).
// Port + respell (agent BEH41, uBK): was ?IsToFaceTarget@CCreatureAction_BanditKingAttack_Methods@@QAEDXZ (a made-up `_Methods` wrapper returning
//   char); now the PDB member (Ego_r + FableWin ?IsToFaceTarget@CCreatureAction_BanditKingAttack@@UBE_NXZ, public const virtual), declared by
//   engine/CCreatureAction_BanditKingAttack.h VIRTUAL_MODEL (slot 73), as the landed slot rows 0x008C9490 / 0x008C94A0 / 0x008C8080 are.
//   The uBK ctor 0x008C9410's emitted ??_7 names this spelling at slot 73.
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "engine/CCreatureAction_BanditKingAttack.h"
bool CCreatureAction_BanditKingAttack::IsToFaceTarget() const
{
    return FaceTarget;
}
