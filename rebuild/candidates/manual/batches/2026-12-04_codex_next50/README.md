# Codex next-50 hand-back, landed 2026-12-04 (Account A)

Source: the owner's Codex hand-back (`Fable-FullDecomp-B-next50.zip`, three parts; `handoff/source/FullDecomp-B-local.patch`,
SHA-256 c344c578..., base c135a59d35). The patch was read, screened and applied in the main tree; nothing from the ZIP was executed.

## What landed
- **43 new rows** (`rows_new.txt`), 20,487 retail bytes: 40 RELOCATION_MATCH and 3 MATCH, all strict (headers, leaf, relocation
  identity) with passing tests. Includes Codex's rank-41 row 0x009A3460 (`ReadTextFileIntoArray`): Codex held it on the lifetime rows
  0x01224100 / 0x0122A790, which this patch does not change; both still grade RELOCATION_MATCH non-strict, fail strict on the
  pre-existing CDiskFileWin32.h header policy as before, and keep agree_std in the tracker.
- **Existing rows re-authored by the patch**: 539 rows edited or moved; every row whose source or test includes a changed header was
  re-graded too (1,519 rows non-strict, 585 strict). `RESULTS.tsv` has the final grade of each (`-` = not in that pass).
- Strict pass, against the same rows at HEAD: 375 rows now pass strict that did not (mostly HEADER_POLICY cleared by the shared-header
  ports); none of the HEAD strict passes is lost; 65 rows still fail strict, every one of them failed strict at HEAD too (some with a
  different reason: 0x0087E610 `std::sort` went HEADER_POLICY -> RELOC_IDENTITY, a CVectorMap::LowerBound binding conflict in the
  shared compiland; 0x00A42140 HEADER_POLICY -> LEAF_MISMATCH, no `// Leaf:` line).
- Includers: the one landed row that includes a patched file without being in the patch (0x0066FB40) grades MATCH; no
  `#include "../src/compiled|tests/..."` target is missing.

## Coordinator fixes at landing
1. **Catalog lines restored.** The patch deleted the auto-re-candidates lines of three landed rows (0x0045CC04, 0x00D773E0, 0x00F2D6E0)
   with no replacement and no stated reason; without them the rows are not graded. Restored byte-for-byte from HEAD.
2. **Catalog line added** for the new row 0x00B33390 `CEnginePrimitiveRenderer::ProcessPrimitiveStats` (registered by the patch with no
   catalog line): 396 bytes from the retail exe, ending `ret 10h`; Codex's length agrees.
3. **Historical labels files left as they were.** The patch respelt lines inside ten older `ghidra_out/labels_*.tsv` files; those edits
   moved to the new `ghidra_out/labels_codex_next50_2026-12-04.tsv` (28 addresses).
4. **Duplicate source removed:** `00/9a/global_ReadTextFileIntoArray_009a3460.cpp` (the build list names the anonymous-namespace file).
5. **Anonymous-namespace leaves.** 19 rows spell the retail `?A0x<hash>` in `// Leaf:`; the build's hash differs (it depends on the build
   path), so the grader graded the largest function (1,447 B). `verify_and_land.py` now treats the eight hash digits as a wildcard
   (non-strict match and strict leaf check). All 19 pass, and the 31 rows already spelling a full hash still pass.
6. **Two shared-TU wrappers included their compiland by a directory-relative path** (0x00B50B80, 0x009F2D60); the grade copy cannot
   resolve it and Wine's cl hangs (22 x 180 s timeouts each). Respelt to `#include "../src/compiled/..."`.
7. **CThing.h:** the patch added a second `FABLE_RETAIL_CTHING_SAVEBINARY` declaration of `SaveBinary`; rows that also enable the
   vtable model failed with C2535 (0x004C7F40, 0x004C84B0, 0x004CA390). One declaration kept, outside the vtable-model blocks.
