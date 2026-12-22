# GETDEF_CEXPRESSIONDEF (home 00593666; callers 008954a0, 009041a0; second home 0084b010)

## Names
- 00593666 CDefinitionManager::GetDef<CExpressionDef>(const CCharString&, CDefPointer<const CExpressionDef>*) const: self right; FableWin.pdb 01DFC4F0; landed binders 00582a16, 006ac390, 00713510, 007ef070 use it (read).
- 0084b010 NEntityEvents::CEventExpressionPerformedTo constructor: self wrong today (void*, CIVCountedPointer). Right form in rows.tsv; landed 00846dd0 and 00847470 bind it so (read).

## Rows to edit (one kit)
- 00593666: recipes_draft/ (NEVER COMPILED). Today a thin row over 009041a0's unit and strong; must become pick-any because 008954a0, 00582a16, 006ac390 hold pick-any copies (all IDENTICAL, compared). The draft stands alone: header size-body opt-in + file-local address helper, as landed 0074f7d0.
- 0084b010: recipes_draft/ (NEVER COMPILED). New self, strong -> pick-any: header opt-in CEVENTEXPRESSIONPERFORMEDTO_CTOR_BODY, whose own header note asks for this. A constructor has no address, so a file-local helper builds one object.
- 009041a0: recipes_draft/ (NEVER COMPILED). The graded recipe defines the constructor itself, STRONG, as does HEAD. The draft removes that definition and switches the header body on.
- 008954a0: recipes/008954a0.cpp (graded, unchanged).

## Settled, do not decide again
- Binders 00846dd0, 00847470 only reference 0084b010 under the right name: nothing.
- 0057a502 ??_GCEventBase copies: home is pick-any, self right. Comdat_cmp the unreferenced copies in 008954a0 (homes 00668b60, 004d6915, 0057a502, 004118c0, 0040f020 have no object on disk).
- Declaring the constructor only (no body) is known to break 008954a0: 286 v 274 bytes (header note).

## If a draft fails
- 009041a0 with the header body: the difference is __declspec(noinline) inline in place of a plain definition. If the bytes move, hand back; do not keep the strong constructor beside a pick-any home.
- 0084b010: if the body differs, compare the CDefPointer opt-ins with those of recipes/008954a0.cpp first; its copy of the constructor is the reference.

STATUS: READY TO TRY (compile 0084b010, 009041a0, 00593666; compare the constructor in 008954a0 and 009041a0 with 0084b010)
