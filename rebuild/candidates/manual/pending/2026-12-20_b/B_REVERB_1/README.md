# B_REVERB_1: the 16 kernels of the reverb's two kernel classes take their GameCODA names, and both class tables are proven

Account B link-first kit (B7, first of three reverb kits). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_REVERB_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at d0558636c3. Gated at c04692b9ee.

**Problem.** The reverb library's kernel classes stood under two descriptive classes, CDspOps and CMixKernelsSSE, and a third, CVtable_012bf1f4, for the constructor. So the object of 0x00C74360 held a class table with names that no other object could bind, and `CReverbFnsSSE::ApplyFilterOrder2_quad` 0x00C88E60, called by 0x00C75CE0, could not be linked.

**Ground.** GameCODA SDK 2.10, CODAApi.lib. ReverbFns_SSE.obj holds both tables, and their relocations name every slot. Retail's tables have the same nine slots:

| Slot | CReverbFns, 0x012BF02C | CReverbFnsSSE, 0x012BF1F4 | Name in both classes |
|---|---|---|---|
| 0 | 0x00C73FB0 | 0x00C88A40 | Type; returns 0 and 1, the values of `eReverb_Float` and `eReverb_SSE` |
| 1 | 0x00C74130 | 0x00C88BF0 | ScaleSamples(float*, const float*, float, float, unsigned int) |
| 2 | 0x00C740B0 | 0x00C88B20 | ScaleSamples(float*, float, float, unsigned int) |
| 3 | 0x00C74030 | 0x00C88AB0 | ScaleSamples(float*, const float*, float, unsigned int) |
| 4 | 0x00C73FC0 | 0x00C88A50 | ScaleSamples(float*, float, unsigned int) |
| 5 | 0x00C741C0 | 0x00C88CD0 | AddSamples |
| 6 | 0x00C742C0 | 0x00C88D80 | ScaleAddSamples(float*, const float*, float, float, unsigned int) |
| 7 | 0x00C74230 | 0x00C88D10 | ScaleAddSamples(float*, const float*, float, unsigned int) |
| 8 | 0x00C76880 | 0x00C76880 | ApplyFilterOrder2; has the name already, not in this kit |

Other rows:
- 0x00C763C0 and 0x00C763D0 are the classes' `operator new` and `operator delete` (ReverbFns.obj).
- 0x00C88A30 is the constructor of CReverbFnsSSE.
- 0x012167D0 is the unwind funclet of 0x00C74360; it follows with the call to `operator delete`, and its comment names the right parent.
- 0x00C74360 `CreateSharedOps` creates one of the two classes; 0x00C74450 and 0x00C74480 delete it. These three keep their own names until B_REVERB_2.

All rows now use the shared engine/CReverbFns.h and engine/CReverbFnsSSE.h. The code of the kernels is unchanged; `count` becomes `unsigned int`, as in the SDK.

**Not closed by this kit.** `CReverbFnsSSE::ApplyFilterOrder2_quad` 0x00C88E60 is a landed library row (grade toolchain_library) without a body in our source; the link has to supply it from ReverbFns_SSE.obj. That object also defines the constructor and the eight kernels of CReverbFnsSSE, which are rows of this kit and carry the same names now.

**Names.** One source, the SDK (`one-source:gamecoda-sdk` in DESCRIPTIVE.tsv). 0x00C73FB0, 0x00C88A40 and 0x00C763C0 were generated link-only stand-ins; their comments said that the SDK had no name, which is corrected.

**Header.** engine/CReverbFnsSSE.h: add-only opt-in `FABLE_RETAIL_CREVERBFNSSSE_CTOR_DECL`, off by default. It declares the constructor, which retail keeps out of line.

**Class tables.** `??_7CReverbFns@@6B@` = 0x012BF02C and `??_7CReverbFnsSSE@@6B@` = 0x012BF1F4, nine slots each, all right. Both addresses were bound as class tables at HEAD, under the old class names. The two old tables are gone (VT_GONE.tsv).

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder. `_Forward`, the old name of 0x00C763D0, stays with the other rows that have it. LEFT.tsv is empty.

**Copies.** `logs/ALLCOPIES.txt`. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Homes.** No home changes between strong and pick-any.

**EXPECTED_MOVES (6).**
- generated_linkonly to agree_descriptive: 0x00C73FB0, 0x00C88A40.
- split_unknown to agree_descriptive: 0x00C763C0, 0x00C763D0.
- standin to agree_descriptive: 0x00C88A30, 0x012BF1F4.
Nothing gets worse.

**Tests.** Unchanged (`logs/kit_tests.log`). None includes its row.

## Landing

- Queue subject: land: B_REVERB_1, the 16 reverb kernels of CReverbFns and CReverbFnsSSE take their GameCODA names, 23 rows
- Body: 23 rows, two class tables proven slot by slot, one add-only header opt-in. B_REVERB_2 and B_REVERB_3 follow.
