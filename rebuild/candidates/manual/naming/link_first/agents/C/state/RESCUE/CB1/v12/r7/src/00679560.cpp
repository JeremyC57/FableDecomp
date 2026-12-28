// COpinionReactionManagerDef::COpinionReactionManagerDef() -- default constructor: the inlined parent-def bases over CResource, own vtable, empty blur vector, eight empty reaction maps, empty match list, zeroed frequency-traits table and its two row cursors
// Leaf: ??0COpinionReactionManagerDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00679560, length 472 bytes, plain `ret`.
// Identity: the vtable stored is 0x0125B7DC = COpinionReactionManagerDef (rtti-vtables.tsv: slot 0 ??_G 0x0067C570,
//   slot 18 Transfer 0x00679740, slot 19 Copy 0x0067CE40, slot 20 GetSizeofClass 0x0067C3B0 -- all landed); the PDB
//   names ??0COpinionReactionManagerDef@@QAE@XZ (Ego_r donor 0x006AB9C0, FableWin 0x0183DA38). The catalog label
//   "CResource_Constructor" names the first callee, not this function.
// Callees: CResource::CResource @ 0x009FBEC0, malloc @ 0x00BFEA0E (eight 0x18-byte tree header nodes, one 0xC list node).
// Layout (Ego_r.pdb COpinionReactionManagerDef, retail STLport sizes): CParentDefClassBase (byte packed, 0x39)
//   {CDefClassBase: PDefManager +0x1c, GlobalIndex +0x20, Setup/Template/DefaultValsApplied bits +0x24;
//   InstantiationName +0x25; SubDefInfoMap +0x29 (vector 0xc, compare, Dirty +0x36)}; AttitudeBlur +0x3c,
//   AttitudeCondition +0x48, TargetingCondition +0x54, PreReactionDelay +0x60, ToleranceToBeingHit +0x6c,
//   BlockFurtherReactions +0x78, AllowSpeechOnNonPureAISpeaker +0x84, AllowWhileCarrying +0x90,
//   AllowWhileFollowingPlayer +0x9c, Matches +0xa8, FrequencyTraitsArray +0xac (LowHigh[2][79]),
//   FrequencyTraits +0x324, FrequencyTraitsHigh +0x328. Same model as the landed CUIStateDef ctor 0x00630350.
// Shape: STLport 4.6 container constructors inline (vector zeros; _Rb_tree_base header from malloc then
//   _M_empty_initialize; _List_base self-linked node); CReactionFrequencyTraitsArray's user ctor (PDB ??0, inlined)
//   is the unsigned 79-step loop clearing both rows.
// Model (DEF12 port, 2026-12-06; pdcbG follow-up, PRIORITY def13 ??1 debt): the shared engine/COpinionReactionManagerDef.h (the landed Alloc
//   0x0044C2E8's define set) over CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE (R1) and the inline base ctors; two add-only opt-ins:
//   engine/CReactionFrequencyTraitsArray.h _CTOR (the inline user ctor + the out-of-line dtor 0x0067A520 declared) and engine/COpinionReactionManagerDef.h
//   _DTOR_DECL (~COpinionReactionManagerDef user-declared virtual, out of line 0x00678460). Replaces the row-local chain whose ??1CParentDefClassBase@@UAE@XZ
//   copy was 1 instruction; this object's copy is now 0x00430300's (12) and its ??_GCOpinionReactionManagerDef calls ~COpinionReactionManagerDef out of
//   line as retail 0x0067C570 does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DTOR_DECL
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CBlurredAttitudesDef.h"
#include "engine/COpinionReactionManagerDef.h"

extern template class std::_Rb_tree_base<std::pair<const EOpinionAttitudeType, float>, std::allocator<std::pair<const EOpinionAttitudeType, float> > >;
extern template class std::_Rb_tree<EOpinionAttitudeType, std::pair<const EOpinionAttitudeType, float>, std::_Select1st<std::pair<const EOpinionAttitudeType, float> >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<const EOpinionAttitudeType, float> > >;
extern template class std::_Rb_tree_base<std::pair<const EOpinionReactionType, bool>, std::allocator<std::pair<const EOpinionReactionType, bool> > >;
extern template class std::_Rb_tree<EOpinionReactionType, std::pair<const EOpinionReactionType, bool>, std::_Select1st<std::pair<const EOpinionReactionType, bool> >, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, bool> > >;

COpinionReactionManagerDef::COpinionReactionManagerDef()
{
    FrequencyTraits = FrequencyTraitsArray.LowHigh[0];
    FrequencyTraitsHigh = FrequencyTraitsArray.LowHigh[1];
}
