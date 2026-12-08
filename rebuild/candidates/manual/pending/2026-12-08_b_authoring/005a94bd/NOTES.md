# 0x005A94BD CTCInventoryTrade::OpenInventory -- B12A run 3 notes
- Start: differ/005a94bd.cpp (handSND2, DIFFER(1488v1482)). Ported: local `class CThingPlayerCreature : public CThing {}` replaced by
  engine/CThingPlayerCreature.h (+ CTHINGPHYSICAL/GAMEOBJECT/CREATUREBASE/PLAYERCREATURE); the row-local noinline explicit
  specialisation of vector<CComponent*>::push_back replaced by the shared FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE (v/a1.cpp).
- a1 DIFFER(1488v1482) hunks=75; a2 (+ STLP_VECTOR_ERASE_NOINLINE in place of ERASE_OUTOFLINE) DIFFER(1488v1482), same bytes. 2 grades.
- Residue (cmp.py <obj> swap hides the esi/edi colouring): (1) this=edi / pMenu=esi (retail this=esi / pMenu=edi); c2prio (prio_a2*.txt):
  pMenu 74 key 473, this 72 key 7 -- `this` needs +3 net; (2) the buyable erase loop is entered with a duplicated pre-test (retail
  `mov edi,[ebp-30h]; jmp test`); (3) const-0 ebx starts at the `highlighted > 0` compare (retail `test eax,eax; jle`, xor ebx later).
- a3 (for-scope spelling `if (false) {} else for` on the four erase loops, as landed sibling 0x005ACEDA): DIFFER(1488v1482), same
  residue. 3 grades total (count_grades.py).
- Probe-only (c2prio, not grades): a3 pMenu 74 / this 72 (unchanged); p1 (pMenu = 0 before `highlighted`) pMenu 70 / this 65 (worse);
  p2 (pMenu uninitialised, `pMenu = 0` in the AddCloseInventoryEvent arm) 74 / 72. `.Get()` spelling of the normal-shop tests (a4)
  does not compile against today's CDefPointer.
- Per-block shares (prio_a2b.txt): pMenu gains in the tail (block 103 +24, block 106 +36) and the four defs (+3/+4 each); `this`
  loses ~1-5 per block across ~60 erase-loop blocks it is live through. Retail's loops are byte-identical to ours, so the gap is
  not in the loops; no lever found yet. Untried: reshaping the barber / tattoo / title / normal chain (e.g. `!IsTitleShop()` arm
  first), which changes the block list feeding K, and checking whether fixing the loop entry (residue 2) alone moves `this` by 3.
- Resume: best source v/a1.cpp (= a3 without the for-scope spelling; both same bytes). cmp.py <obj> swap shows the residue.
