# NF504 tp + c1 landing (2026-11-29): six template-static thunk units, and a catalog-only respell

The hand-back is in `pending/2026-11-29_nf504_handback/`. Rulings R504-1..10 in BRIEF_NF_BATCH.md.

## tp: 12 rows, 6 Option S units (land_scripted, 0 held)
Each initializer owns its CTBaseSingleton / CTBaseSingletonNoDefaultAlloc `PClass` datum under its PDB spelling; each atexit thunk is a
thin row on it. Under R503-2 the only `.drectve` delta is `/include:` of the datum's own PDB symbol.

| Owner | Thunk | Datum | Why it stays open |
|---|---|---|---|
| 0x0121A350 | 0x01228B30 | 0x013B8790 CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass | 19 spellings: many stand-in binders |
| 0x0121DF10 | 0x01229190 | 0x013BA854 CTBaseSingleton<CEngineManager>::PClass | `?Instance@...` at 0x00436FB0 |
| 0x01224090 | 0x0122A740 | 0x013CA818 CTBaseSingleton<CFileInstaller>::PClass | `?Instance@...` at 0x00404440 / 0x0042E3CE (the hand line) |
| 0x01224160 | 0x0122A830 | 0x013CAA28 CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass | `g_DriveManager`, `g_pDriveManager` stand-ins |
| 0x012241C0 | 0x0122A900 | 0x013CAA40 CTBaseSingleton<CConsole>::PClass | `?Instance@...`, `g_pConsole` stand-ins |
| 0x01224230 | 0x0122A960 | 0x013CAA68 CTBaseSingleton<CCodeSectionManager>::PClass | 5 spellings |

Each datum is split by other binders, so the sidecar rule keeps its thunk open and the chain keeps its initializer open. The lines are
not being ignored: every hash matches `naming_status.row_sha1`, and every sidecar symbol is the datum's PDB spelling. Respelling those
binders is NF505's item 2.

- **Table:**
  - 5 stand-in datum deletes (land_scripted).
  - 1 hand `add`: `?Instance@?$CTBaseSingleton@VCFileInstaller@@...` at 0x013CA818, witness 0x00404440 (R504-10). The coordinator compiled
    0x00404440 and 0x0042E3CE with reloc_identity, and both bind that stand-in spelling at 0x013CA818 (5 and 1 relocations).
- **Lines:** 6 datum_witnesses and 6 einit_thunks lines, hashes checked against `row_sha1` after landing. None of the 12 rows had a line
  before.
- **Catalog:** 12 relabels to the PDB proc strings (`` `dynamic initializer for 'CTBaseSingleton<CEngineManager>::PClass'' `` ...),
  each found in both PDB object lists.

## c1: catalog only (plus one comment line)
- 0x01224070 and its thunk 0x0122A6C0 relabelled to `` `dynamic initializer for 'CXMVPlayer::PlayerFont'' `` and
  `` `dynamic atexit destructor for 'CXMVPlayer::PlayerFont'' ``. self_symbols' leaf for 0x01224070 is now `_$E1`.
- The catalog name alone could not stop the regrade's "graded the largest function" warning: recheck takes the leaf after the last `::`.
  So 0x01224070's source gains a comment-only `// Leaf: _$E1` line. Its einit_thunks line is replaced with the new hash (same re-derivation).
- Regrade: both RELOCATION_MATCH PASS, graded as `_$E1` / `_$E2`, no warning. Tracker: 0 moves.

## Tracker
- c1 against the pre-landing run: 0 moves.
- tp against c1: exactly 1, 0x013CA818 agree_pdb -> split_fixable (R504-10). The hand line makes that datum's stand-in binder visible.
- Together that is the −1 the ruling expects.
