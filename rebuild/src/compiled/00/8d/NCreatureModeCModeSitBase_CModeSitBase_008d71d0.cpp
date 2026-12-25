// Leaf: ??1CModeSitBase@NCreatureMode@@UAE@XZ
// NCreatureMode::CModeSitBase::~CModeSitBase() -- this class's vtable (0x01285698), the counted action pointer at +0x24/+0x28 released (the info block's count decremented, its deleter called on its data and the block freed @ 0x00BFE9BC when the count reaches zero, both words cleared), then the inline CModeBase destructor (vtable 0x012673CC, the name string at +0xc @ 0x0099EAE0, the CAnimFilterBase member at +8 with its vtable 0x0122FFCC)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D71D0, length 81 bytes.
// Callees: the info block's deleter through its +4 slot (`__fastcall`, the data at +8 in ecx), operator delete @ 0x00BFE9BC, CCharString::~CCharString @ 0x0099EAE0. The counted release re-reads the member for every access (`dec [eax] ; mov eax,[esi+28h] ; cmp [eax],0`), the landed CCountedPointer shape. Shape: `this` in esi, `ret`.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeSitFloor.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x01285698 has retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeSitFloor.h"
namespace NCreatureMode {
CModeSitBase::~CModeSitBase()
{
}
}
