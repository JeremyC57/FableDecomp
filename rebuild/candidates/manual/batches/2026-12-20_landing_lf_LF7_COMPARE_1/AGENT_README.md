# LF7_COMPARE_1: CTCCameraPointScriptedSpline::HasMessage calls the PDB-named CBasicString<char>::Compare through fable_string.h instead of a same-TU strong stand-in copy (rule 3 (b) pilot)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF7_COMPARE_1.tsv`, `logs/edits.patch`). Built at 541e10c895. Gated at 541e10c895: `KIT_LF7_COMPARE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0075D2B0 (self unchanged): its call to 0x00411570 binds `?Compare@?$CBasicString@D@@KIJPBD0@Z` (was `?Compare_00411570@@YIJPBD0@Z`).

**Headers.** None changed. The row now includes the shared fable_string.h (FABLE_RETAIL_CCHARSTRING) with the existing guarded body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) in place of its local CCharString / CCharStringData model and its local strong `long __fastcall Compare_00411570(const char*, const char*)`.

**Homes:** 0x00411570 CBasicString<char>::Compare (`?Compare@?$CBasicString@D@@KIJPBD0@Z`), form rule 3 (b): the body in a guarded header opt-in (fable_string.h FABLE_RETAIL_CBASICSTRING_COMPARE_BODY); the home row emits it by explicit instantiation (pick-any, unchanged by this kit). Copies retired: 1 (0x0075D2B0's strong same-TU stand-in `?Compare_00411570@@YIJPBD0@Z`, 40 bytes). The row's new pick-any copy of the home spelling is comdat_cmp IDENTICAL to the home object's (bytes and relocations, `relocs 0 0 same`).
**Why the body stays visible.** VC7.1 must see Compare's body to know the call writes no memory (the message's string block stays in edi across the call; retail 0x0075D2B0). The stand-in was a strong external definition of a made-up spelling under `#pragma auto_inline(off)`; the header opt-in gives the same knowledge with the PDB spelling, as an inline template member (pick-any COMDAT).
**Proof.** Row grade RELOCATION_MATCH before and after; leafeq of `?HasMessage@CTCCameraPointScriptedSpline@@QAE_NABVCCharString@@@Z` HEAD v new with the one map line `?Compare_00411570@@YIJPBD0@Z -> ?Compare@?$CBasicString@D@@KIJPBD0@Z`: PASS (110 bytes, 3 relocations). New pick-any COMDATs from the shared header: ??8?$CBasicString@D@@QBE_NABV0@@Z (EQ 0x004A93C0) and ??_GCCharString@@QAEPAXI@Z (EQ to the retail copies, from the header class's explicit destructor call in the list erase).
**Pilot scope.** One of the 34 strong definers of `?Compare_00411570@@YIJPBD0@Z` (41 census referencers). The other 33 definers and the declaring referencers keep the stand-in until main rules on scaling this form; they still resolve it among themselves.
**Ownership.** link_first ownership; LF7 (successor of LF5, merged LF1 / LF3 collision queue).

**Link items cleared (1).** group-1 collision on the made-up stand-in `?Compare_00411570@@YIJPBD0@Z` (34 strong definers at HEAD): this row stops defining it and binds the PDB spelling of 0x00411570.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCCameraPointScriptedSpline::HasMessage calls the PDB-named CBasicString<char>::Compare through fable_string.h instead of a same-TU strong stand-in copy (rule 3 (b) pilot), 1 rows, 0 tracker moves (LF3 kit LF7_COMPARE_1)`
- Body: `CTCCameraPointScriptedSpline::HasMessage (0x0075D2B0) now includes fable_string.h with the Compare body opt-in and calls ?Compare@?$CBasicString@D@@KIJPBD0@Z (0x00411570) instead of defining a strong made-up stand-in copy; one rule 3 (b) home change pilot row. Built at 541e10c895: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
