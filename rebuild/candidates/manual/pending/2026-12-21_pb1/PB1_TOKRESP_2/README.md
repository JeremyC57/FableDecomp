# PB1_TOKRESP_2: Three selves whose own spelling is a PDB name proven at another address take the spelling their callers bind, by a bit-identical token rename

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_TOKRESP_2.tsv`, `logs/edits.patch`). Built at b5854b9d4c. Pre-check at b5854b9d4c: `KIT_PB1_TOKRESP_2_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (3).** 0x00B93DF0 `?ResetRenderLists@CEngineScene@@QAEXXZ` (was `?UnloadBoneConfigs@CSkeletalMorphResourceManager@@QAEXXZ`), 0x00BDC000 `?ReleaseFileBlockLoad@CEngineLandscapeMap@@QAEXXZ` (was `?ReleaseFileBlockLoad@CLandscapeBackgroundLoadTask@@QAEXXZ`), 0x00C34320 `??0COcclusion_00c21ba0@@QAE@XZ` (was `??0CEnginePrimitiveOcclusionManager@@QAE@XZ`).

**Headers.** none. Rename-only edits of the row text (FZ2 tokresp rule).

**Why the self loses its PDB-looking spelling.** Each self is a label propagated from a byte-similar body: the same PDB spelling is already agree_pdb at another address (one address, one name), so it is not proof here (coordinator, the 0x006C4560 case). Where neither side is proven, the owner rule takes the cheaper edit with a descriptive name; each note names both candidates. Held: 0x00CAAAC0 (symbol map LIB ~CBaseFilter; its HEAD grade is DIFFER, EH-framed, so it waits for the funclet-graded form).
**Recipe.** Every binder only references the spelling (FZ2 bucket U); the renamed object equals the HEAD object apart from the name (tokresp at HEAD); MATCH / RELOCATION_MATCH in a HEAD probe.
**Descriptive lines.** DESCRIPTIVE.add gives each row its basis (caller binding, symbol-map CAND / LIB) and the rejected propagated label.
**Row-local models (owner decision EXTRA_RULES b8b2bf130d, 'allow, mark for cleanup').** Two token respells give the row's local class model the name of a class that has a shared header (CEngineScene, CEngineLandscapeMap). Each is listed in LOCAL_MODEL_CLEANUP.tsv and marked `// Cleanup:` in the row. Ship with SHIP_HDRMODEL_OK=1.

**Link items cleared (3).** each self stops defining a spelling proven at another address (group-1 collision with the agree_pdb home) and defines the spelling its caller binds.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00b93df0 split_fixable -> agree_descriptive; 00bdc000 split_fixable -> agree_descriptive; 00c34320 split_fixable -> standin.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three selves whose own spelling is a PDB name proven at another address take the spelling their callers bind, by a bit-identical token rename, 3 rows, 3 tracker moves (PB1 kit PB1_TOKRESP_2)`
- Body: `Three functions stop carrying a name that belongs to another address and take the spelling their callers already use. Built at b5854b9d4c: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
