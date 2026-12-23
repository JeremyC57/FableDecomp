# Link tools "Job F": what is left of the patch after the container change of 2026-12-23 00:09

Account A's container was replaced. Landed work is safe; the patch jobF_1.patch (20 files) was reviewed but not committed yet and is lost. This folder holds what the
session record still had. None of it has been run since: treat it as a source for rewriting, not as a finished tool.

| File | State |
|---|---|
| carry.py, carry.sh | complete (360 and 31 lines). Carries a probe snapshot forward to a newer commit; needs the build_objs.py change below. Place: `lane_tools/link_first/probe/` |
| small_changes.diff.txt | complete diffs of gen_vars.py, gen_vendor_objs.py (`--rows`) and build_objs.py (address file) |
| chain.sh.txt | gen/chain.sh; line 17 is cut at the end, everything else is complete |
| gen_data.changes.txt, check_data.changes.txt | only the changed lines, without context; a few are cut at 230 to 250 characters |
| lost | gen_layouts.py, find_addresses.py, their tests, test_carry.py, the changes of open_report.py, pdbdata.py, test_data.py, test_vars.py, README |

**What the patch did.** 67 to 21 open names at snapshot 200a29d704; chain OK, ten test programs passed on the author's side, the coordinator's own rerun had reached the last step without an error.
- gen_layouts.py wrote layouts.tsv (address, size, offsets of address words, name, kind vendor / format / guid): data blocks that vendor sources and DirectX headers (dinput.h, strmif.h) describe.
- gen_data.py took types and sizes from the rows' declarations (C variables too) and gave `_PDATA` its own section.
- check_data.py: reading behind the end of a variable is a counted note if the row itself declares it too small, an error if an alias of ours causes it; an address behind a zero word in a pointer table is an error.
- gen_vars.py: the pattern for exception data must not take variables named `_TIME_...`.
- find_addresses.py: every 4-byte word without a relocation in the link's objects that equals a function start or a data address, in code and first values. Result: `../../LINK_PLAIN_ADDRESSES.tsv` (19 rows, 21 numbers,
  all reachable). Not covered: computed addresses, unaligned words, inner addresses of functions, round numbers. The 7 rows with `mov` of a round number were read: all are numbers.

**Plan "Job G" (exe that starts), approved by the coordinator for steps 1 to 6.** Retail facts measured on Fable.exe: base 0x400000, section and file alignment 0x1000, GUI, version 4.0, stack 0x100000/0x1000, heap the same, no
relocations, entry 0x00401067; 490 start-up pointers, the first is the security cookie, the other 489 in ascending address order; 11 resources (8 named, icon, icon group, version); 16 DLLs; `_PDATA` holds filter44 only.
1. linker settings; 2. start-up order (sort the objects by retail's table; two were out of order, after 0x0098DD10 and 0x01224CE0) with check_link on the sorted list; 3. resources read from the user's exe at build time, only to `--out`,
never committed; 4. import table against retail's; 5. `_PDATA` (done); 6. check_exe.py; 7. start test with breakpoints on the 490 constructors, after the first full link.
Also asked for: LINK_DUPLICATES.tsv (26 names with several strong definitions), the open names with the kit that closes each, the 88,900 words that look like addresses in retail and are zero in the build, split by reachable
or not, and a measurement of where the link's 2.5 to 3.3 hours go.
**Landed since that snapshot and closing open names:** B_REVERB_1, NE3_LINK_ROWS_1 and _2, B_LINKREPAIR_1 (filter44, filterIndexTable, itdTable), GEN_SDK_5 (g_OpenAL).

## Kits that were being built and are lost (nothing of them is in the repo)
- **GEN lane:** GEN_SDK_2 and GEN_HIT_0 (21 rows) in work; GEN_CTR_1 (276 rows, patch build running). Then GEN_SDK_1, GEN_SDK_3, GEN_GDEL_3, GEN_HOST_1, GEN_REST_1, LIST_2..7, GDP_V, GEN_FIX_1, GEN_HAND_2C, GEN_SDK_4.
  - GEN_CTR_1: ~CItemList 0x00C09B70 goes from strong to pick-any as an "Inline-dtor header opt-in + DEFDTOR harness home" (it stores its own class table, so it is user-written); all five copies identical; HOME_CHANGE.tsv allows it
    since 479c1ecfe2. Twelve funclet rows (4 under 0x00C10320, 8 under 0x00C104F0) need LEAFEQ_SITE.tsv lines: HEAD has one name for 0x00C098C0 and 0x00C09B60. 0x00C09F30 keeps QAE against UAE until GEN_FIX_1.
  - Eleven rows had been booked for GEN_SDK_5 and landed with it. GEN_SDK_3: 0x00C3EC30, 0x00C3FD20, 0x00C4D340, 0x00C3E260, 0x00C33470, 0x00C334D0, 0x00C333E0, 0x00C1C1A0 with its caller 0x00C096E0, 0x00C33770 (self
    `_CODA_HRTFFull@0`), 0x00C57460; waits for NE3_SAL_MIXER_1.
  - A check worth writing again (thinneed.py): run leafeq --eh over every funclet row of a kit before the build; it named missing LEAFEQ.tsv pairs in five kits.
- **NE3 lane:** NE3_PLAIN_ADDR_1 (LINK_PLAIN_ADDRESSES.tsv and 0x012240A0), NE3_SAL_MIXER_1, AMBIENT_1, 0x00A68060 / 0x00A68250, EVENT_UPDATE_1 (0x00C12000, 0x00C13700), ITEM_TABLE_1/2 (also 0x00C1FEA0, 0x00C1FEF0).
  - "Number becomes symbol", agreed design: kit file NUMBER_SYMBOL.tsv (address, offset, number, symbol). Accepted when HEAD and Fable.exe hold exactly the number there and HEAD has no relocation on the four bytes, the new object has a DIR32 to
    exactly that symbol with addend 0, reloc_bindings.tsv after the kit gives the symbol that one address, every other byte and relocation is equal, every line is used; MATCH to RELOCATION_MATCH only for such rows; builder and gate share
    the function; not together with --eh. For 0x00C1C220: a file-static const block of 84 bytes at 0x012B3238 (21 floats, -10000.0 first), accepted if the object defines it read-only with exactly the exe's bytes.
- **Account B:** B_LINKREPAIR_2 (dc2422be74 on FullDecomp-B) is ready and is the first kit to review and land.
