Tree as of 2026-12-01 ~09:25Z (after the coordinator's bf1dcff62c notice and one further landing marker that cleared at ~09:08Z without a notice: reloc_bindings.tsv mtime 09:08Z); coordinator tracker base /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lh38a/post_trk/trk/after.json (agree_pdb 32,685).
The NF571 sandbox base re-run (tracker/base2, 09:10Z) reads agree_pdb 32,685 with every status equal to the coordinator base (11 rows differ only in witness lists); the N571 dry run used the same inputs (md5 SAME_INPUTS). N571's orig/ and head/payload.json
match the repo files (cmp; payload source_cpp equal for all 12 rows).

Datums touched by N571:
- 0x013B879C: ?g_allocator@@3UCAllocator@@A -> ?PClass@CGameDefinitionManager@@1V?$CCountedPointer@VCGameDefinitionManager@@@@A
  (row 0x0044C71F, TABLE_CHANGES replace). Basis: Ego_d carved name set (ghidra_out/egod_carved_names.tsv), engine/CGameDefinitionManager.h
  SET_OWNER_PASS30 (protected static PClass), and the retail body `mov ecx,0x013B879C ; call Reset<CGameDefinitionManager>`. Final dry run
  (with the R495-2 HAND add lines for the two untabled readers): agree_descriptive -> split_fixable, 3 spellings (HEAD table: 1). The descriptive_names.tsv line for the old name is stale once N571 lands (FOLLOWUPS F571-9).
  Other landed readers keep their own spellings, untabled at HEAD and now HAND add lines: 0x0044C6B0 / 0x0044C6B6
  ?g_pGameDefinitionManager@@3PAVCGameDefinitionManager@@A, 0x01228BA2 ?g_AutoTinyThunkObject_013b879c@@3UAutoTinyThunkTarget@@A (F571-8: respell them to PClass to close the datum).
- No other datum spelling changes (rederive: every other datum line REPRODUCES or is NEW tabled under another witness; string
  literals / __real constants NEW untabled as in HEAD's convention).
