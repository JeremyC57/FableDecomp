// CHeroSoulsCreatureDef::CHeroSoulsCreatureDef() -- default constructor: CDefClassBase, own vtable, then the CreatureType and Location strings (NumCreatures left to the defaults pass)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F27650, 48 bytes, thiscall, returns `this`: CDefClassBase::CDefClassBase() 0x0042D9E0,
//   vtable 0x012FB500, CCharString() 0x0099E4B0 on +0x28 and +0x2C (the first member address formed before the vtable store).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 456 "landed 0xF27650 CFireheartMinigameDef = CHeroSoulsCreatureDef default ctor,
//   and in it 0x42D9E0 is the CDefClassBase ctor (not CPSCBase)"; hand456 README): vtable 0x012FB500 is the one the landed
//   CHeroSoulsCreatureDef copy constructor 0x00F27060 stores (slot 20 returns sizeof 0x34, slot 18 persists CreatureType +0x28,
//   Location +0x2C, NumCreatures +0x30), and that row names this one as its default constructor; Ego_r.pdb
//   CHeroSoulsCreatureDef (52 bytes) = CDefClassBase, CreatureType +40, Location +44, NumCreatures +48; the base ctor
//   0x0042D9E0 is landed as CDefClassBase::CDefClassBase. Callers 0x00F275D0 / 0x00F27B6B.
// Model: the 0x00F27060 row's local CDefClassBase (engine/CDefClassBase.h has no member functions) and CCharString.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f27650 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CHeroSoulsCreatureDef@@QAE@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: inline_depth(1) on the out-of-class base definition expands one level at
// the derived site, retaining CDefClassBase() there. Default depth folds through to CResource.
// Keep it below the derived constructor so the sub-definition deleting destructor uses normal depth.
// The 52-byte type has two default-constructed strings. NumCreatures is assigned later.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#include "engine/CHeroSoulsCreatureDef.h"

CHeroSoulsCreatureDef::CHeroSoulsCreatureDef()
{
}
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
inline CSubDefClassBase::CSubDefClassBase() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
