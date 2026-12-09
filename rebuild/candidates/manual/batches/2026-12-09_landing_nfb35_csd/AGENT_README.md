# run csd (agent NFB35, 2026-12-09): T3 rename2, 0x00C3EC80 = CSalPlatform::CreateSwDirectSound (self respell + class port, with its two funclet rows)

**Needs at landing:** T3 line `rename2 0x00C3EC80` pulled (T3_PULL.tsv; land_check holds the row until then: evidence/land_check_rest_noREL.txt,
PASS with the release: land_check_rest.txt). One table delete, one relabel, one descriptive line, three self lines. No header, no catalog flag change.
**Base:** wt_BEH69 = main 005cac7000, no stack. The DS output constructor run (next) stacks on this run.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C3EC80 | `?InitializeAnimationGroup@CAnimationOwner_00c3ec80@@QAE_NPBUSGroupDesc_00c3ec80@@@Z` -> `?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z` | `this` is engine/CSalPlatform.h (m_pOutputStream +0x180, m_pReverbOutputStream +0x184, m_pHw +0x1D4); the descriptor is CPLATFORMDESC (pGuid +0x10, hWnd +0x14); allocation through CCodaObjectBase::operator new / delete; slot 1 is CSalOutput::Create(const GUID*, HWND, bool). Full Leaf and Flags lines |
| 0x01215140, 0x0121514B | parent self (as above) | unwind funclets of 0x00C3EC80: comment text + a `Parent self` line; they compile the parent |

## Name
The new self is the spelling the landed caller 0x00C3F9D0 (`?CreateSw@CSalPlatform`) already binds to this address through
engine/CSalPlatform.h (reloc_bindings.tsv line, witness 0x00C3F9D0): one address, one name. It is descriptive (the header says so;
no PDB set, FSE, retail string or SDK object has it: the SDK's CreateSw builds the outputs in line), so DESCRIPTIVE_NAMES.tsv carries a
`style` line. Tracker: split_unknown -> agree_descriptive.

## Tables
- delete `?Allocate_00c3ec80@@YAPAXI@Z -> 00c3c360` (witness this row): the row now binds `_CodaMalloc` through the base class operator.
- kept: `??0CGroupA_00c3ec80@@QAE@XZ -> 00c572f0`, `??0CGroupB_00c3ec80@@QAE@XZ -> 00c56d30` (witness this row; the witness stage
  reproduces both). The two output classes stay named by address in this run (now derived from CSalOutput); the DS output constructor
  run replaces them with engine/CSalOutputDs.h.

## Not clean / inferred
- The four macros are the caller row's set (CREATE_MIXER_PASS23, CREATE_SW_PASS23, PASS22_CCODACONTEXT_CREATE, CCODA_HOST_ALLOCATION_PASS23);
  the header does not compile for this row with only the first and last (CPLATFORMDESC undeclared, CCodaObject redefinition); not minimised further.
- The row-local stand-in classes declare the full CSalOutput override set (needed to instantiate them); their bodies are not this row's.
- Tests unchanged (HEAD standalone tests; they model the function with their own structs).
- relsym on the after-sandbox objects was not rerun (work dir deleted); the new parent's undefined list is evidence/NEW_OBJECT_UNDEFINED.txt.
## Gates
evidence/GATES.txt.

## Second hand-back (2026-12-09): the landing's pk stage

The landing stopped at `FAIL pk_all --leaf: 7 finding(s)` after the lander (3 landed) and the tracker (exactly the 3 expected moves) had
passed. Rows, tables and expected moves are unchanged. `evidence/PK_LANDING_FINDINGS.md` reproduces the 7 findings on my own after-sandbox
objects with the coordinator's command line (`tools/pkland.py`, `evidence/PKLAND*.tsv`) and shows each is a by-name artefact of a renamed
EH parent, in the form of the landed precedent `batches/2026-12-02_landing_wfm4_eax`:
- `__ehhandler$?CreateSwDirectSound@...` (3 lines) is the row's own handler: HEAD's objects have it under the old parent name with the same
  verdict, the code is identical in all six objects (`EHHANDLER_head_v_new.txt`), and pk reads it EQ with retail 0x01215156 (`--funclet`
  source a2, `--addrs` source o).
- `??3CCodaObjectBase@@SAXPAX@Z` (4 lines) is byte-identical to retail 0x00C33100 (EQ with `--addrs` and with `--funclet`; symeq sha1 equal
  in the three objects, `SYMEQ_operator_delete.txt`); the `5f5f3100` line is in HEAD's funclet pk too, for the stand-in name.
No row change can make this stage pass: it needs the coordinator's waiver on that evidence. The first hand-back's pk line ("no NEQ") was
taken on non-sandbox objects and is corrected in GATES.txt.
