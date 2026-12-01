# F571-7 (WH3C, wfh3): engine/C3DMeshFileMaterialChunk.h GETMAP opt-in for 0x00AC1160. Verdict: held (ruling RWH3C-1)

HEAD 3cbf82b96b. Row 0x00AC1160 C3DMeshFileMaterialChunk::GetMap(EMaterialMapType) const. Target self
`?GetMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z` is in the Ego_r and
FableWin name sets (egod_carved: 0). HEAD self is the stand-in `?GetMap@CMaterialChunkMethods@@...` (STANDIN_LEAF).
No UNITS/ run dir: the item is not landable without a ruling.

## Diagnosis: the gap is not in CCountedPointer
The queue text says "on the header CCountedPointer the probe reads DIFFER(325v263); the row-local counted-pointer model is what matches".
That premise is wrong. The deciding factor is whether FindFirstMap / FindNextMap have bodies **in the same TU, above GetMap**
(under `#pragma auto_inline(off)`). VC7.1 uses an already-compiled same-TU callee when it allocates the caller. With the bodies present,
GetMap keeps `map` (Data/Info) in registers across the loop and does not reload Info after `dec [Info]`, and the two return paths share
one release tail: 263 bytes, retail. With the bodies absent, every release reloads `map.Info` from the frame and the `return map` path
gets its own copy + release tail: 325 bytes. The counted-pointer spelling makes no difference to GetMap.

Compiles (plain cl through verify_and_land env/cl, /O2 /Oy /W3 /D_USE_ANSI_CPP; GetMap text compared mnemonic-by-mnemonic, relocation
names dropped, with tools/cmpfn.sh; HEAD object = the vland RELOCATION_MATCH object):
| id | source | GetMap v HEAD |
|---|---|---|
| d0 | NF571 draft (header CCountedPointer, GETMAP overlay, finders declared only) | 118 v 93 lines, DIFFER(325v263) in vland |
| h1 | HEAD row-local model, finder bodies deleted (everything else unchanged) | 118 v 93; **identical to d0** (0 diff lines) |
| d1 | d0 + an operator= opt-in in the row-local form (loads other.Info/Data, releases inline, no ReleaseData) | GetMap unchanged from d0. This does not test operator= in the matching context: the finder bodies were absent, so it is not evidence about operator=. |
| d2 = p2 | d0 + the landed 0x00AC0E50 / 0x00AC0EE0 bodies (SetStaticCast form, stock header) defined above GetMap under auto_inline(off), + FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST | **raw-equal to HEAD** (93 v 93, relocation offsets equal); vland RELOCATION_MATCH PASS |

Conclusion: no add-only CCountedPointer opt-in is needed or able to close the gap. The stock header CCountedPointer plus the queued
GETMAP declaration gives retail bytes once the TU has the two finder bodies.

## Why that shape is not landable here
In p2, the finders are defined under their PDB names: `?FindFirstMap@C3DMeshFileMaterialChunk@@QBE...XZ` and
`?FindNextMap@C3DMeshFileMaterialChunk@@QBE...ABV2@@Z`. Each is a /Gy COMDAT with selection NoDuplicates (llvm-readobj), so each is a
strong definer of a symbol that the landed rows 0x00AC0E50 / 0x00AC0EE0 already define (their `// Leaf:` lines). The definer-link gate
allows 0 new duplicates, and this adds 2. HEAD avoids the duplicates with stand-in names (CMaterialChunkMethods). That is why T3 nf285
(T3_PORT_QUEUE.tsv lines 6/7) lists 0x00AC0E50 / 0x00AC0EE0 as standin_alias.
Precedent at HEAD: 0x00AC1020, the non-const GetMap (agree_pdb), already defines the QAE pair under PDB names. Those symbols are also the
leaves of 0x00AC0CE0 / 0x00AC0D70, so those duplicate definers already exist at HEAD.
I did not grade a linkage workaround (inline / selectany finders), because it is a non-retail spelling. Options are in RULINGS_NEEDED.tsv
(RWH3C-1). The clean route is (a): an Option S owner unit over 0x00AC0E50 / 0x00AC0EE0 / 0x00AC1160. It edits two landed rows outside
this item, so it is a pool / T3 job, not a header port.

## Probe budget
I ran two vland grades. Both used tools/job_diag.sh, non-strict, with the overlay on the new side only:
- d0: a re-run of NF571's probe (HEAD RELOCATION_MATCH, new DIFFER(325v263)).
- p2: new RELOCATION_MATCH.
The other compiles were plain cl diagnostics, not grades.

## Hand-back
- HEADERS/rebuild/include/engine/C3DMeshFileMaterialChunk.h + HEADERS.diff: the queued GETMAP hunk against the current repo copy
  (add-only; the macro is unused anywhere in rebuild/ or tools/). It is correct, but no unit uses it yet. Do not land it alone.
- evidence/drafts/ (p0 NF571 draft, p2 matching shape, diag h1 and d1 sources), evidence/diag/ (vland logs, the d1 CCountedPointer
  variant diff), evidence/t3_grep.txt.
- VERDICTS / HOLDS / ITEM_YIELD / RULINGS_NEEDED / FOLLOWUPS (F571-7a corrects the queue premise) / T3_PULL (nf285 lines, no action).
- Objects and oracle copies stay in work/. Lock 00ac1160 released (LOCKS.txt).
