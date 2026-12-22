# CHECKDEPS_009b71b0 (home 009b71b0; caller 009b05f0)

## Names
- 009b71b0 std::vector<std::pair<CCharString, unsigned long> >::_M_insert_overflow: protected in STLport, so the self is IAE, not QAE as today. Landed 00ae3c30 and 00ae7340 bind the IAE form (read).
- 009b05f0 CDefinitionManager::CheckDependencies: self in its recipe's Leaf line.
- After the recipe, 009b05f0 also binds 00999c50 CAFile::StartFileScan, 00999cb0 CAFile::ScanNextFile and, for 009b8ef0, std::sort<std::pair<CCharString, unsigned long>*, CKeyPairCompareLess<CCharString, unsigned long> >. The landed self of 009b8ef0 is a stand-in for that name: respell it too.

## Rows
- 009b71b0: self change only. 009b05f0: recipes/009b05f0.cpp (graded by SR6; its copy of the home is IDENTICAL, compared).
- 009b7ca0, 009b83b0, 00ae2d90: respell the name of 009b71b0 only (rows.tsv). No recipe yet. 00ae2d90 has no open claim.
- 00ae7340: right, nothing.
- 009aef60, 009af480 still bind the old names of 00999c50 / 00999cb0: those reloc_bindings lines STAY.

## Why it is open
- 00ae3c30 binds the RIGHT name and emits a called pick-any copy that differs: 251 v 248 bytes (compared). Today the wrong self of the home hides this; the moment the self is IAE, step 6b pairs them and stops.
- The header opt-ins were tried for it and none gave 248 (from the build notes, not repeated here).

## Next step for whoever takes it
- Find the spelling that makes 00ae3c30's copy 248 bytes. Its include and pragma order against 00ae7340 and recipes/009b05f0.cpp is the first thing to diff: recipes/009b05f0.cpp emits the 248-byte copy from the same shared headers.
- Do not land a part of the group before that. The self change alone already triggers the stop.

STATUS: OPEN (00ae3c30's copy of the home, 251 v 248 bytes)
