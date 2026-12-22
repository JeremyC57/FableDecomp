# SR3: GetTestQuestsToDisplay, uninitialized_copy / fill_n stand-ins, four vector families
24 rows, 31 (address, caller) lines, 18 callers. All grades are trials in this folder's own tree; no gate was run.

## Counts
- PROPOSALS: PROVEN 2 (0061a8a0, 00624a30), DESCRIPTIVE 22 (STLport spellings, element type from both PDB type records), OPEN 0.
- ROUTES: see "Recheck" below. No line is OPEN.

## Recheck (recheck.py SR3, all 46 recipes)
- Recipes: 42 OK, 4 BAD. ROUTES lines: 27 TRIED_OK, 4 TRIED_DIFF (all four are caller 0052c300).
- The BAD recipes are 0052b640, 0052bca0, 0052bff0, 0052c300. Their function bytes match. The one flagged copy is a 19-byte, unreferenced
  `??4?$CArray@E@@QAEAAV0@ABV0@@Z`, compared with 005295b0 only because landed 0052bca0 binds that spelling there; the self of 005295b0 is
  vector<uchar>::operator=. With that one binder line removed (x2/ tree) all four have 0 NEQ. A force-inlined CArray assignment did not help.

## Recipes that generalise
- Home helper: explicit instantiation of the std:: template with the real T from `stlport/fable_containers.h`; add `// Flags: /Gr` for __fastcall helpers.
- `vector<T>::_M_insert_overflow` row: explicit instantiation plus FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, and the destroy_aux NOINLINE_FASTCALL
  opt-in where retail calls it. Access IAE. Size-mode TUs (005c2xxx) use optimize("s").
- Iterators: `_M_insert_overflow` and `_M_fill_insert` pass T*, so <T*,T*>; operator= and the copy constructor give <const T*,T*>.
- CProng needs FABLE_RETAIL_C3DVECTOR_PACKED (Prong at +1; the "+4" comment in CDefendingCombatantInfo.h is wrong).
- A missing FABLE_RETAIL_DEF_CLASS_BASE hits `#error`, and cl then hangs under wine: run tools/pre.sh first.
- 006ec380 needs the `if (false) {} else for (...)` loop form (GOTCHAS 725).

## Kit groups (a key lands together)
TESTQUEST, PRONG, ENTSCRIPTINFO, ACTIVITY, CATEGORY, BODYPARTMESH, ACTIVESCRIPT. Clean first kits: ACTIVITY, BODYPARTMESH.
recipes/ also holds the home rows and the other binders tried: 004adf40 004a0d90 006f42a0 006eff60 006f14a0 0052bff0 00569550 005c2d32 0086e5c0 00cbd5d0.

## Untried binders (respelling only, not compiled)
0052c580, 0052c4b0, 005236f0 (bind 0052bd70); 00562ff0 (binds 00567350); 006f3c20, 006f20a0 (bind 006f14a0); 00cbdfd0, 00cbe010 (bind 00cbdef0).
The binders of the other NAME_FIXES addresses were not surveyed.

## Rulings needed
- R1: 0061a8a0 from strong to pick-any (guarded noinline header body plus address helper), same kit as its five callers.
- R2: 006eff60, implicit CProng copy constructor, from strong to pick-any; any TU that copies a CProng emits it.
- R3: 005c2086 from ??0CCategory@@QAE@ABU0@@Z to ??0CCategory@NInventory@@QAE@ABV01@@Z (both PDBs). The brief forbids constructor class renames.
- R4: guarded opt-in that makes CEntityScriptBindingBase::CreateActiveEntityScript public for 00cb8960; neither PDB records the access.

## Notes
- CTestQuestNameCompare's std::binary_function base is a guarded, add-only opt-in in headers.patch; landed users are unaffected.
- 0061ad60 emits two pick-any copies that differ (00484ff9, 0048548b); its landed source emits them too.
- Held by A: 00623700, 00674ce0. 005b3275 is SR1's.
- Slip 1: a trial file was written into wt_coord by mistake (untracked, about a minute), then moved out; `git status` there is clean.
- Slip 2: one trial hung cl and held a shared compile slot for some minutes; only my own processes were stopped.
