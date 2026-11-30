# NF532 landing (2026-11-30): the five CGenericVar `Init` slot selves (I1) and three CCreatureAction ctors (P6c)

The hand-back is in `pending/2026-11-30_nf532_handback/`, and rulings NF532-1..4 are in BRIEF_NF_BATCH.md. `../2026-11-30_landing_nf532_p6c/`
is the same landing.
- **Result:** 8 rows. agree_pdb 32,148 -> 32,156. Landed with `land_all.sh` (second run; see "Held at landing").

## The rows
- **I1 (5 rows):** 0x009EA210 (QAE self) and 0x009EA1F0 / 0x009EA1D0 / 0x009EA1B0 / 0x009EA190 (`FableGenericVar_` stand-ins) ->
  `?Init@CGenericVar@@UAEX{ABVCCharString@@,AB_N,ABK,ABJ,ABM}@Z`, on `engine/CGenericVar.h`. All five names are in a PDB set.
  - Each overload was matched to its `??_7CGenericVar@@6B@` slot (1-5) from its own body: the offset it stores to, the member there and
    the Type tag. This agrees with the slot reader's order.
  - HAND: 5 slot adds witnessed by 0x009EA230 (NF529-2's pairs).
- **P6c (3 rows):** the ctors 0x00739A00 CCreatureAction_BlockBroken, 0x00976FC0 CCreatureAction_JackShotNear and 0x00977060
  CCreatureAction_JackShotFar, onto their class headers. The pointer parameters become the PDB's references (R489-3).
  - The bodies never null-test, reassign or index the parameters.
  - No table line binds the old pointer spellings; the callers 0x00734C60 / 0x00975BB0 already bind the reference spellings.
  - TABLE: 8 slot adds witnessed by these rows. Each is in a PDB set and equals its target's self (0x008559E0 Initialise: only
    BlockBroken's vftable, slot 12).
- **Held at landing:**
  - **0x0056E2F0** (NF532-3, RHP5-9): NF529's 0x0056E3E0 / 0x0069DF50 emit a 30-byte pick-any copy of its new self against retail's 49.
  - **Unit 00764f70** (0x00764F70 + 0x007650D0, NF532-4): 0x007650D0's harness gains a 40-byte pick-any `??0CTrack@NShape@@QAE@AAV...`.
    That copy would become the only definer of the spelling binder 0x007624E0 binds to 0x00761F40 (retail 208 bytes). The first
    land_all run landed it (LAND_ALL_OK, 11 moves, 32,159), then was reverted before commit.
  - Both go to NF534 (item 0).
- **Not folds:** the P3 sample gave 0 of 5 (F532-10, F532-11).

## Checks
- **land_all.sh (run 2):** pre OK on both runs; land 5 + 3, 0 held; multi-target 21 -> 21; HAND 5 slot adds, misses 0.
- **Tracker:** against NF531's post rec dump. Exactly the 8 expected moves, giving agree_pdb 32,156.
- **pk:** 0 leaf-referenced NEQ in all 8 objects. Every gained copy reads NOADDR (no table line binds it), checked against NF532-4.
- **Re-witness (slot reader):** 0 missing pairs. I1 control 6 of 6 (5 through a slot); P6c 11 of 11 (8 through a slot). P6c's derive
  has 12 not-applied other-spelling slot adds (RHP25-5).
- **Tests:** the five Init HEAD tests are self-contained models (DEBT); the P6c tests do not name the old spellings.
- **T3:** none pulled. nf306 (0x005E0280) names 0x008571A0 only as a binder, and P6c adds a slot line to it without editing it.
