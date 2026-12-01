# HP37 landing (2026-12-01): F-HP36-1, the three remaining CreateCRC callers of CalcCRC (0x00A5F6A0, 0x00A62580, 0x00A63890)

Hand-back: `pending/2026-12-01_hp37_handback/UNITS/hp37_u5`. agree_pdb 32,652 -> 32,656 (the three rows rtti_identified -> agree_pdb;
0x00A00950 CalcCRC split_fixable -> agree_pdb: its last three `?Helper@C*BankStateBlock` stand-in bindings are deleted).

## Headers
- engine/CStreamingFontBankStateBlock.h `FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK` and engine/CFontBankStateBlock.h
  `FABLE_RETAIL_CFONTBANKSTATEBLOCK`: add-only opt-in branches deriving from CBankStateBlock (RTTI / FableWin), same layout as the generated
  models; the old branch's three asserts pinned with FABLE_STATIC_ASSERT_AT at their old lines.
- engine/CShaderBankStateBlock.h: new header (FableWin / RTTI), sizeof 0xC asserted.

## Coordinator checks
- Includers: the three headers reach one landed row outside the unit, 0x00A5EE20; graded with HEAD's headers and with the overlay: MATCH
  both, row and test objects SYMS_EQUAL / SECTIONS_EQUAL.
- land_all: pre, lander 3 landed / 0 held, multi-target 21 -> 21, tracker exactly the 4 expected moves, pk clean, witness clean.
- HP37 departure (stated): its EXPECT.txt was written after its tracker run; the landing's own EXPECTED_MOVES were stated before land_all.

## Correction (RHP37-3, after landing)
HP37 reported after the landing that the new engine/CShaderBankStateBlock.h adds a strict SHARED_HEADER_AVAILABLE warn to six landed rows
outside the unit that keep a row-local CShaderBankStateBlock model (they do not include the header, so the includer and equiv proofs could
not see it); 0x00B50C60 moves strict RELOCATION_MATCH -> HEADER_POLICY. Bytes and tracker unchanged. Booked as debt (hand-back DEBT.tsv),
HEADER_QUEUE item for the four class / CShaderDataBank rows and 0x00B24690, HOLDS for 0x00B50C60's identity.
