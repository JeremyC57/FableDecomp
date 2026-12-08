# 0x007EDA90 CTCCarriedActionUseFood::OnActionUse -- B12B run 17

## What made it match (symptom -> source form)
- hand205's local-model draft (233v239, NOT_PORTABLE) -> FableWin's statement order on the shared headers (CThing GetTC,
  GetParentThing().PeekBaseDef().GetSubDef, CTCHeroStats SERIALISE + APPLYBONUSITEMEFFECTS gates, CTCSoundPlayer temporary string):
  DIFFER 243v239 (the def pointer reloaded after Kill, load/dec/store release, CDefPointer zero-init scheduled early).
- Retail keeps the def pointer in esi across Kill and releases it in place: the pointer does not escape -> the visible noinline
  GetSubDef<T> body (engine/CDefClassBase_GetSubDef.h + FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, GOTCHAS agentNF25b), which needs
  the new CBonusItemDef StatGetTypeName opt-in: RELOCATION_MATCH. The release opt-ins (RELEASE_POINTEE, SELFDELETING) were inert.

## Lessons applied
- Retail holding a CDefPointer's Object in a callee-saved register across an opaque call = a visible GetSubDef body (no escape).
- Old landed siblings (potion, fish, show) use hand stand-in GetSubDef bodies; the shared header replaces them.

## Self-check
- vt.py PASS (mirror test; a copy that returns early without hero stats FAILs). vland strict: RELOCATION_MATCH PASS, no WARN.
- Pick-any (pickany_vs_retail.py): EQ GetSubDef<CBonusItemDef> 0x007E1D30 (182, called by the leaf), LowerBound 0x0040F020 (60),
  bitset::test 0x00410DE0 (63), HasTC 0x004118C0 (58). No NEQ. The other header COMDATs have no binding.

## For the coordinator
- The owner row 0x007E1D30 (CDefClassBase_GetSubDefCBonusItemDef_007e1d30.cpp) is a strong `template<>` specialization over a local
  CBonusItemDef model. This row's pick-any GetSubDef<CBonusItemDef> copy is EQ to it, but GOTCHAS nf135: a pick-any instance beside a
  strong explicit specialization is LNK2005 in object mode -> re-author 0x007E1D30 on the shared body (nf86 / nf88 helper) before or with
  this landing.
- Grades this run: 5 (count_grades.py).
