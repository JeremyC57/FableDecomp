# Landing nf496 b2 (2026-11-29): the GameCODA SDK names of 0x00C6B3A0 / 0x00C6B5D0

- 0x00C6B3A0 becomes `_salFrameIntToFloat`. 0x00C6B5D0 becomes `_salFrameIntToFloatInplace`, as one unit with its caller 0x00C546E0
  (its stand-in `ResetDecoder` call is respelled; 1 table replace line, misses 0).
- **Coordinator check:** an llvm-nm dump of the SDK's CODAApi.lib member .\Release\SalFrame.obj defines exactly these four, with the
  landed spellings: `_salFrameFloatToInt`, `_salFrameFloatToIntInplace`, `_salFrameIntToFloat`, `_salFrameIntToFloatInplace`.
  Both new names are registered one-source:gamecoda-sdk.
- **Lead:** the same object names the 13-byte 0x00C6B240 `?sal_round@@YAHM@Z`, a file-local static (`t`). It is landed as extern
  `_FtoL`, which is why the owner 0x00C6B490 and the row 0x00C6B240 both define `_FtoL` strongly.
- **Purity:** HEAD v new unchanged (retail_asm, retail_asm, genuine).
- **R496-7 (accepted):** name_gate on 0x00C546E0 counts 6 -> 7, but after landing it reads 5, a subset of HEAD's 6. The gate used here
  is 0 new splits per address, and 0x00C6B5D0 leaves OPEN.tsv.
- The first land_scripted run held all 3 rows: the coordinator's own open COORDINATION_CLAIMS line for NF496 named the addresses. The
  claim was closed and the batch rerun; 3 landed.