8. **0x004D5172 CTCTavernBar::Alloc:** the patch replaced `#pragma optimize("s",on)` with a `// Flags: /O1` comment the build does not
   read; `CompilerFlags = '/O2 /Oy /W3 /O1'` registered (matches without the grader's pragma sweep).
9. **Tests that need other rows' objects.** 32 rows' new tests do not link alone (they expect a multi-object link) or do not compile;
   Codex's source is kept and HEAD's test restored (all 32 pass).
10. **0x00888A60 test:** an aborting stand-in for `CBlendedEnvironmentTheme::operator=` (retail 0x006B5DF0, not a landed row; the test's
    paths never call it).
11. **Reverted to HEAD** (source, test, build entry): 0x004E366B and 0x009C3510 (new source + any test fails to link), 0x00770D60,
    0x007AF940, 0x004AC940, 0x007AFD10, 0x007B99E0 (bytes no longer match: 120v112, 65v62, 266v265). Their catalog names stay as the
    patch spelt them.
12. **Four script Main rows** (0x00E2C100, 0x00E33EA0, 0x00E50FD0, 0x00F0D630): the patch's appended `CDefString_GetString.inl` made the
    call at retail's `GetString` (0x00415D70) relocate as `operator CCharString`, which a landed row binds to 0x00415DD0. Sources back
    to HEAD; the unused `.inl` removed.
13. One test-only `volatile` (0x0084E420 `defaultFov`) removed (ASM_RULES: `volatile` only where retail used it).

## Naming
Tracker on the committed tree against the pre-landing base: 91 split_unknown -> agree_std, 42 split_fixable -> agree_pdb, 25 rtti_identified -> agree_pdb,
21 agree_unverified -> agree_pdb, 16 new rows on proven names, and other gains; no row becomes split or standin. 26 rows go agree_std -> agree_descriptive: the sound
manager's STLport pair helpers (0x00A3F800 ...), whose element type the patch corrects from CSoundBankLH to CSoundAtmosLH /
CSoundAtmosChannelLH from the physical caller (0x00A40730+0x32) and books as best-guess in descriptive_names.tsv.

## Still open from the hand-back (reserved for Account B in UNMATCHED_ROWS)
0x00848020, 0x00903F30, 0x009C8C00, 0x00C52C40, 0x00C590E0, 0x00C72D00, 0x00F3D200, 0x00F3E120. Codex's checker proposals in the
hand-back (`CHECKER_REVIEW.md`): ranks 3, 10 (EH iterators), 18 and 45 were adopted later the same day with the owner's approval
(`docs/journal/2026-12/2026-12-04_checker_adoptions.md`); the rest are held.

## Naming review (owner question, 2026-12-04)
Every catalog name the patch changed (234 lines: 43 new rows, 191 renames), compared with the tracker before and after:
- Mostly stand-ins replaced by the PDB or STLport spelling: 52 rows split_unknown -> agree_std, 10 standin -> agree_pdb, 7 split_unknown
  -> agree_pdb, 5 agree_unverified -> agree_pdb, 4 split_fixable -> agree_pdb; identity corrections with PDB backing include 0x0099EF90
  (was C3DAnimationBlendState::AddCombinationBlend, is CCharString::Reserve) and 0x00692920 (is CCreatureActionBase::PeekPlayer). No row
  ends split or standin that was agreed before.
- The 26 agree_std -> agree_descriptive rows are the sound manager's STLport helpers, retyped from CSoundBankLH to CSoundAtmosLH /
  CSoundAtmosChannelLH. CSoundBankLH is a real RTTI class (a CASoundBank), but nothing tied it to these maps; the new element types
  follow from the manager's NewAtmos / NewChannel (factory slot 14 returns the 0x44-byte atmos object stored in the +0x64 map). Neither
  new class name is attested in any PDB or RTTI, so the descriptive booking is right; the old agree_std only reflected that std::
  template names count whatever the argument type.
- Nine new descriptive lines (basis `two-source:pdb-and-retail-caller`, e.g. 0x00857DC0 CCombatActionBase::SetCombatAnimation) carry
  names in both PDBs tied to the address by a debug caller -> retail caller match. They are correct names counted conservatively
  (registry-first rule, R-NF440-1).
- Two catalog slips fixed here: 0x007E8050 lacked the backquotes of `` `scalar deleting destructor' ``; 0x004B8E40 had lost its
  template arguments (`std::__find<CCharString*, CCharString>`, as before the patch and as the row's leaf spells it).
- Still split after the patch: 0x004AD460 / 0x004AD4A0 (std::set ctor / dtor vs a CSectionSet stand-in), 0x009A0300, 0x009A0590
  (CBasicString<char> vs older stand-ins), 0x0084E420 (three NCameraModes::CBase constructor spellings); callers to respell.
