# run cur (agent NFB22, 2026-12-09): SalSw wave step 04 -- the play-cursor slot pair 0x00C3F510 / 0x00C5A250 onto their SDK selves

TABLE_CHANGES and HAND_TABLE_CHANGES are both empty. No T3 line is set aside. Independent of runs flipb and srcv.

2 rows, both ACCEPT; no header change; tests unchanged. Base: wt_BEH69 = main at 77221f97a0; orig/ and head/payload.json equal main.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C3F510 | `?GetDataSize@CVtable_012b5c60@@QAEJXZ` | `?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ` | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C5A250 | `?SeekBytes@CSoftwareVoice@@UAEXK@Z` | `?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z` | RELOCATION_MATCH PASS / PASS |

- **Names:** the SDK object SalSwBaseVoice.obj defines both public virtuals; the SDK class declares GetPlayCursor then SetPlayCursor, and
  retail has the two bodies at slots 13 and 14 of the four software voice vtables (0x012B5C60 / 5CD0 / 5D70 / 8AE0). The bodies fit: slot 13
  returns the play buffer's read position in bytes (plus the loop start when the play buffer is not the source data), slot 14 rewinds the
  play buffer and removes cursor / object-size objects. DESCRIPTIVE_NAMES: two lines, basis one-source:gamecoda-sdk (0x00C5A250's replaces
  its style line).
- **Sources:** both on engine/CSalSwBaseVoice.h with existing opt-ins (0x00C3F510 adds FABLE_RETAIL_CSALSWBUFFER_CURSOR_PORT30 for
  GetReadPos). Their callees are not in the cut and keep the spellings these rows bind today, through row-local views:
  `?Reset@CAudioRingBuffer@@QAEXXZ` (0x00C5CEB0, its own cut with this row as binder) and `?GetDescriptor@COwner@@QAEPAUCDescriptor@@XZ`
  (0x00C3C4A0, four spellings, F-NFB22-3). So no table line moves.
- **Cut (R-NFB4-2):** neither address has a code reference or a binding as a target; only the vtable slots reference them, and no landed
  vftable emitter binds those slots by name.
- **Tables:** SELF_SYMBOLS 2; relabel 2 (CSalSwBaseVoice::SetPlayCursor / GetPlayCursor); EXPECTED_MOVES 00c3f510 standin ->
  agree_descriptive (00c5a250 stays agree_descriptive).
- **Gates (evidence/):** grades head / new / after ns + strict; relsym 0 problems; pk against main 0 NEQ (NOADDR inline accessors only);
  witness control 2 of 2, derive 0 missing (the other_spelling pair on 0x00C3C4A0 predates the run); tracker on a fresh before with the
  descriptive lines applied; purity genuine; passchk unchanged tests; lcrest PASS.
