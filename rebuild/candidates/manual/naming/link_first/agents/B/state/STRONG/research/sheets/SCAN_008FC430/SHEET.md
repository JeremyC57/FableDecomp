# SCAN_008FC430: DoGroundEvasion's copy of UpdateScan<const CWorldMap> (OPEN_1 finding 12)
Problem: 008fadb0 has a strong stand-in ?UpdateScan@CPhysicsForceModelBase@NCameraModes@@QAEX... instead of calling 008fc430. 008fac30 binds the right name but emits a copy of another body (857 v 876 bytes).

## Names
- 008fc430 ??$UpdateScan@$$CBVCWorldMap@@@CPhysicsForceModelBase@NCameraModes@@IAEX...: Ego_r 00921160, FableWin 02b236c0, cm_sc_physics_force_base.obj.
- 008fbb90 ?PotentialFieldBufferPoints@CPhysicsForceModelBase@NCameraModes@@IBE...: FableWin 02b1fc80 (one PDB), same object.
- 013893ac: FableWin has `UnitSet' in the anonymous namespace of that object. The rows give it three names and 008fc430 names its elements g_XAxis / g_YAxis / g_ZAxis. The header's UnitSet is the one to keep.

## Rows to edit: one Option S unit and one definer
- 008fadb0 owner: B7's text from p9_b7/k35x/p (it matched) with /d2inlT370, the smallest value that works.
- 008fc430 thin row: the header body under ..._WORLDMAP_SCAN_BODY is the home's own text on UnitSet.
- 008fbb90 thin row: strong -> pick-any. This is what stopped 008fadb0 in B_STRONG_33 (step 6b).
- 008fac30: the same opt-in, so that its copy equals the home.

## Why B7 saw other bytes in the UpdateScan copy
- The size is the home's (876). The home reads g_XAxis + 0, the header UnitSet + 0Ch; those offsets stand in the code bytes under the relocation. So the bytes differ although the code is the same. With home and callers on one text that goes away. Read from the sources; confirm in the object.

## If a row differs
- 008fc430: explicit instantiation of the header body in its own file, without /d2inlT.
- 008fac30 (needs 372 bytes at /d2inlT400): leave it out; its copy then stays different, as at HEAD: one debt line.

## Claims
- 008fadb0 and 008fc430 are claimed by B (B7). Claim 008fbb90 and 008fac30. Nothing else in p9_b7 holds these rows since B_STRONG_33 dropped 008fadb0.

## Follow-up
- 008faa80 binds 013893ac as g_EvasionSampleOffsets: respell to UnitSet when that row is next edited (claimed by B).

STATUS: READY TO TRY (compile 008fadb0 and 008fac30)
