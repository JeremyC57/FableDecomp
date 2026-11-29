# HP17 landing (2026-11-29): the GetSubDef<CTextureReplacementDef> pilot, 0x007275C0 with its owner 0x007086F0

The hand-back is in `pending/2026-11-29_hp17_handback/`, and rulings RHP17-1..3 are in BRIEF_NF_BATCH.md. The new header
`engine/NPlayerGui_CDrawStatUpdates.h` landed in the commit before this one. `2026-11-29_landing_hp17_dsu3/` is the same landing.
HP17's two TransferIn units are held (RHP17-2).

## Landed (land_scripted, 2 rows)
- **0x007275C0** CTCSimpleAppearanceMorph::OnCreate, on the retail def headers with the genuine GetSubDef body. The retry (RHP16-3)
  uses the header's signed `GetNoEntries()` / `GetEntry(i)`.
  - Leaf raw-equal to HEAD (240 B), and the stack-adjust difference has gone.
- **0x007086F0** `??$GetSubDef@VCTextureReplacementDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTextureReplacementDef@@@@@Z`
  joins as the pick-any instance (R495-1, the 0x006D3EF0 form; its own TU, not an Option S thin row).
  - Strict goes HEADER_POLICY -> RELOCATION_MATCH.
- **Table:** 1 delete, the `GetSubDef_007086f0` stand-in line. `apply_table --dry` at HEAD gives delete 1, misses 0.
- **T3:** nf291's 0x007086F0 line is closed (`T3_CLOSED.tsv`).

## The coordinator's checks (both batches)
- **Claim and staleness:** HP17's claim was closed and its 7 locks released before the lander ran. orig/ (rows and tests) equals HEAD
  for all 7 rows. head/payload.json equals a fresh recheck.py payload as parsed JSON (the files differ only in layout).
- **Repo writes:** HP17 wrote two directories under the repo's work/ (env.sh `cd`s into the repo) and moved them out. git status
  was clean before landing (GOTCHAS).
- **pk_all `--leaf`** on all 5 lander objects:
  - 0x007275C0: the `# leaf` line names `?OnCreate@CTCSimpleAppearanceMorph@@QAEXXZ` (the row has no `// Leaf:` line, at HEAD either).
    The GetSubDef copy is EQ at 0x007086F0 (182 B) and leaf-referenced. The one NEQ copy, `DeleteData<CMeshMorphSet>` at 0x007222B0,
    is pick-any, not leaf-referenced, and identical in HP17's HEAD-side pk (DEBT).
  - The other 4: 0 NEQ.
- **Tracker** against the dump after NF510: exactly 1 move, 0x007086F0 split_fixable -> agree_pdb. agree_pdb 31,902 -> 31,903;
  multi-target stays 21.
- **Greps:** `GetSubDef_007086f0` survives only in history comments.
- **Re-witness** of the 5 rows: 4 RELOCATION_MATCH and 1 MATCH; 0 missing pairs; the control reproduces 17 of 17. None of the 7
  addresses has a hash-keyed line.

## Holds and debt
- **HOLDS:**
  - Closed: the R506-4 retro-check line and HP16's pilot line for 0x007275C0.
  - New:
    - the GetSubDef family rest (0x00582944, 0x00757C90, 0x006A2540, 0x007F1930, 0x008E7A00) and 0x007498E0, by HP17's route
      (HP18 item 2);
    - the TransferIn hold (RHP17-2).
- **DEBT:** 0x007275C0 leaves the `standin_body_copy` line. HP17's lines for the landed rows are added.
