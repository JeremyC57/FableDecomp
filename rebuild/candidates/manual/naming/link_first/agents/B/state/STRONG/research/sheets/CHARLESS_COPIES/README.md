# CHARLESS_COPIES: 33 landed objects hold a copy of CCharString::operator< that differs from the exe's 0x0042A990

Source: B7, from the objects at FullDecomp, for kit B_CHARLESS_1 (new row 0x0042A990, 39 bytes, header inline). A accepted the copies as pre-existing (2026-12-23) on
condition that they are cured later. File: COPIES_TO_CURE.tsv, the two rows whose code refers to the copy first (0x00490BE0, 0x00CBFB7D).

- 7 rows use the shared fable_string.h; the body ends in a call instead of the home's tail jump, because the row is size-optimised. Cure to try: operator< declared only
  (one line). It is known not to work for 0x00CBFB7D.
- 26 rows have a CCharString class of their own and need the port to the shared header first. 0x0047547D 0x004754C6 0x00475D07 0x00475D50 also write out the base compare.
- All 33 stand before 0x0042A990 in catalog order. The first definer of all, 0x0042D131, is identical to the home, so a link in catalog order takes the right body.
- A later kit that makes one of these copies referred to cures it in the same kit.
