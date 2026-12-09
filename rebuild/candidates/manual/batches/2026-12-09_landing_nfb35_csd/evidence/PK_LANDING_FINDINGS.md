# csd: the landing's `pk_all --leaf` findings (7), reproduced and judged (NFB35, 2026-12-09)

Landing log: $S/csd_landing_run.log (`FAIL pk_all --leaf: 7 finding(s)`). Same form as the landed precedent
rebuild/candidates/manual/batches/2026-12-02_landing_wfm4_eax (README + pk_findings_judged.txt: 0x00C4E2F0 / 0x012160C0, the same
three symbols: `__ehhandler$<new parent name>`, `??3CCodaObjectBase@@SAXPAX@Z` at 5f5f3100, judged tool artefacts).

## Why my gate run did not show them
My pk step (tools/pkrun_wt.sh) read the non-sandbox objects, where the two thin funclet rows still `#include` HEAD's parent, and it
had no gained-copy rule. New tool tools/pkland.py mirrors land_check.py stage_pk (R524-1 / NF532-4) on the AFTER-sandbox objects with the
coordinator's command line (`pk_all.py <obj> <addr> --leaf=<self> --tsv --merge-anon --fold-eg`, catalog CompilerFlags through the
sandbox build_candidates.ps1). Result PKLAND.txt: the same 7 lines, character for character (PKLAND_new_<addr>.tsv, PKLAND_head_<addr>.tsv).
No row change removes them: both are properties of pk_all's symbol-name comparison on a renamed EH parent.

## Finding 1 (3 lines, one per object): `__ehhandler$?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z`, static, NOADDR, reach y
- It is the row's own EH handler, not a new definition. HEAD's object has the same static with the same verdict line under the parent's
  old name: `NOADDR NOADDR - - static 10 - y y __ehhandler$?InitializeAnimationGroup@CAnimationOwner_00c3ec80@@...` (PKLAND_head_*.tsv,
  and the coordinator's own lc_csd/pk_head_*.tsv). A static's name carries the function's decorated name, so the rule's by-name
  comparison reads every respelled EH function's handler as gained.
- Same code in HEAD's and the new objects: EHHANDLER_head_v_new.txt (tools/ehcmp.py: `llvm-objdump -d -r` of the symbol, its own name
  and the per-TU `$T<n>` FuncInfo label normalised): sha1 b05dddcbce6d for all six objects (3 HEAD, 3 new):
  `mov eax, offset $T ; jmp ___CxxFrameHandler`.
- Byte-identical to retail: its retail address is 0x01215156 (retail 0x00C3EC80 starts `6A FF 68 56 51 21 01` = push offset 0x01215156;
  retail 0x01215156 = `B8 38 F3 36 01 E9 D4 99 9E FF` = mov eax, 0x0136F338 ; jmp 0x00BFEB34; 0x0136F338 starts with the FuncInfo magic
  0x19930520; 0x00BFEB34 is `__CxxFrameHandler` LIBRARY_MATCH in self_symbols.tsv). pk_all gives `EQ EQ 01215156` for it two ways:
  PKLAND_funclet_<addr>.tsv (`--funclet`: source a2, the address derived from the parent's own relocation after the parent read EQ at
  0x00C3EC80) and PKLAND_addrs_<addr>.tsv (`--addrs` PKLAND_addrs.tsv, source o) on all three objects.
- 0x01215156 is not a manifest row and has no table line: nothing else can bind the name (a static cannot be bound from another object).

## Finding 2 (4 lines, 2 per funclet object): `??3CCodaObjectBase@@SAXPAX@Z`, pick-any, 5 bytes, leafref n / reach n
- The copy is `jmp _CodaFree` (the inline `CCodaObjectBase::operator delete` of engine/CCodaObjectBase.h). The parent object 0x00C3EC80 has
  the same copy and pk reads it `EQ EQ 00c33100 c` there (retail 0x00C33100 = `E9 6B 92 00 00` = jmp 0x00C3C370 = `_CodaFree`; 0x00C33100 is
  the landed self `??3CCodaObjectBase@@SAXPAX@Z`, RELOCATION_MATCH in self_symbols.tsv).
- Identical in all three new objects: SYMEQ_operator_delete.txt (coordinator/symeq.py: sha1 8368ab37ecb6, insns=1, three objects).
- In the two funclet objects the verdict is NOREAD only because of the extra line `NOREAD 5f5f3100 a`: with `--leaf=<parent>` on a funclet
  row address, source a maps the leaf's relocations against the retail bytes at the FUNCLET address and yields a non-address (0x5F5F3100;
  nothing is mapped there). That a-address then turns the true table address into `ADDR_CONFLICT(EQ)` (EQ is the comparison result at
  0x00C33100). HEAD's funclet objects carry the same artefact line for the same 5-byte copy under its stand-in name:
  `NOREAD NOREAD 5f5f3100 a pickany 5 - n n ??3CGroupA_00c3ec80@@SAXPAX@Z` (PKLAND_head_01215140.tsv / _0121514b.tsv). The copy is "gained"
  only by name: the stand-in class operator became the real class operator.
- With the address given (`--addrs`, PKLAND_addrs_<addr>.tsv) the copy reads `EQ EQ 00c33100 c,o` in all three objects; with `--funclet`
  (no source a) it reads `EQ EQ 00c33100 c` in both funclet objects (PKLAND_funclet_<addr>.tsv).
- NF532-4's risk (the copy becoming another row's definer): the name is bound to exactly one address (self of 0x00C33100, no
  reloc_bindings.tsv line under this spelling), and the copy is byte-identical to retail there, so a link that picked this copy would
  still get retail's bytes. Retail's two funclets call 0x00C33100 (`E8` rel32 at 0x01215145 and 0x01215150), which is what the rows emit
  (`call ??3CCodaObjectBase@@SAXPAX@Z`; both funclet rows grade RELOCATION_MATCH in the after sandbox, GRADE_after_*.txt).

## Notes (may land, listed by the gate as notes): `??2CCodaObjectBase@@SAPAXI@Z` (NOADDR, pick-any, leafref n / reach n: the inline
operator new, not referenced by the leaf, which calls `_CodaMalloc` directly), `$L<n>` (the two unwind funclets, per-TU labels).

Verified: every statement above from the files named. Inferred: the cause of the 0x5F5F3100 value (I did not trace reloc_identity; the
precedent README calls it "a mis-parsed address").
