# Kit P4B_R21D (respell_batch.py): C5 `vector::_M_fill_insert` takes its public (`Q`) spelling in 8 resize binders

Agent B, PLAN5 round 21: brief item 3 (C5 std_key_letters), applying coordinator ruling 21 (a). Editor `logs/acc21d.py`, kit input
`logs/K.tsv`, respell_batch prep / build.

## Rows and evidence
At each address the self row defines `vector<T>::_M_fill_insert` as public (`Q`), and its one binder (the `resize` row that calls it)
declares it protected (`I`) in its own local vector model.
- **Ruling 21 (a):** the canonical letter is `Q`. Three things support it:
  - the default branch of `stlport/fable_containers.h` declares it public;
  - the census has 153 `Q` binding lines against 21 `I`;
  - STLport 4.6's `_vector.h` declares it public, beside `insert(pos, n, x)`.
- **The edit:** each binder's protected declaration is wrapped in `public:` ... `protected:`. Access does not change code, so each owner is
  object-equal under the rename map (7c). No self changes.
- **Targets (binder):** 0x00680F70 (0x00681340), 0x006B8050 (0x006B81F0), 0x0086CEB0 (0x0086D900), 0x0086FD20 (0x00870040),
  0x009B6460 (0x009B8350), 0x00A397D0 (0x00A39AE0), 0x00B4A2C0 (0x00B4A4C0), 0x00B8F4E0 (0x00B8F780).
- DECISIONS.tsv: basis std; decisions_check passes all 8.
- **LEFT (respell_batch LEFT.tsv, 5):** the new object still holds the `I` spelling, from a second model or an out-of-class definition the
  editor does not touch. These are 0x0075BB00, 0x0076B950, 0x0081CE50, 0x008F6C90 and 0x00B83B00 (binders 0x0075C040, 0x0076BF80,
  0x0081D9F0, 0x008F6E30, 0x00B83FC0).

## Tracker moves: EXPECTED_MOVES.tsv
8 split_unknown -> agree_std. Dry run `$S/p4b/dry21.sh` with DRYREC = the 8 addresses: moves 8, gain_spelling 0. The build's own tracker
check matches.

## Gate
Gated at 9452c58439: `KIT_P4B_R21D_GATES_PASS` (217 s, `logs/gate.log`).
- Step 5: pk_all NEQ 0.
- Step 6b: 0 new selves.
- Step 7b: owner link LNK2005 / LNK1169 0.
- Step 8: moves 8 = expected 8, with 0 gains outside it.
- T3: lines nf311 (0x00681340, 0x009B8350 port) and nf321 name owners of this kit for unrelated port debt. Those lines are unchanged:
  this kit fixes none and adds none.

## Landing
- **Queue subject:** `land: C5 vector::_M_fill_insert takes its public spelling in 8 resize binders (ruling 21a), 8 tracker moves (PLAN5 kit P4B_R21D)`
- Body: `Each binder's local vector model declared _M_fill_insert protected while its self row and the repo header declare it public (ruling 21a: header default branch, census 153 Q v 21 I, STLport 4.6 public section). The declaration becomes public; object-equal under the rename map.`
