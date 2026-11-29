# Landing nf495 b3 (2026-11-29): the access-only unit wave, 15 rows in 5 units

Self + binders as units (`pending/2026-11-29_nf490_handback/ACCESS_TRIAGE.tsv`, "a table binder uses the old spelling"):

| Unit | Self access change |
|---|---|
| 00404970 | GetFontNameAndScale QBE -> ABE |
| 005559d0 | HideList QAE -> IAE |
| 00556810 | UpdateUndefinedWarning QAE -> IAE |
| 00557a10 | UpdateKeyText QAE -> AAE |
| 00830360 | ConstructFromParams QAE -> IAE |

- The rows were built with access_fix490 `--dry` (not unit_fix.py).
- 0x00405020's inline GetFontNameAndScale copy is a pre-existing duplicate, renamed along with the self. It is EQ to 0x00404970, and the
  link adds no duplicate (R491-6).
- **land_scripted:** 15 accepted, 15 landed, 0 held; table replace 5, misses 0. self_symbols gets first lines for 0x00557000 and
  0x00833800.

## Table repairs (rulings Q2 / Q4)
Both binder lines were already in landed objects but missing from reloc_bindings.tsv, so the tracker could not see the splits. Each is
added as a hand line, and each opens a split with a known target for the next naming agent.
- **Q2:** `?CanRedefineAction@CKeyRedefiner@NUISystem@@QAE_NJ@Z` -> 0x00557960, witness 0x00557EB0.
  - HEAD's 0x00557EB0 already spells this callee, and the unit leaves it alone.
  - The self is the descriptive `?CanRedefineAction@CKeyRedefiner@@QAE_NJ@Z`, without the namespace.
- **Q4:** `?g_AutoTinyThunkObject_013cb2f8@@3UAutoTinyThunkTarget@@A` -> 0x013CB2F8, witness 0x0122A9E0 (the GInkeyBuffer atexit
  thunk binds the datum under a stand-in name).

**Tracker:** agree_pdb 31,451 -> 31,453. The new splits are exactly the two repaired addresses, 0x00557960 and 0x013CB2F8.
