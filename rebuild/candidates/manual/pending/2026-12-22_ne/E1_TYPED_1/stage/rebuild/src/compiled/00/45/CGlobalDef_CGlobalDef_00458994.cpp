// CGlobalDef::CGlobalDef() -- the global definition: CParentDefClassBase part, four empty sound/speech strings, the switch and track engine graphics zeroed, an empty conversation-camera map and two empty vectors
// Leaf: ??0CGlobalDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458994, length 153 bytes.
// Label correction: the catalog's "CTCDExplosiveTrail::CTCDExplosiveTrail" is propagated and wrong: the vtable stored, 0x01234C8C,
// is CGlobalDef's (rtti-vtables.tsv: slot 0 0x00458A33, slot 20 GetSizeofClass 0x00458A2D), and the members fit Ego_r.pdb
// CGlobalDef 4 bytes lower than the PDB (the retail def root is 4 bytes shorter).
// Callees: CParentDefClassBase::CParentDefClassBase() @ 0x00430370, CCharString::CCharString() @ 0x0099E4B0 (x4),
// map<long,CCharString>::map() @ 0x00454AD1 (out of line; the manifest's "CDisplayManager::CopyBackBufferToTexture" is propagated).
// Layout (retail): PickupGoldSoundCriteria +0x90, PickupItemSoundCriteria +0x94, OnClickSoundCriteria +0x98, MimeSpeechIndex +0xAC,
// SwitchGraphic +0xD8 and TrackGraphic +0xE6 (CEngineGraphic, 14 packed bytes: BankIndex, AnimStep, RenderSizeX, AdditiveAlpha,
// Type), ConversationCameras +0xF4, PermittedAINarrators +0x100, DialogueLayers +0x10C (12-byte vectors). Size-optimised module.
// Shape: `optimize("s")` (fldz float zeros, lea'd member addresses, one ebx zero register); the CEngineGraphic inline ctor
// zeroes its two floats first.
// The destructor is the compiler's (Ego_r.pdb and FableWin.pdb type records flag ~CGlobalDef as compiler-generated), so this unit also holds
//   ~CGlobalDef 0x00458A4F and the scalar deleting destructor 0x00458A33 (thin rows).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE            // ~vector 0x00414EA0, 0x0045322C stay calls
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY              // ~_Rb_tree 0x004543AF
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE                 // map() 0x00454AD1 stays a call
#define FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT
#include "engine/CGlobalDef.h"
#include "engine/NSpeechGainManager.h"

CGlobalDef::CGlobalDef()
{
}
