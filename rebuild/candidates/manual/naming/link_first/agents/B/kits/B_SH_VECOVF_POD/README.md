# B_SH_VECOVF_POD: 29 rows, vector growth on the shared STLport vector and five functions that leave shared stand-in names

Account B link-first kit (B6), strong copies, wave 2. Built at 6ddde2cc23. Gated at 9ac0cf0c45. Five header edits, each a declaration-only opt-in that is off by default.

**Problem.** Nineteen rows model `std::vector` or a map over it by hand, or call its growth helper under a stand-in name, so the link cannot bind the helper to its home. Five small functions are landed under names other rows share (`T::Run`, `T::Hook`) or as a free function.

**Fix.**
- **Growth callers.** 0x00547500, 0x00640560, 0x00706880, 0x00706950, 0x007577F0, 0x00759570, 0x007FF8A0, 0x0084E390, 0x00886D70, 0x00A73530, 0x00A73840 and 0x00F370C0 use the shared STLport vector (stlport/fable_containers.h). `push_back`
  then binds `_M_insert_overflow` by its own name. 0x00889010, one of the homes, becomes a protected member, as STLport declares it.
- **Wound morphs.** 0x00673760 (`__copy_ptrs`) and 0x00759190 (`_M_insert_overflow`) are explicit instantiations of the shared templates on pair<EBodyLocation, CWoundMorphs::CEntry>. 0x00674520, the operator= of the same vector, already used the right name of 0x00673760 for a differing copy (68 bytes against 60, referenced); it uses the shared vector now and its copy is equal.
- **Melee abilities.** 0x00737190 (`__uninitialized_copy`), 0x00738C20 (`__destroy_aux`) and 0x00739BC0 (`_M_insert_overflow`) are the shared templates on CDefPointer<const CMeleeCombatAbilityDef>. 0x00736640 emits copies of them that
  now equal the homes; its copy of 0x00739BC0 differed at HEAD. 0x008E6FB0 is `std::__find` over the ability's weapon classes.
- **Small functions.** 0x00437A30, 0x005819A7, 0x00643FE4, 0x00697B60 and 0x00733180 take their PDB names. 0x0062AD90, 0x0068D700 and 0x008E7040 call them by those names.

**Names.**
- CPlayerGui::FlashQuickAccessDPadIcon, CDrawQuickAccessIcons::ToggleFlash, CTCInventory::UseQuickAccessExpressionInCutscene, CGameCameraManager::SetLeftStickLookAroundVector, CTCCombat::IsInMeleeAsAttacked and
  CMeleeCombatAbilityDef::IsAbilityValid(const CThing&) const: Ego_r.pdb and FableWin.pdb. The old callee names UseQuickAccessItemInCutscene (as a CTCInventory member), SetFirstPersonLookAroundVector and CanFlourish are in no PDB.
- 0x00759570 is CVectorMap::Insert (FableWin.pdb), not Add. 0x00A73840 has the same body on CVectorMap<CCharString, C3DMeshVolume>, a class Ego_r.pdb names: push_back of a pair, then Dirty. Both one-source lines in
  descriptive_names.tsv go.
- 0x008E6FB0 takes `const EWeaponClass*`. Its one caller is a const member, and begin() of a const vector gives a const pointer.
- 0x00A73530 is push_back of that same map's vector; 0x00A6D670 already binds it so. The other template names are STLport's, on the element type of the member they serve.

**Home changes.** Strong to pick-any, bytes unchanged: 0x00737190, 0x00738C20, 0x008E6FB0 and 0x00A73840. All are now instances of shared templates. The other homes of the kit keep their kind.
Every landed row that defines one of the four names was compiled and compared with its home (`logs/DEFINERS.tsv`): 0x00736640, 0x00739BC0 and 0x008E7040 of the kit, and 0x00736590 and 0x00A6D670 outside it. All are identical.

**Header opt-ins (new, declaration only).**
- CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_FLASHDPADICON, used by 0x00437A30.
- NPlayerGui_CDrawQuickAccessIcons.h FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_TOGGLEFLASH, used by 0x00643FE4 and 0x00437A30.
- CTCCombat.h FABLE_RETAIL_CTCCOMBAT_ISINMELEEASATTACKED, used by 0x00733180.
- CWoundMorphs.h FABLE_RETAIL_CWOUNDMORPHS_ADD, used by 0x007577F0.
- engine/CGameCameraManager.h FABLE_RETAIL_CGAMECAMERAMANAGER_SETLEFTSTICKLOOKAROUND: SetLeftStickLookAroundVector (both PDBs), for 0x00697B60.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00736590.

**Left.**
- 0x00706880 and 0x00706950 keep their differing copies of 0x0042B040 and 0x0057FF92, and 0x008E7040 keeps its stand-ins of 0x0040DCE0 and 0x00429A45, all as at HEAD.
- These callers of the respelt homes keep a stand-in spelling: 0x0041E6D3, 0x007363A0, 0x007366C0, 0x008890F0 and 0x00759290.
- 0x007587A0 (`__copy_backward_ptrs` over the same wound morph pair) has the right name and is not edited; the port to the shared template did not match.
- The tests of 0x00437A30, 0x005819A7, 0x00697B60 and 0x00733180 only print PASS, as at HEAD.

**Moves.** EXPECTED_MOVES.tsv (21).

## Landing
- Queue subject: `land: 29 rows bind vector growth and five small functions by their real names on shared classes, 21 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_VECOVF_POD): twelve push_back callers move to the shared STLport vector, the wound morph and melee ability helpers become instances of the shared templates, and five functions leave shared stand-in names for their PDB names. Leaves unchanged; five new declaration-only header opt-ins, off by default. Built at 6ddde2cc23.`
