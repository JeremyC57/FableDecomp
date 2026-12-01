# NF566 landing (2026-12-01): CDiskFileWin32 self respells, the GFSerialiseVectorBinaryOut / Transfer rows, eleven slot-named rows, 0x008CAFA0

The hand-back is the saved partial `pending/2026-12-01_nf566_partial/` (NF566 was stopped before it finished; rulings RN566-2 / RN566-3 in
BRIEF_NF_BATCH.md). Batches: `_r1/` (this one, 16 rows) and `_r2/` (0x008CAFA0). agree_pdb 32,631 -> 32,647 (17 expected moves, exactly;
0x00466A75 and 0x0090E090 narrow 3 -> 2, F566-5 / F566-6).

## Resume check (new coordinator session)
The saved batches had no `rows/`, `orig/` or `head/`. The run dirs were rebuilt from `drafts/` (only rows.txt addresses; R2 from
`drafts/008cafa0.cpp`), `batches/R1/tests/` and HEAD copies, and each draft was proven to be the gated source: at HEAD 5c6c15eccf (no
src / include / tests / oracles change since the gates ran at aa96289278) every draft grades MATCH / RELOCATION_MATCH + PASS on its own
`// Leaf:` line, and its HEAD -> new defined / undefined symbol diff equals NF566's `evidence/objcmp` for 17 of 17 (anon `?A0x` hashes and
`$L` labels normalised), `.drectve` as recorded (0x00472095 +1 `/alternatename`, NF531-1). The lane was a reused one, first proven on a
12-row mixed regrade (all MATCH / RELOCATION_MATCH + PASS).

## Runs
- **R1 (16 rows):** 0x00401670 / 80 / 90 CDiskFileWin32 GetLength / IsOpen / GetPathname onto engine/CDiskFileWin32.h; 0x00472095
  COpinionDeedReactionDef::Transfer; 0x004720F1 / 0x00466A75 GFSerialiseVectorBinaryOut<EOpinionAttitudeType> / <long> (one unit, new
  tests); 0x0090E090 FindMostRecentMessage; slot rows 0x00B806C0 (RN566-2), 0x0087C8B0, 0x0087CD50, 0x0069F4F0, 0x008448E0; the RN565-2
  unit 0x008421C0 (new test) + 0x008492B0 / 0x00848DB0 / 0x00845900. Table: 2 deletes + 1 replace.
- **R2 (1 row):** 0x008CAFA0 onto the CTCDExplosion::Create PDB spelling; the CreateThing stand-in line rewitnessed (HAND), never deleted
  (0x008CB500 / 0x008CB940 still emit it).

## Coordinator checks
land_all: pre (screen, holds, stale, HEAD grade) R1 / R2; lander 16 + 1 landed, 0 held, multi-target 21 -> 21; HAND rewitness 1, misses 0;
relabel 2; tracker exactly the 17 expected moves; pk_all: every `# leaf` names the self, 0 leaf-referenced NEQ, gained copies NOADDR leafref
n / reach n (R524-1). Witness derived 4 slot adds, the same 4 NF566 recorded as existing debt (vftables HEAD's objects emit identically,
other spelling): not applied. Census of the new selves (precheck): GetLength's 6 other definers read EQ at 0x00401670 (NF566 NF532-3
evidence); 0x009AF480 / 0x009AEF60 define a non-virtual QBE GetPathname on a row-local model, not the new UBE self.
T3: 5 lines closed into `naming/T3_CLOSED_NF566.tsv` (nf303 0x00694430 / 0x0084B100, nf324 0x00401670 / 80, 0x008421C0); 22 pulled and restored.

## Held (HOLDS.tsv)
0x0084A350 / 0x0084A4A0 / 0x00848730 (RN566-3), 0x008F5060 / 0x008F5220 / 0x008C67A0 (F566-9), 0x008C0FB0 (F566-1), 0x008C55B0 (F566-4).
Header lane: F566-1 / -2 / -7 / -10 in HEADER_QUEUE.
