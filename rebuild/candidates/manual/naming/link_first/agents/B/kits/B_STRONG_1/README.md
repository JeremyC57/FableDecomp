# B_STRONG_1: eight callers of five STLport `__destroy_aux` rows drop their own copy or alias and use the shared `std::__destroy_aux` template

Account B link-first kit (B5, strong-copy rows, group 2: wrong binding). First B_STRONG kit, sent small so that A can check the form. Built with
`respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_1.tsv`, `logs/edits.patch`). Built at 282dde0004. Gated at 2fe598928d.

**Problem.** Five landed `std::__destroy_aux<T*>` rows carry the right STLport spelling (`??$__destroy_aux@...@std@@YIX...`), but eight callers reach them under
another name. Five scalar deleting destructors define a plain, strong function `std::__destroy_aux(T*, T*, const __false_type&)` above the caller
(`?__destroy_aux@std@@YIX...`, no template arguments). 0x00820E20 defines its own `_Destroy<__false_type>` in a private namespace, and 0x004A6AB0 and
0x004AE8A0 only declare a made-up `DestroyFactionRange`. A link keeps those copies (or leaves that name unresolved) and never reaches the rows.

**Fix.** Each caller includes stlport/fable_containers.h (directly or through its engine header) and calls the shared template. Two existing opt-ins, no header edit:
- FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL: `__declspec(noinline) __fastcall`, body visible. VC7.1 then homes the empty tag temporary on a live argument
  slot, as retail does. The old row notes said a template stand-in is always inlined; this form is not.
- FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL: declaration only, for a caller that emits no copy at HEAD either (0x004A6AB0, 0x004AE8A0).

**Rows (8 callers; no self changes; the five homes are not edited; one more home, 0x006B5B00, is ported, see Home changes).**

| Caller | Leaf | Home | How |
|---|---|---|---|
| 0x0051C8E0 | ??_GCRegionConnectionGraph | 0x00519050 | stand-in removed, NOINLINE_FASTCALL. The local CRegionConnectionGraph stays from HEAD: no shared header defines it |
| 0x006B6F10 | ??_GCEnvironmentThemeSetDay@NEnvironmentInternal | 0x006B67A0 | stand-in and local classes removed; engine/CEnvironmentThemeResourcePallette.h with the home row's define set |
| 0x0076B4F0 | ??_G vector<AttackParticleAndEndPoints> | 0x0076A2A0 | stand-in, local std model and local element removed; engine/AttackParticleAndEndPoints.h + stlport/fable_containers.h |
| 0x004AE4D0 | ??_GCFactionManager | 0x004AD9E0 | stand-in and local class removed; engine/CFactionManager.h |
| 0x004A6AB0 | ??1CWorld | 0x004AD9E0 | `DestroyFactionRange` declaration -> `std::__destroy_aux(first, last, std::__false_type())`, FASTCALL_DECL; the local pair becomes `std::pair<unsigned long, CCountedPointer<CFaction> >`. Its other HEAD models are untouched |
| 0x004AE8A0 | ??_ECWorld@@W3AEPAXI@Z (this-adjusting thunk) | 0x004AD9E0 | the same edit as 0x004A6AB0. Its object also emits `??1CWorld`; comdat_cmp of that copy against 0x004A6AB0's: IDENTICAL at HEAD, DIFFERENT if only one is edited, IDENTICAL with both (`logs/PA.txt`), so the two move together |
| 0x00827470 | ??_GCCachedVolumes | 0x00825AE0 | stand-in and local class removed; engine/CCachedVolumes.h |
| 0x00820E20 | CMap::Destroy (retail ~CMap body) | 0x00825AE0 | local `_Destroy` template, tag, counted pointer and entry -> `std::__destroy_aux` on `std::pair<long, CCountedPointer<CContainmentVolume> >`, NOINLINE_FASTCALL; `// Leaf:` now has the full decorated name. Its other HEAD models are untouched |

**Proof that the leaves are unchanged.** Every caller grades RELOCATION_MATCH at HEAD and in the kit, and the build proves each against its HEAD object
(RENAME.tsv / LEAFEQ.tsv; gate steps 4, 7c, 7d). The only relocation that changes is the callee's name, at the same retail address.
comdat_cmp of the pick-any COMDATs shared with the home row's HEAD object: all IDENTICAL for the six callers that emit a copy (`logs/PA.txt`). 0x004A6AB0 and 0x004AE8A0 emit none.
pk_all NEQ copies: 0x006B6F10 and 0x0076B4F0 go from 1 to 0 (their strong stand-ins were not the retail bytes); 0x004A6AB0, 0x004AE8A0 and 0x00820E20 keep exactly the ones they
have at HEAD (`??1CCountedPointer<CMeshDataBank>` and the `??_GCCharString` reading; the namespace-local `??1CCharString`), the others have none.

**Names.** `__destroy_aux` is in no PDB name set (grep -F of the five full spellings in egor / fablewin / egod_carved: 0 / 0 / 0; the PDB builds use Dinkumware). The five
selves were landed before with this spelling and the kit respells none, so there is no DESCRIPTIVE line and the tracker reads them agree_std. Element types: Ego_r layouts
(CRegionConnectionGraph::GraphNodes, CEnvironmentThemeSetDay::Themes, CFactionManager::Factions, CCachedVolumes::NavigationContainmentVolumes) and the PDB
`vector<T>::_Destroy` instances for CBlendedEnvironmentTheme and AttackParticleAndEndPoints. 0x004AD9E0, 0x00519050 and 0x00825AE0 are byte twins; the bodies do not
separate them, their callers' member types do.

