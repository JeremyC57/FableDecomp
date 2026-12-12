# C32X run s2b: 0x00C425E0 DecodeXboxAdpcm (land AFTER s2bi)

A free fastcall wrapper that decodes whole Xbox IMA ADPCM blocks through a stack CImaAdpcmCodec (shared engine/CImaAdpcmCodec.h).
It grades RELOCATION_MATCH (strict and plain, /EHsc). The test is a C32X port of Codex's fixture test (kept under rows/012152d0)
that links the row object. Its callees are fixtures under their retail names: the codec constructor and destructor,
CreateImaAdpcmFormat, Initialize and Convert. The test covers 216 cases (mono and stereo, 0 to 4 blocks, partial blocks, a short
buffer, failure of each step) and 60 thrown exceptions. In each throw case the row's /EHsc cleanup must destroy the codec exactly once.
The leaf is in no PDB name set: DESCRIPTIVE_NAMES has one line, `best-evidence:behaviour` (the Codex name). MANIFEST_RELABEL
replaces the manifest's `Hero_ProcessExperienceBlockParry`, which is wrong for this body. That old name is also the source of the
STANDIN_LEAF warning.

| Row | Leaf | Test |
|---|---|---|
| 0x00C425E0 | `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` | C32X port, links the row: 216 decoder cases, 60 exception cleanups |

## Landing order
After s2bi (the in-place respell of 0x00C5EFA0 / 0x00C5EFB0 to `??0` / `??1CImaAdpcmCodec@@QAE@XZ`). Without s2bi, this row's
table lines split both placeholders (the two RELOC_NAME warnings). TABLE_CHANGES: 5 adds (codec ctor, dtor, Convert,
CreateImaAdpcmFormat, Initialize; witness 00c425e0). tabsim (s2bi then s2b): 0 misses.

## Gates (evidence/GATES.txt)
- 00c425e0	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb -	pk [2 NOADDR  1leaf]	link [definers=0 no_object=0 own_dups=0]	vt []	warns RELOC_NAME,RELOC_NAME,STANDIN_LEAF	test links-row
- The gate line's "2 new splits" is this row alone. The group sim with s2bi has 0 new splits (below).
- objcheck9's one line is the leaf with no PDB set (DESCRIPTIVE_NAMES line).

## Gained check: postpk FAIL on the EH handler static. Waiver proposed; coordinator ruling needed
fx/gained.py holds `__ehhandler$?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` (static, 10 B, leafref y / reach y). The postpk replay of s2bi
then s2b (evidence/POSTPK_S2BI_S2B.txt) FAILS it as R524-1, a gained copy that is not EQ and is reachable. It reads NOADDR because
pk_all resolves TU-local names only through the leaf's relocation pairs, and reloc_identity gives none for the handler. I propose a
waiver. It is not DEBT, because the copy's address is bound and its bytes match:
- Retail binds both addresses (read from Fable.exe):
  - the leaf's prologue `push offset __ehhandler` at 0x00C425E0+3 holds 0x012152D8;
  - the 8-byte unwind funclet at 0x012152D0 ends in a jmp to 0x00C5EFB0, the codec destructor.
- With those addresses given (pk_all `--addrs`, evidence/PK_00c425e0_ehaddrs.tsv), both statics are EQ with relocations masked
  (evidence/PK_00c425e0_ehcheck.tsv). The match is masked: both operands of the handler are relocations, so the EQ shows the
  instruction shape. The binding above shows the address.
- Both are storage class 3, so neither can define a symbol for another TU (no LNK2005, no NF532-4 table address).
- Landed /EHsc rows give the same pk_all line. For example, landed 0x00C56860 CSalOpenAL::Create3DVoice, recompiled from HEAD
  with /EHsc, reads `NOADDR static 10 y y __ehhandler$...`. No earlier C32X new-row run had an /EHsc row, so this is the first
  time the question comes up for a new row.

## Length
The status table lists 0x00C425E0 as 224 bytes: the catalog interval, which includes 7 INT3 bytes of alignment. The function is
217 bytes and ends at 0x00C426B9; the row grades on those 217. This is a length note only; no BOUNDS line.

## Tracker (evidence/TRACKER_SIM.tsv = fx/groupsim s2bi + s2b)
00c425e0 agree_unverified -> agree_descriptive (its caller 0x00C34630 already spells it); 00c5efa0 / 00c5efb0 move with s2bi.
0 new splits.

## Follow-up
Retail callers of the codec constructor and destructor (a scan of .text for call / jmp rel32): 0x00C5EFA0 is called once, at
0x00C42624; 0x00C5EFB0 is called at 0x00C42664 and 0x00C4269D and jumped to from 0x012152D3. All of these are inside this row
or its unwind funclet, so the s2bi respell has no other caller to check.

0x012152D0 (Unwind@012152d0, a Codex row) is the 8-byte cleanup of this row's object. Like the landed Unwind rows, its source
includes the parent's landed source. It can be built once this row's landed path exists.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
