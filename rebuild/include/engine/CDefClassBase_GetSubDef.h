#ifndef FABLE_CDEFCLASSBASE_GETSUBDEF_H
#define FABLE_CDEFCLASSBASE_GETSUBDEF_H
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefPointer.h"
#if defined(FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE) && defined(_MSC_VER)
// Per-TU opt-in (chunk 1021, row 0x0066BC10 CTCSoundPlayer::GetPotentialCriteriaStrings): the same body kept out of line, as that
// TU calls the GetSubDef<CEntitySoundDef> COMDAT 0x0065F604. The visible body tells VC7.1 the callee only writes through the out
// pointer, so the caller keeps the def it reads back in a register (retail `mov edi,[esp+0Ch]` after the call, 0x0066BC38, then
// SoundIdentifier and the release through edi with no reload).
template<class T>__declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<const T>* def)const {
#else
template<class T>bool CDefClassBase::GetSubDef(CDefPointer<const T>* def)const {
#endif
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(T::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33) && defined(_MSC_VER)
// Fidelity: scaffolding, not retail. The 005cc10e CCarryableDef owner uses
// optimize("s", on). Ends with optimize("", on), restoring command-line
// settings. Do not use a row-head optimization pragma before this header.
#pragma optimize("s", on)
template<> inline __declspec(noinline)
bool CDefClassBase::GetSubDef<CCarryableDef>(CDefPointer<const CCarryableDef>* def) const {
    const CSubDefInfo* psub_def_info = GetPSubDefInfo(CCarryableDef::StatGetTypeName());
    if (psub_def_info) {
        CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
        def->SetDynamicCast(pbase);
        return true;
    }
    return false;
}
#pragma optimize("", on)
#endif
#if defined(FABLE_RETAIL_CDEFCLASSBASE_EXPRESSION_SPEED_INSTANCE_PASS26) && defined(_MSC_VER)
#include "engine/CExpressionSubDef.h"
// Fidelity: scaffolding, not retail. The 005DA240 owner uses default /O2 /Oy /W3.
// VC7.1 defers the ordinary instantiation to the end of this size-optimized TU.
// This explicit specialization uses the same lookup and ends with optimize("", on).
#pragma optimize("t", on)
template<>
inline __declspec(noinline) bool CDefClassBase::GetSubDef<CExpressionSubDef>(CDefPointer<const CExpressionSubDef>* def) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CExpressionSubDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> base(PDefManager->GetPDefFromGlobalIndex(info->DefIndex));
        def->SetDynamicCast(base);
        return true;
    }
    return false;
}
#pragma optimize("", on)
#endif // FABLE_RETAIL_CDEFCLASSBASE_EXPRESSION_SPEED_INSTANCE_PASS26
#if defined(FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSPECIALEFFECTSDEF_SPEED_BODY) && defined(_MSC_VER)
#include "engine/CSpecialEffectsDef.h"
// Opt-in (row 0x008DA0F0), the CSpecialEffectsDef twin of the block above. Fidelity: scaffolding, not retail. The home 0x00669580 has the
// command-line mode /O2 /Oy; the file of the row ends in size mode for its copy of GetTC<CTCTrapBase> 0x007BEA08.
#pragma optimize("t", on)
template<>
inline __declspec(noinline) bool CDefClassBase::GetSubDef<CSpecialEffectsDef>(CDefPointer<const CSpecialEffectsDef>* def) const
{
    const CSubDefInfo* psub_def_info = GetPSubDefInfo(CSpecialEffectsDef::StatGetTypeName());
    if (psub_def_info) {
        CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
        def->SetDynamicCast(pbase);
        return true;
    }
    return false;
}
#pragma optimize("", on)
#endif // FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSPECIALEFFECTSDEF_SPEED_BODY
#ifdef FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
// Fidelity scaffolding: specialize the genuine template body in its size/frame-pointer owner scope.
#include "engine/CCreatureDef.h"
#pragma optimize("y",off)
#pragma optimize("s",on)
template<> inline __declspec(noinline)
bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CCreatureDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#pragma optimize("",on)
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
// Opt-in (kit C_GETSUBDEF_1): the _CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26 block above without its noinline, for the callers of
// ??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z 0x00485815 (162 bytes), which VC7.1 keeps out of line
// without the keyword. Fidelity: scaffolding, not retail (the size mode of the home, set where the body stands). The body is the template
// body above with T = CCreatureDef, token for token. Ends with optimize("", on): no optimize pragma above this include. A TU takes one of
// the two blocks, never both. FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY and _CDEFCLASSBASE_RELEASE_SIZE_BODY (engine/CDefPointer.h)
// give the inlined handle functions their homes' bodies.
#ifdef FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#error FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY and FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26 specialize the same GetSubDef
#endif
#include "engine/CCreatureDef.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> inline
bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CCreatureDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CVILLAGEDEF_SIZE_BODY
// Opt-in (kit C_GETSUBDEF_1): the CVillageDef twin of the CCreatureDef block above, same device, same conditions and same ordering rule, for the callers of
// ??$GetSubDef@VCVillageDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCVillageDef@@@@@Z 0x0065F440 (162 bytes), which VC7.1 keeps out of line without a
// keyword. Fidelity: scaffolding, not retail (the size mode of the home, set where the body stands). The body is the template body above with
// T = CVillageDef, token for token. Ends with optimize("", on): no optimize pragma above this include.
#include "engine/CVillageDef.h"
inline CCharString FABLE_FASTCALL CVillageDef::StatGetTypeName() { return CCharString("CVillageDef", -1); }   // FableWin.pdb ?StatGetTypeName@CVillageDef@@SI?AVCCharString@@XZ (inline)
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> inline
bool CDefClassBase::GetSubDef<CVillageDef>(CDefPointer<const CVillageDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CVillageDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29
#include "engine/CCrateStackDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CCrateStackDef>(CDefPointer<const CCrateStackDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CCrateStackDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif

#ifdef FABLE_RETAIL_SHOT_ONHIT_PASS29
// Inline-budget: native GetSubDef is called at this site. Its separately linked 162-byte body uses frame-pointer size optimization.
#include "engine/CThingMultiArrowShotDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CThingMultiArrowShotDef>(CDefPointer<const CThingMultiArrowShotDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CThingMultiArrowShotDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif

#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY
// Opt-in (NF357 2026-11-24; T3 nf340 0x0042B1A6). Fidelity: scaffolding, not retail: it is for link determinism and makes no claim about
// retail's text. The per-type size-body device of engine/CDefinitionManager.h (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_<T>_SIZE_BODY,
// NF349's GETDEF_<T>_SIZE_BODY) for a TU that takes the template body above; the same macro selects the CDefinitionManager.h twin in a
// FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY TU (a TU takes one body or the other, never both). A /O2 TU emits its own pick-any copy of
// ??$GetSubDef@VCWeaponDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCWeaponDef@@@@@Z (182 B), while retail's linker kept the copy of the owner
// row 0x0042B1A6 (162 B), which was built in a frame-pointer size TU and sets these same two pragmas itself
// (rebuild/src/compiled/00/42/CDefClassBase_GetSubDefCWeaponDef_0042b1a6.cpp: optimize("y", off) / optimize("s", on); no CompilerFlags entry,
// so /O2 /Oy /W3). VC7.1 takes a template instance's optimize mode at the end of the TU; an `inline` explicit specialization takes it
// here. The body is the template body above with T = CWeaponDef, token for token. The pair ends with optimize("", on), which restores the
// command-line default (VC7.1 has no push / pop for optimize), so this is valid only in a TU with no optimize pragma above this include.
// Like any explicit specialization it must precede the TU's first use of GetSubDef<T> (VC7.1 C2908).
#include "engine/CWeaponDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CWeaponDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
// Opt-in (NF357 2026-11-24; T3 nf340 0x0042B0A2): the CAppearanceDef twin of the block above, same device, same conditions and same ordering
// rule. Fidelity: scaffolding, not retail. Owner row 0x0042B0A2 (162 B; rebuild/src/compiled/00/42/CDefClassBase_GetSubDefCAppearanceDef_0042b0a2.cpp:
// optimize("y", off) / optimize("s", on); no CompilerFlags entry). The body is the template body above with T = CAppearanceDef, token for token.
#include "engine/CAppearanceDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CAppearanceDef>(CDefPointer<const CAppearanceDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CAppearanceDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
// Opt-in (NF357 2026-11-24; T3 nf340 0x0065F604): the CEntitySoundDef twin of the block above, same device, same conditions and same ordering
// rule. Fidelity: scaffolding, not retail. Owner row 0x0065F604 (162 B; rebuild/src/compiled/00/65/CDefClassBase_GetSubDefCEntitySoundDef_0065f604.cpp:
// optimize("y", off) / optimize("s", on); no CompilerFlags entry). The body is the template body above with T = CEntitySoundDef, token for token.
#include "engine/CEntitySoundDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CEntitySoundDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCONTEXTSENSITIVEITEMDEF_SIZE_BODY
// The WallMount creature-action TU needs this visible body to keep the returned
// def live across its two temporary releases. The call targets the
// size-optimized 162-byte retail body at 0x005933C8. The scoped compiler options
// reproduce that copy while preserving the caller's default options.
// Inline-budget: the call at 00848350 stays out of line in the original action.
#include "engine/CContextSensitiveItemDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CContextSensitiveItemDef>(CDefPointer<const CContextSensitiveItemDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CContextSensitiveItemDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
// Opt-in (PLAN3 N2 S2_SIZE2, 2026-12-15): the CStockItemDef twin of the NF357 CWeaponDef block above, same device, same conditions and
// same ordering rule; the same macro selects the engine/CDefinitionManager.h twin in a FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY TU.
// Fidelity: scaffolding, not retail. Owner row 0x0059350C (162 B; rebuild/src/compiled/00/59/CDefClassBase_GetSubDefCStockItemDef_0059350c.cpp:
// optimize("y", off) / optimize("s", on); no CompilerFlags entry). The body is the template body above with T = CStockItemDef, token for token.
#include "engine/CStockItemDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CStockItemDef>(CDefPointer<const CStockItemDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CStockItemDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY
// Opt-in (PLAN3 N2 S2_K002, 2026-12-15): the CAugmentationDef twin of the NF357 CWeaponDef block above, same device, same conditions and same
// ordering rule; the same macro selects the engine/CDefinitionManager.h twin (S2_SIZE2) in a FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY TU. Fidelity: scaffolding, not retail. Owner row 0x0042B248 (162 B; rebuild/src/compiled/00/42/CDefClassBase_GetSubDefCAugmentationDef_0042b248.cpp:
// optimize("y", off) / optimize("s", on); no CompilerFlags entry). The body is the template body above with T = CAugmentationDef, token for token.
#include "engine/CAugmentationDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CAugmentationDef>(CDefPointer<const CAugmentationDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CAugmentationDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY
// Opt-in (PLAN3 N2 S2_K002, 2026-12-15): the CHeroTitleDef twin of the NF357 CWeaponDef block above, same device, same conditions and same
// ordering rule; needs FABLE_RETAIL_CHEROTITLEDEF_TYPENAME (the inline StatGetTypeName). Fidelity: scaffolding, not retail. Owner row 0x005B1E5A (162 B; rebuild/src/compiled/00/5b/CDefClassBase_GetSubDefCHeroTitleDef_005b1e5a.cpp:
// optimize("s", on) only; the "y" off pair here gives the same COMDAT, measured; no CompilerFlags entry). The body is the template body above with T = CHeroTitleDef, token for token.
#include "engine/CHeroTitleDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CHeroTitleDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTRAPDEF_SIZE_BODY
// Opt-in (ED2, 2026-12-23): the CTrapDef twin of the NF357 CWeaponDef block above, same device, same conditions and same ordering rule;
// needs FABLE_RETAIL_CTRAPDEF_STATGETTYPENAME (the inline StatGetTypeName). Fidelity: scaffolding, not retail. Home 0x00788E53 (162 B;
// optimize("y", off) / optimize("s", on)). The body is the template body above with T = CTrapDef, token for token.
#include "engine/CTrapDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CTrapDef>(CDefPointer<const CTrapDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CTrapDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY
// Opt-in (ED2, 2026-12-23, row 0x00772250): the CDEFCLASSBASE_RELEASE_SIZE_BODY device of engine/CDefPointer.h for T = const CInventoryItemDef
// (kept here: only a TU that names GetSubDef<CInventoryItemDef> needs it). Fidelity: scaffolding, not retail. The homes 0x004D69BC / 0x004D998F
// are size-mode copies. Same conditions: no optimize pragma before this include, before the TU's first use.
class CInventoryItemDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> FABLE_DEFPTR_INLINE void CDefPointer<const CInventoryItemDef>::Release()
{
#ifdef FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE   // the same two texts as the template's own Release (row 0x005D94B0)
    if (Object) {
        Object->Release();
        Object = 0;
    }
#else
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
#endif
}
template<> FABLE_DEFPTR_INLINE CDefPointer<const CInventoryItemDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY
// Opt-in (ED2, 2026-12-23): the CInventoryItemDef twin of the NF357 CWeaponDef block above, same device, same conditions and same ordering rule;
// needs FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE (the inline StatGetTypeName). Fidelity: scaffolding, not retail. Home 0x005BADE1 (162 B;
// optimize("s", on)). The body is the template body above with T = CInventoryItemDef, token for token.
#include "engine/CInventoryItemDef.h"
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>* def)const {
 const CSubDefInfo* psub_def_info=GetPSubDefInfo(CInventoryItemDef::StatGetTypeName());
 if(psub_def_info){
  CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
  def->SetDynamicCast(pbase);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#endif
