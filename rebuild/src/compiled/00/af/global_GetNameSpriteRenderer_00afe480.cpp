// NParticleEngine::CPSCRenderSprite::GetGUIName() const -- the component's display name "Sprite Renderer" as a CCharString
// Leaf: ?GetGUIName@CPSCRenderSprite@NParticleEngine@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE480, 25 bytes: push esi ; mov esi,[esp+8] ; push -1 ; push offset "Sprite Renderer" ; mov ecx,esi ;
//   call CCharString::CCharString(const char*, long) 0x0099EBF0 ; mov eax,esi ; pop esi ; ret 4 (the hidden result pointer is the one stack argument).
// Name: Ego_r.pdb + FableWin.pdb; slot 6 of the vftable 0x0129F67C (its only reference), GetGUIName in engine/CPSCBase.h, as the landed 0x00B05A90 and
//   0x00B1FF50. Was the stand-in ?GetName_SpriteRenderer@global_Methods@@.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPSCRENDERSPRITE_ALLOC
#include "engine/CPSCRenderSprite.h"

CCharString NParticleEngine::CPSCRenderSprite::GetGUIName() const
{
    return CCharString("Sprite Renderer", -1);
}
