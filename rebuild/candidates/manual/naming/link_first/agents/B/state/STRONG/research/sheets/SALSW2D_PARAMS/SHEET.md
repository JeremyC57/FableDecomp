# SALSW2D_PARAMS: the two helpers of CSalSw2DVoice::CalcParams (GameCODA SalSw2DVoice.obj)

## Names
- 00c5c980 ?SpeakerIdToChannel@CSalSw2DVoice@@CA?AW4ChanId@@W4CSPEAKERID@@@Z. GameCODA SDK CODAApiDbg.lib (private static of the class); caller 00c5ca60 maps CSPEAKERID to ChanId with it.
- 00c5c130 ?sal_levelToGain@@YAMH@Z. GameCODA SDK CODAApi.lib: SalSw2DVoice.obj has its own file static of this name; only callers 00c5ca60 (twice).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00c5c980 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALSW2D_PARAMS/src/00c5c980.cpp): thin row on 00c5ca60, which already defines the function under its real name.
- 00c5c130 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALSW2D_PARAMS/src/00c5c130.cpp): thin row on 00c5ca60 (ruling A, Option S).

## Settled: do not decide again
- Ruling A on 00c5c130: owner 00c5ca60, helper stays `static float sal_levelToGain(int)`, no code change. The binding line `sal_levelToGain | 00c5c130 | 00c5ca60` stays.
- The probe binds 00c54ae0 because it links the undefined name of a table line. In 00c5ca60 the name is a static defined in the object, so no linker looks for another. The probe needs a "static in the same object" rule, or the line will stay open after this kit.
- No PAR conflict: 00c54c10 (3D voice) binds 00c54ae0 and is not touched.

## Read or inferred
- SR12 graded the owner with each Leaf: both addresses match, 0 differing copies.
- The Retail-asm lines of 00c5c130 stay in its comments; the asm is LIBPK_POW10_BLOCK of libpk/Pow10.h in the owner.

STATUS: READY TO TRY (two thin texts). Both rows and 00c5ca60 are claimed.