**Link items cleared (group 2 wrong binding).** 0x00519050, 0x006B67A0, 0x0076A2A0, 0x004AD9E0, 0x00825AE0: every known binder of each address now uses the row's own
spelling, and no landed object defines or references any of the seven dropped spellings (the build's definer / referencer census over all landed objects).

**Outside the lanes.** 0x006B5B00 is claimed too. 0x004A6AB0 and 0x00820E20 (binders of 0x004AD9E0 / 0x00825AE0) are claimed for this kit in COORDINATION_CLAIMS.tsv. 0x004AE8A0 (third binder of
0x004AD9E0, found by the build's definer census) is claimed there too. The binder index missed it
because the census cache lists only the leaf's own relocations, and this row reaches 0x004AD9E0 from a non-leaf COMDAT of its object (its `??1CWorld` copy). 0x007677E0 also binds 0x0076A2A0; it is
held by A and is not edited. At the build commit it already binds the row's own spelling, so 0x0076A2A0's status after this kit is agree_std (tracker run on the
kit tree), unless A's pending edit changes that spelling.

**Left out: 0x00889CB0** (vector<CBlendedEnvironmentTheme>::reserve). It binds 0x006B67A0 under the right spelling but defines its own strong copy of it (an explicit specialisation, COMDAT
NODUPLICATES, bytes different from the home), so a link that holds both objects still has that duplicate. The proven port needs a new opt-in in stlport/fable_containers.h, which would make this
form-check kit a wide header kit. It follows in a later B_STRONG kit. That conflict exists at HEAD between 0x00889CB0 and the home 0x006B67A0. 0x006B6F10 now emits the spelling too (pick-any, identical to the home), so it joins the home's side of the same duplicate until
0x00889CB0 is ported.

**Home changes (1): 0x006B5B00 `??1CIDrawEnvironmentTextureSet@@QAE@XZ`, strong -> pick-any.** The re-ported 0x006B6F10 emits this destructor from the shared headers, as 25 landed rows
already do, while the home defined it strongly on a row-local class. The home now uses the existing engine/CIDrawEnvironmentTextureSet.h and emits the implicit destructor. Owner decision
2026-12-19 (compiler-generated destructors land in their implicit form), all four conditions, also cited in the row:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list `~CIDrawEnvironmentTextureSet` as compiler-generated (compgen=1).
2. Retail bytes: 0x006B5B00 stores no vftable; it is two null-tested frees.
3. Match: RELOCATION_MATCH, 36 bytes, leaf COMDAT equal to HEAD's. All 25 landed copies and 0x006B6F10's are comdat_cmp IDENTICAL to the new home (`logs/PA.txt`).
4. Name: `??1CIDrawEnvironmentTextureSet@@QAE@XZ` is in the FableWin.pdb name set. The class has no virtual function, so there is no vftable to check.
The harness `DestroyTextureSets_006b5b00` (`delete[] p`) is scaffolding, not retail; it reaches the destructor through `eh vector destructor iterator`, as retail's 0x006B6390 does. An explicit
`p->~T()` harness does not match (19 of 36 bytes: the member destructors stay calls). The row's self is unchanged, so there is no tracker move. **Gate runs.** Two. The first (8 rows, at ff2348d12c) stopped at step 6b on 0x006B6F10's new pick-any copy against the strong 0x006B5B00; the home change above is the fix.

**Headers.** None. **Tests.** Unchanged. The tests of 0x004A6AB0 and 0x00820E20 carry their own mirror of the function with the old helper names; they are self-contained programs and do not
bind the rows.

**Moves.** EXPECTED_MOVES.tsv (5): each home split_unknown -> agree_std.

**Left.** 0 lines.

## Landing
- Queue subject: `land: eight callers of five std::__destroy_aux rows use the shared STLport template instead of their own copy or alias; ~CIDrawEnvironmentTextureSet 0x006B5B00 in its implicit form, 9 rows, 5 tracker moves`
- Body: `Link-first group 2 (account B, B5, first B_STRONG kit): the scalar deleting destructors 0x0051C8E0, 0x006B6F10, 0x0076B4F0, 0x004AE4D0 and 0x00827470 defined a strong same-file stand-in for __destroy_aux, 0x00820E20 a private _Destroy template and 0x004A6AB0 and 0x004AE8A0 a made-up declaration. All now call std::__destroy_aux from fable_containers.h through existing opt-ins, so 0x00519050, 0x006B67A0, 0x0076A2A0, 0x004AD9E0 and 0x00825AE0 are bound by their own spelling. Leaves unchanged (RELOCATION_MATCH), emitted copies identical to the homes, no header edit. 0x006B5B00 ~CIDrawEnvironmentTextureSet becomes the implicit pick-any destructor (owner decision 2026-12-19, PDB compgen=1), identical to the 25 copies landed rows emit. Built at 282dde0004.`
