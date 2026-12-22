# SR8: CDefClassBase::GetSubDef<T> and CDefinitionManager::GetDef<T> (26 homes, 56 caller lines from 53 callers, plus 00669580 with none)

Files: PROPOSALS.tsv (26, checker OK), ROUTES.tsv (56 caller lines, 14 home lines, 1 line for 00669580), KITS.tsv (rows edited per kit_group), NAME_FIXES.tsv, HOMEEQ.txt (home copy against each caller copy), RECHECK.tsv, recipes/ (sources + headers.patch).

## Result
- Names: 26 PROVEN (25 pdb, 1 std). 15 GetSubDef<T> selves stay; 9 GetDef stand-ins get PDB spellings (0079bd80 already has its own); 00738810 is STLport `__find` over CDefPointer<const CMeleeCombatAbilityDef>.
- 56 caller lines (53 distinct callers): OPTIN 37, HEADER 17, OWNER 2; TRIED_OK 54, TRIED_DIFF 2. 14 home lines: SELF 11, HEADER 3; TRIED_OK 14. 00669580 has no caller line in the route rows (CLOSED, UNTRIED: its 32 wrong binders are other rows).
- Strong homes: 0042b248, 0065f604, 007be7ea and the GetDef homes 00737f80 00737ff0 00749ac0 0078b230 007cd760 0083cfa0 008abf80 008abff0 00cde280, plus 00738810. Pick-any: every other GetSubDef home and 0079bd80.
- B6's open points: the three homes above are strong; the 006cf480 late store goes away when `CDefPointer<const CWifeDef> def;` is declared before the HasBaseDef test.

## Recipes that generalise (all names below are FABLE_RETAIL_ opt-ins)
1. GetSubDef<T> caller: shared classes + CDEFCLASSBASE_GETSUBDEF_BODY. Speed-mode rows add CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY (else NEQ copies of 00485033 / 0048550c). Size-mode rows leave it out.
   T with a size-mode home also needs CDEFCLASSBASE_GETSUBDEF_<T>_SIZE_BODY in speed-mode rows: CEntitySoundDef, CAugmentationDef, CThingMultiArrowShotDef, CHeroDef, CAbilityDef (last three are new, headers.patch).
   CBonusItemDef callers also need the new CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY (home 00592ee3).
2. GetDef<T> caller: CDEFSTRINGTABLE, CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY (long) or _GETDEF_NAME_BODY + _GETDEF_NAME_ORIGINAL_PASS26 (name), CDEFPOINTER_SETDYNAMICCAST_REREAD, CGAMEDEFINITIONMANAGER
   (without the last one CGameDefinitionManager hides GetDef). Home: `template bool CDefinitionManager::GetDef<T>(...) const;` with the same opt-ins.
3. Strong GetSubDef home to pick-any (rule 3): `optimize("y", off)`, `optimize("s", on)`, GETSUBDEF_BODY, the shared T header, the member reached through an address helper.
4. `dec [p+4]` scheduled one slot early around a def release: CDEFPOINTER_RELEASE_POINTEE (0083cc10).
5. A handle that retail keeps in a register but ours reloads: a callee lets its address escape. Make the callee's body visible: __find / remove_copy noinline bodies (007366c0), the preceding SetCombatType in one unit (007363a0).
6. A by-value accessor in the PDB (CTCAIScratchpad::GetWanderCentrePoint) is not the same as reading the member: retail copies it to a temporary (0092c070).
7. GetTC<T>(&x) leaves a NEQ copy when GetTC<T> has a size-mode home (005cc447); GetTC(TCI_x, &x) does not.
8. edi / ebp swap around an expanded CIntelligentPointer copy: SHOP_POINTER_COPY_LOCAL (006a2540).

## pa.sh results
- The GetSubDef<T> / GetDef<T> copy of every edited home is IDENTICAL to the copy in every ported caller object (HOMEEQ.txt; 0065f604: 8 of 8 callers, 007be7ea: 2 of 2, 0042b248: 7 of 7).
- Whole-object pa.sh: 007be7ea against both callers: 14 shared, 0 differ. 0065f604 and 0042b248 against speed-mode callers: 14 shared, 6 and 3 differ; all are out-of-line copies of force-inlined CDefPointer
  helpers (size mode in the home, speed mode in the caller) that no code in either object calls (relocations checked on 0065f604, 007be7ea and 0066b040), and the grader lists none as NEQ.

## Rulings or claims needed
- The nine GetDef homes turn from strong to pick-any by explicit instantiation of the shared GetDef template. Landed precedent: 006a3060, 0079bd80. RULE 3 IN FULL exempts only STLport templates by name, so confirm it.
  The address-helper form also grades RELOCATION_MATCH (tried on 00749ac0: e/00749ac0_v1.cpp).
- 007363a0: Option S unit with 007355f0 (SetCombatType) as owner. The function matches only there. recheck.py calls 007363a0 BAD because two NEQ copies are new for 007363a0
  (`??_GCCombatAbilityData`, `_Rb_tree::_M_insert` 00739670); the landed 007355f0 object already emits both, and four more that the unit removes. Is that acceptable for a thin row?
- Outside the lanes, need a claim: 007355f0; 00738720 and 00738c20 (respell to std templates with 007366c0); 0073acc0, 00857f30, 007504e0, 00835560, 00739bc0 (selves differ from the PDB / std spelling the callers bind);
  006594bb and 0066b1d0 (other binders of 0065f604); 31 more wrong binders of 00669580 (listed in ROUTES.tsv).
- A holds 00766050, 007660c0, 00ec2240. The sources are ready in recipes/, but they cannot land before A releases the rows.
- 0042b248 group: 0041e6d3 can land only with the home; the two A-held rows keep wrong spellings until then (they are strong locals under other spellings, so they do not clash with the pick-any home).
- 007504e0 SetPushableByHero is a style name (descriptive line needed). CDefPointer's operator== opt-in follows FableWin.pdb.

## headers.patch
38 files, additions only, all guarded: 9 new headers (CTCCarriedActionUse{Read,Potion,Fish,Show,Ability}, CTCSmokeGenerator, CCreatureAction_DragonLandFireball, CCreatureAction_BriarRoseInvulnerableTeleport,
NCreatureMode_CModeBriarRoseTeleportIntangible). Apply with `patch -p1` inside rebuild/include. Not checked against other rows: run the dependent-row recheck in the kit.
