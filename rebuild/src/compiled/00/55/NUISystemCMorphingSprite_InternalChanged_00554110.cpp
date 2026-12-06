// NUISystem::CMorphingSprite::InternalChanged() -- look up the target state (result unused), then the inherited CChangingStateComponent test
// Leaf: ?InternalChanged@CMorphingSprite@NUISystem@@UAE_NXZ
// Retail 0x00554110, 28 bytes. CMorphingSprite vftable 0x0124A49C slot 138 (Ego_r + FableWin ?InternalChanged@CMorphingSprite@NUISystem@@UAE_NXZ;
// the landed ??_E / ??_G rows 0x00555120 / 0x00555130 / 0x00555140 already emit this spelling for the slot). Calls GetState(TargetState)
// (slot 135, +0x21C, +0x148), then tail-jumps to the base's InternalChanged 0x0052C780 (CSprite does not override it, so the qualified
// CSprite::InternalChanged() call binds ?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ).
// PRIORITY def20 (DEF19): was a row-local CSprite / CMorphingSprite model (void returns; the base spelt
// ?InternalChanged@CSprite@NUISystem@@UAEXXZ through a reloc_bindings binder line onto 0x0052C780); now the shared
// engine/NUISystem_CMorphingSprite.h (with the two defines its landed includers 0x00555120 / 0x00555130 / 0x00555140 use).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CMorphingSprite.h"
bool NUISystem::CMorphingSprite::InternalChanged()
{
    GetState(TargetState);
    return CSprite::InternalChanged();
}
