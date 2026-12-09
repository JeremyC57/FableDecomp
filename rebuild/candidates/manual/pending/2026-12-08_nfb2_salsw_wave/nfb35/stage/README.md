# NFB35 stage: where the work stands and how to resume (2026-12-09)

Work dir A = $S/w23/agentNFB35 (S = the session scratchpad). Read-only worktree W = $S/w23/wt_BEH69 (main 005cac7000 when I started;
main has moved since: rvb / rel / ip, DEF76 landings; no overlap with my rows at each run's BASE_CHECK). No git command was run.

## A. Runs (all in A/runs/<name>, NFB34's form)
| run | rows | state | stacks on |
|---|---|---|---|
| csd | 0x00C3EC80 + funclets 0x01215140, 0x0121514B | LANDED (2026-12-09_landing_nfb35_csd; pk findings waived on evidence/PK_LANDING_FINDINGS.md) | - |
| ds1 | 0x00C56F70 0x00C57010 0x00C57040 0x00C57070 0x00C570D0 0x00C57110 0x00C56D50 + binder 0x00C53260 | LANDED (2026-12-09_landing_nfb35_ds1) | - |
| ds2 | 0x00C57140 0x00C57380 0x00C56D70 | LANDED (2026-12-09_landing_nfb35_ds2) | - |
| ds3 | 0x00C572F0 0x00C57310 0x012162B0 0x00C573C0 0x00C56D30 0x00C56D60 0x00C56E40 0x00C572C0 + binder 0x00C3EC80 and its two funclets | closed, handed back, not landed when I stopped (needs /Ob1 catalog line first, T3 pulls, pk waiver) | gated on csd + ds1 + ds2, which are now main |
The DS cut is these 18 rows (7 + 3 + 8) plus 0x00C53260 and the re-edit of 0x00C3EC80. Landing order: csd and ds1 in either order, ds2, ds3.
New header: A/hdr/engine/CSalOutputDs.h (master; byte-identical copies in runs/ds1, ds2, ds3 HEADERS/). B's headers are unchanged.

## B. Tools (A/tools, A/x; copied from NFB34 and repointed; one build at a time)
- `tools/mkrun.sh <run> <addr...>`: skeleton (rows.txt, head/payload.json, orig/). `tools/qc.sh <hdr overlay> <oracle.tsv> <row.cpp>`: quick
  compile v oracle bytes (reads `// Leaf:` and `// Flags:`). For thin rows use the overlay A/x/qchdr (inc/ + src/compiled copies of the rows they include).
- `nohup bash x/seq.sh <run>:-` (non-stacked: grade_run2 + x/chain.sh), poll x/seq.done. The chain now ends its gate list with
  `tools/pkland.py` = the landing's pk stage (land_check stage_pk gained-copy rule, the coordinator's pk_all command line) on HEAD v
  after-sandbox objects -> evidence/PKLAND.txt. `bash x/pkl.sh <run>` runs only that for a non-stacked run.
- `REL=<t3 sources> nohup bash x/stack.sh <run> - <prior runs...>` (stacked): `tools/headsbx.sh` builds the HEAD the run will meet (sandbox of
  the prior runs only; recheck.py run inside it rewrites head/payload.json and orig/), then after sandbox, relsym on the after objects with
  the after tables (evidence/RELSYM_after.txt), chain.
- `tools/ehcmp.py SELF=obj ...`: normalised compare of `__ehhandler$SELF` across objects. coordinator/symeq.py for pick-any copies.
- `tools/own2.sh`: ownership on worktree and main. `REL=... bash tools/lcall.sh <run>`: land_check pre + rest with T3 releases.

## C. Traps met (each cost a pass)
1. A thin row (`#include "../src/compiled/..."`) is only right in a sandbox where the included row sits at its landed path. A non-sandbox pass
   builds it on HEAD's parent: my first csd pk and relsym read such objects and missed the landing's findings. Use the after objects.
2. The landing pk compares copies BY NAME against HEAD's object. A respelled EH function always shows `__ehhandler$<new self>` (static, NOADDR,
   reach y) as gained; a funclet row shows parent pick-any copies with a bogus source-a address (0x5F5F3100, 0x9CC56E60: only the low 16 bits are
   real). Evidence form: runs/csd/evidence/PK_LANDING_FINDINGS.md (pk --funclet / --addrs, ehcmp, symeq; precedent landing wfm4_eax).
   The handler of 0x00C3EC80 is at 0x01215156 (not 0x0121514B: that is the second unwind funclet).
3. Renaming a stand-in class to its real name makes its compiler-generated copies comparable: a `??_G` copy that was NOADDR becomes NEQ at a
   table address if the TU expands the destructor into it. Fixes used in ds3: the two inline-destructor opt-in macros of B's headers on
   constructor rows (??_GCCodaObjectBase 30 -> 31 bytes, EQ), and `/Ob1` on 0x00C56D60 (??_GCSalOutputDsReverb 36 -> 30 bytes, EQ; retail's
   own ??_G is the call form, see the row comment).
4. A compiler-generated `??_G` thin row includes the CONSTRUCTOR row's TU (destructor not visible there), never the destructor's TU.
5. The header's GUIDs are `extern "C"` (dsound.h linkage): a row that still declared them with C++ linkage (0x00C53260) had to be ported in the
   same run, or the datum has two spellings.
6. CreateDSBuffer's channel parameter is `unsigned int` (retail `cmp edi,2 ; ja`), and retail has three parameters, not the SDK's four.
7. seq.sh / stack.sh delete the lvw object dirs at the end: anything that needs objects (pk, relsym, symeq) must run inside the chain.
8. Sleep at most ~115 s in a foreground command.

## D. Not started (scope items 3 and 4)
- 0x00C880A0 (last binder of ?GetProcAddress@CAudioContext outside the create unit): see $S/w23/agentNFB34/stage/README.md section A and
  its HELD line. Stop rule from the brief: two source forms, then hold with the diff. Ownership was clean on 2026-12-09 (stage/evidence/OWNERSHIP_all.txt).
- 0x00C4E1B0 class port (F-NFB28-4), then scope 3 of $S/BRIEF_NFB26.md. Ownership clean (same file).
- The rows of the 0x012B8ED4 class (OpenAL streaming output) are a cut of their own; proposed class name in RULINGS_NEEDED RN-NFB35-3.
- Leads found on the way: `??1CSalOutput@@UAE@XZ` is retail 0x00C56E60 (`C7 01 68 58 2B 01 C3`; the unwind funclet 0x012162B0 jumps to it);
  it has no self or table line (FLAGS F-NFB35-5). 0x00C56EC0's class is CSalWaveFormatExtensible in the SDK (F-NFB35-2).
