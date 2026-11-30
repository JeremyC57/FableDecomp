// CAnimComponentStrikeResponseAnim::Clone() const -- a fresh component from the virtual Alloc (slot 4), then the response anim name copied
// Leaf: ?Clone@CAnimComponentStrikeResponseAnim@@UBEPAVCAnimComponentBase@@XZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n38, R520-2 port_onto_header): defined on the real class of
//   engine/CAnimComponentStrikeResponseAnim.h (FABLE_RETAIL_ANIMCOMPONENT: ResponseAnimName +0x08; RTTI vtable 0x01255828 slot 5, the
//   Ego_r.pdb / FableWin.pdb spelling), in the preamble of the landed 0x005DB490. Callee CCharString::operator= 0x0099EFB0. Was the same
//   member on a local CAnimComponentBase / CCharString model (v0..v3 / CreateInstance placeholders).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"

CAnimComponentBase* CAnimComponentStrikeResponseAnim::Clone() const
{
    CAnimComponentStrikeResponseAnim* component = (CAnimComponentStrikeResponseAnim*)Alloc();
    component->ResponseAnimName = ResponseAnimName;
    return component;
}
