# B_TIMESETEVENT_1: CompatibleTimeSetEvent 0x00CB0C10 becomes the compiled function it is, and its caller names it

Account B link-first kit (B7), from `naming/link_first/LINK_ROWBUGS.tsv`. 0x00CA6F90 is built with `respell_batch.py prep / build --headers`; 0x00CB0C10 is staged by hand, because the builder compares with HEAD's object and HEAD has a
stub without code. Built at 1e85c9b4f4. Gated at 981608cef5.

**Problem.** 0x00CB0C10 (6 bytes, `jmp dword ptr [0x014404A4]`) was booked as the linker's import thunk of WINMM!timeSetEvent, and its caller CBaseRenderer::SendEndOfStream 0x00CA6F90 called `_timeSetEvent@20`. A symbol has one definition,
and the linker's thunk is 0x00F3FE0A. The call in the built game went to that thunk. The behaviour was the same, the function was missing.

**Evidence, read from Fable.exe.**
- 0x00CA7008 `call 0x00CB0C10`, the only caller. 0x00CB0C10 and 0x00F3FE0A both jump through the slot 0x014404A4 = WINMM.dll!timeSetEvent.
- 0x00F3FE0A lies in the linker's run of thunks without padding. 0x00CB0C10 is 16-byte aligned with int3 padding, among the compiled functions of wxutil.cpp (0x00CB0160 to 0x00CB0E90).
- DirectX SDK (summer 2004), BaseClasses/renbase.cpp: SendEndOfStream calls CompatibleTimeSetEvent at this place; BaseClasses/wxutil.cpp: its body is `return timeSetEvent(...)` behind a WINVER >= 0x0501 block, which retail's build leaves out.

**Rows (2).**

| Row | Change |
|---|---|
| 0x00CB0C10 | the SDK function in C++ instead of the stub: a tail jump, RELOCATION_MATCH; self `?CompatibleTimeSetEvent@@YGIIIP6GXIIKKK@ZKI@Z`. `CATALOG_EDITS.tsv` adds the test and removes Grade toolchain_library, `LIBSIG_RETIRE.tsv` takes its record out of library_signatures.tsv |
| 0x00CA6F90 | calls it by that name; nothing else changes |

**Name.** One source, the SDK (descriptive line). No PDB set has it; its neighbours carry the same source.

**Copies.** Neither object gains or changes a copy. No header edit.

**Tests.** New test for 0x00CB0C10: it links the row, supplies timeSetEvent itself, and checks for three argument sets that all five arguments arrive unchanged, that it is called once, and that the result comes back. 0x00CA6F90's test is unchanged.

**EXPECTED_MOVES (1).**
- agree_std to agree_descriptive: 0x00CB0C10.
The old agreement was on the wrong function: the tracker read the name as the import thunk's. The new name has one source, the SDK, so it counts as descriptive.

## Landing

- Queue subject: land: B_TIMESETEVENT_1, CompatibleTimeSetEvent is compiled code again and SendEndOfStream calls it, 2 rows
- Body: 2 rows, no header edit, no order with other kits. First kit that turns a toolchain_library row into compiled code (catalog_edits.py, LIBSIG_RETIRE.tsv).
