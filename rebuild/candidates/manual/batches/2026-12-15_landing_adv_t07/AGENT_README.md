# Advisor kit t07: 0x00C2E2B0 CBankProcessor::AddDriver respelt onto the shared libpk headers (SetMinDist / SetMaxDist, not SetLoopStart / SetLoopEnd)

Staged and gated; nothing landed. In-place respell of one landed row and its test (OWNERS.tsv); 11 table lines respelt or dropped; no new
row. Kit form of t04 (g62's `land_check.sh` plus step 7c, rename equality). Audit lines: `../t03/TWO_NAMES_ONE_ADDRESS.tsv`
(SetLoopEnd / SetLoopStart, verdict WITNESS_WRONG), asked for by the coordinator (2026-12-15).

## Finding
t01's census would have added `?SetLoopEnd@CSoundPlayParameters@@QAEXI@Z -> 00c1bba0` and `?SetLoopStart@...@QAEXI@Z -> 00c1bb80`
(witness 0x00C2E2B0), addresses the table already binds as SetMaxDist / SetMinDist(float). Two names at one address; retail decides it:
- **Callee bodies:** 0x00C1BB80 and 0x00C1BBA0 each pass their dword argument to 0x00C1BA20, which loads it with `fld dword ptr [esp+4]`,
  scales it and calls _ftol into the word at +0x10 / +0x12. The argument is a float (M), not an unsigned (I).
- **Other call sites:** the landed CSoundPlayParameterOverride::ApplyTo 0x00C20580 calls them `SetMinDist(GetMinDist())` /
  `SetMaxDist(GetMaxDist())`, and CSoundTemplateRecord::FillPlayParameters 0x00C35770 passes its float MinDist / MaxDist.
- **0x00C2E2B0's own bytes:** it pushes the record dwords +0x24 / +0x28 raw. That is VC7.1's pass of a float lvalue, so the
  record fields are the float min / max distances (flag bits 0x10 / 0x20), as `libpk/CBankProcessor.h`'s SDriverRecord already spells them
  under FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33.
The same row's local model also named eight other setters at addresses that already have a different name in the table and in
`libpk/CSoundPlayParameters.h` (SetVolume = SetGain 0x00C1BB20, SetPan = SetPitchVar 0x00C1BB60, SetDelay = SetLoopCount 0x00C1BBD0,
SetFadeIn = SetGainSendFaders 0x00C1BBE0, SetGroup(ushort) = SetPitchSendFaders 0x00C1BBF0, SetCategory = SetGroup(uint) 0x00C1BC00,
SetLooped = SetInterruptable 0x00C1BC10, SetFrequencyScale = SetProbability 0x00C1BC70). It also named its two maps differently from
their owners' own selves (Get@CSampleMap = the landed ?Get@CIndexMap_00c3b160@@QAEPAXK@Z, Add@CDriverMap = ?Add@CIndexMap_00c3ab50@@...)
and spelt the host's CreateDriver with void pointers (the landed owner 0x00C0E870 spells CDriver* / CSample*). libpk has no PDB, so these
names are all descriptive. The kit moves the row onto the names its callees already have, one name per address.

## Change
- **Row source:** the body is the Codex pass 33 unit `2026-12-14_codex_pass33_return/respell/00c2e2b0` (read as text, no script run). It
  includes `libpk/CSoundPlayParameterOverride.h` and `libpk/CBankProcessor.h` with their pass 23/31/32/33 opt-ins, and its local model
  is gone. The landed header comment is kept, plus a paragraph on the respell.
- **Test:** the unit's test. It runs 16384 flag and option combinations and checks every setter with its value.
- **Bytes:** unchanged. The object's 13 call relocations change names only (`RENAME.tsv`). Measured: `objeq_rename.py` HEAD v new
  object PASS (13 map lines, 4 sections, 27 symbols).
- **Table (`TABLE_CHANGES.tsv`):**
  - 2 `replace` lines, Get / Add onto the owners' selves; no table line had those spellings.
  - 9 `delete` lines of witness 0x00C2E2B0, where the new spelling already binds the same target (witness 0x00C20580 / 0x00C16310).
  - SetLoopEnd / SetLoopStart were never in the table, so after this kit t01's census no longer holds them.

## Gates (`land_check.sh`, last line `T07_GATES_PASS`)
As t04, plus the residual-binder census (3b) for the 11 replaced or deleted symbols. `RESIDUAL_OK.tsv` lists each hit that is a different
overload or another class's model, with its reason. Results: `logs/land_check.log`.

## Landing
Independent of t01 / t02: t01 adds no line of witness 0x00C2E2B0. Same lander call as t04 with `t07`.
