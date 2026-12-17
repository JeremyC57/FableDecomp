# Kit P4B_R21B (respell_batch.py): C5 STLport access letters, 11 protected internals take their protected (`I`) spelling

Agent B, PLAN5 round 21 (brief item 3, C5 scope). Unit: C5_unknown_std_only, kind std_key_letters (assign/b). Tools: scope
`$S/p4b/r21/scope21.py`, letters split `r21/kl21.py`, editor `logs/acc21.py`, kit input `logs/K.tsv`, respell_batch prep / build.

## Rows and evidence
At each address the census has two spellings of one STLport internal that differ only in the access letter (`Q` public vs `I`
protected): the self row's local model and its one binder disagree. The fix makes the public one protected in the owner row's own local
template model: `protected:` before the declaration and `public:` after it. Access does not change code, so every row is
object-equal under the rename map (7c).
- `vector<T>::_M_insert_overflow` (7): 0x00478DD6, 0x0047A1E9 (self respelt); 0x004BB400, 0x009CB4E0, 0x009D7FC0, 0x00A14CB0, 0x00A21CB0,
  0x00CD3DCD (binders 0x004BB780, 0x009CB740, 0x009D6420, 0x00A14990, 0x00A22460, 0x00CD3E7B respelt).
- `list<T>::_M_create_node` 0x00463901 (binder 0x004638C8); `deque<T>::_M_reserve_map_at_back` 0x00493FA8 (self);
  `_Deque_base<T>::_M_initialize_map` 0x009137F0 (self).
- Two sources for the letter:
  1. STLport 4.6 declares all four members protected.
  2. The repo header that R7 makes canonical emits the protected spelling: `stlport/fable_containers.h` has `protected:` before
     `_M_insert_overflow` (default branch) and before `list::_M_create_node`, and `stlport/fable_deque.h` before `_M_initialize_map` and
     `_M_reserve_map_at_back`.
  - The census agrees: `I` / `Q` binding lines are 402 / 77 for `_M_insert_overflow`, 12 / 2 for `_M_create_node` and 3 / 0 for
    `_M_reserve_map_at_back`.
- DECISIONS.tsv: basis std; decisions_check passes all 11.

Left out on purpose (not in the kit):
- `vector::_M_fill_insert` (13 rows): the header's default branch declares it public, and the census has 153 `Q` against 21 `I`.
  The protected form is a per-TU opt-in only, so the canonical letter is not proven `I`.
- `vector::_M_allocate_and_copy` 0x0043212B / 0x006758B0: the default branch is public, and the census is 10 / 10.
- `_Rb_tree::_M_lower_bound` 0x005D84F2 / 0x0082F0D0: `A` against `Q`, not a protected letter.
- 6b: the new `I` self collides with a binder TU's own differing pick-any copy at 0x00709840 (0x007070D0), 0x00749420 (0x00749620),
  0x00A82380 (0x00A79930 / 0x00A79A30 / 0x00A83770) and 0x00A82480 (0x00A837E0). That is why these four are split; they stay LEFT.
- respell_batch LEFT.tsv (9): two are pk_all NEQ pick-any copies (0x00AD4E20 via 0x00ACA5F0, 0x00B29470 via 0x00B262C0). In seven the
  editor found no public in-class declaration (0x005196A0, 0x007CA250, 0x008F6BB0, 0x0098D240, 0x00A3D060, 0x00AD4D10, 0x00CDBDC0).

## Tracker moves: EXPECTED_MOVES.tsv
11 split_unknown -> agree_std. Dry run `$S/p4b/dry21.sh`, DRYREC = the 11 addresses: moves 11, gain_spelling 0. The build's own tracker
prediction (FINDINGS.tsv, 3 "predicted no move") undercounted the binder-side rows; the dry run and the gate's step 8 count 11.

## Gate
Gated at bc91b9b7cd (`$S/gate_slot.sh bash gate21.sh P4B_R21B OUT`): `KIT_P4B_R21B_GATES_PASS` (447 s, `logs/gate.log`).
- Step 5: pk_all NEQ 0; no-home copies gained 0.
- Step 6b: 4 new selves, 1 identical pick-any copy.
- Step 7b: owner link LNK2005 / LNK1169 0.
- Step 8: moves 11 = expected 11; 0 spelling gains outside it.
- No T3 lines added or fixed (no T3 line names these addresses).
- Shared row: 0x009D6420 (SHARED_ROWS lanes B,C) is an owner. No pending kit or plan5 decision names it.

## Landing
- **Queue subject:** `land: C5 STLport access letters, 11 protected internals (vector _M_insert_overflow, list _M_create_node, deque map members) take their protected spelling, 11 tracker moves (PLAN5 kit P4B_R21B)`
- Body: `Each address had a public and a protected spelling of one STLport internal from two rows' local models. STLport 4.6 and the repo's stlport headers (R7 canonical) declare these members protected, so the public declaration in the self or binder row becomes protected. Object-equal under the rename map; _M_fill_insert and _M_allocate_and_copy are left out because the header's default branch declares them public.`
