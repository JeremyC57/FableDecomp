# CTCCOMBAT_1

## Names
- 007380d0 / 007381f0 / 007382b0 / 00738370: CDefClassBase::GetSubDef<CCombatAbilityBlock{Unarmed,LightWeapon,HeavyWeapon,ProjectileWeapon}AttackDef>. Names unchanged; each body holds its own class-name literal.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 007355f0: nothing in SetCombatType changes. (1) `inline` on its nine GetSubDef<...> bodies and on _Rb_tree::insert_equal: strong copies -> pick-any. (2) Its own _M_insert body goes; FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY gives the shared one, equal to home 00739670 (the landed copy differs). fable_map.h is included under auto_inline(off)
- 007380d0: strong -> pick-any: shared body of engine/CDefClassBase_GetSubDef.h + address-of helper, as landed 006f0f60
- 007381f0: as 007380d0
- 007382b0: as 007380d0
- 00738370: as 007380d0

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none (opt-ins _STATGETTYPENAME of the four classes are at HEAD).

## Settled, do not decide again
- The strong copies in landed 007355f0 and their homes: 007380d0 007381f0 007382b0 00738370 (strong homes, edited here); 00738430 007384f0 007385b0 006f0f60 006696b0 (GetSubDef homes, already pick-any, no edit); _M_insert 00739670 and insert_equal 00739b00 (already pick-any, no edit).
- Do not replace the nine row bodies by the shared GetSubDef: SetCombatType then grades 2687 v 2525 bytes, because the shared body passes the out pointer on. Taking insert_equal from the header as well fails the same way.
- Its ??_GCCombatAbilityData copy (31 v 29 bytes) and ~CDefPointer<CDefClassBase> / Release (27 v 24) are landed debt, unchanged.

STATUS: READY (007355f0 and the four homes RELOCATION_MATCH in single trials, the GetSubDef and _M_insert copies equal to retail; comdat_cmp of 00734320 and 00739030 / 140 / 250 / 360, gate and behaviour tests not run). Land BEFORE CTCCOMBAT_2.
