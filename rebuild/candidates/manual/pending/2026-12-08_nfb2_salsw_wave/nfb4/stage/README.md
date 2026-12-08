# NFB4 stage (cumulative overlay of the SalSw wave, R-NFB2-1 (a)) -- resume point

Overlay: no header change yet (every staged step so far uses existing opt-ins), so the cumulative overlay is the empty overlay
($A/x/emptyhdr) plus the staged rows below. FABLE_ROOT = wt_BEH69 at 2c631f2517.

| step | rows | state |
|---|---|---|
| 01_bufdef | 0x00C5CF00 Add, 0x00C5CF20 Remove, 0x00C5CFD0 ZeroChannel, 0x00C5CEA0 Invalidate (NFB2 held/bufstage, unchanged sources / tests) | regraded by NFB4: MATCH PASS strict + non-strict (evidence/GRADE_NFB4_*); its TABLE_CHANGES_STAGED.tsv deletes still apply only with the whole wave |
| 02 queue / source definers | 0x00C44320 Advance (+ 0x00C44270 RemoveBuffer, its caller 0x00C35A10), 0x00C35D10 GetPlayBuffer, 0x00C432F0 QueueCallback | not started |
| 03 statics + forced flips + ctor | 0x0143BF68 / 88 / 0x0143C5C0 / CBC0, 01224c00 / 01224be0 / 0122ae50 / 0122ae40, 0x00C5A2A0, 0x00C5A5B0, 0x00C5B1A0 (+ funclets), D-NFB1-1 | BLOCKED: the ctor port emits ??_7CSalSwBaseVoice and ??_7CSalBaseVoice comes with the base ctor; both fail the vftable gate at slots 2/3 (R-NFB4-1) and pull every slot function (CLOSURE.tsv, vtgate rows) |
| 04 public users, 05 voice rows, 06 H-NFB1-1 | as NFB2's order | not started (the voice rows' selves are moved early by runs/voice0) |

Next agent: get R-NFB4-1..4 decided, then do 02 (no vftable emitter in it), then the voice-class unit with the slot rows.
