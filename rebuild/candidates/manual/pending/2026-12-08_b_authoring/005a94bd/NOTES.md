# Run 18 (B12A) -- not worked (coordinator order 2; advisor timebox): best v/c1.cpp DIFFER(1488v1482) 3 hunks unchanged, 0 grades this run.
- Runs 4-6 exhausted the evidenced levers (FableWin module 268 locals/order, accessors, for-scope macro); residues B (const-0 piece at the
  highlighted compare) and C (buyable preheader K=4) are allocator split/colouring outcomes. Coordinator decision: route to B12F or hold.

# Run 6 (B12A, 2026-12-08) -- best still v/c1.cpp DIFFER(1488v1482) 3 hunks (8 grades total)
- Baseline regrade c1 on today's headers: unchanged (3 hunks: B const-0 ebx at 005A9703, C buyable entry 005A982D, + reloc-only).
- No-block probe r5c checked at the two residue sites: B and C both persist -> the Inferred frame block is orthogonal to B/C.
- Residue B sibling evidence: xref 0x5BE284 / 0x5BCAE3 -> the PC sibling ConstructActualInventoryPC (landed, same spelling
  `long thing_def_index = GetHighlightedItem(); if (thing_def_index > 0) ...`) shows retail `xor edi,edi; cmp eax,edi; jle` at
  005AD026: the SAME spelling joins the zero web there. OpenInventory's retail keeps the compare out (test eax,eax). The only
  source difference between the two near that point is the local `plist = 0` (+ push_back by reference -> [ebp-10h] home) v the
  member PTop_Level_List. So B is an allocator split-piece boundary (c2prio --trace: const 0 split into ebx #79 / esi #63 / 6
  immediates; probe/c1trace.txt), not a spelling of the test. No evidenced lever found; recommend B12F route.
# Run 5 (B12A, 2026-12-08) -- best v/c1.cpp DIFFER(1488v1482) 3 hunks (same residue; 7 grades total)
- NEW evidence: FableWin.pdb module 268 (debug\tc_inventory_trade.obj; `llvm-pdbutil dump -symbols -modi 268` on the 4k repack, dump in
  fw_mod268.txt) gives OpenInventory's locals: function scope `this`, thing_def_index (long, = highlighted), plist (CComponent*, = pMenu),
  sellable, buyable, ptc_shop, all_items; barber block {name, {it, {phair_card_def}}}, tattoo block {name, {it, {ptattoo_def}}}, title
  block {name}, two normal-arm {it} blocks, tail {plist_real (NUISystem::CList*)}. Construction order in FableWin's code = sellable,
  buyable, all_items, ptc_shop (= the draft). c1 = b3 with these names: byte-neutral (graded).
- The PDB has NO block around buyable / all_items / ptc_shop / thing_def_index / plist (the draft's frame block). Probe r5c (block
  removed): 72 diff lines (frame 0x44). The block stays (needed for retail's frame; FableWin is a later build) -- doubt recorded.
- Probes (c2prio, not grades): q2 (thing_def_index declared uninitialised beside ptc_shop) / q3 (const long): no change. q4 (`>= 1`,
  not evidenced) fixes B only; C stays. The size gap (6 bytes) is all residue C (buyable loop entry pre-test 14 bytes v mov+jmp 8).

# Run 4 (B12A, 2026-12-08) -- best v/b3.cpp DIFFER(1488v1482) 3 hunks (was 75)
- **What moved it (75 -> 3 hunks):** FableWin.pdb's own OpenInventory (0x02310FF7; fwdis.py + the thunk-following namer fwname.py here)
  reads the hero through ?GetParentThing@CTCBase@@QAEAAVCThing@@XZ: `GetParentThing().GetPlayer().GetPControlledCreature()` instead of
  `ParentThing->GetPlayer()` raises `this` to priority 84 (was 72) over pMenu 74 -> this=esi / pMenu=edi as retail.
- Other FableWin-evidenced forms folded in (byte-neutral): `if (!GetBuildingThing()->GetTC(&pShop)) { FABLE_RETAIL_ASSERT_ARM(false); }`
  (FableWin ??$GetTC@VCTCShop@@ + DoErrorMessage arm); ResetInventoryTradeItems() via FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (Ego_r +
  FableWin name; landed ResetTradeLists binding of 0x0059D9AD is the made-up one -> NAME_FIXES.tsv); `.Get()` in the normal-shop tests
  (FableWin ?Get@?$CDefPointer@$$CBVCTattooDef / CHairCardDef; needs FABLE_RETAIL_CHAIRCARDDEF); the for-scope macro on all four loops
  (FableWin `xor eax,eax; je; jmp` before each). FableWin also has a dead `CList* = GFDebugPDynamicCast(pMenu,(CList*)0)` in the tail
  (no release code, no priority change; probe/plist.cpp, not kept).
- Residue (b3): (B) the const-0 ebx piece starts at the `highlighted > 0` compare (retail `test eax,eax`, xor ebx after the if). The
  diagnostic `>= 1` (probe e4; NOT evidenced, FableWin has `cmp [ebp-54h],0; jle`) gives retail's xor placement: the compare's zero joins
  the ebx piece in ours, not in retail. (C) buyable-loop init temp (#11) sits in block 58 with K=4 (the preheader also holds the hoisted
  const 1 / const 8) -> prio 16 > `it` 12 -> coloured eax -> the entry test is not identical to the bottom test -> no `jmp test`.
  The other three preheaders have K=2 (their consts land in a separate block).
- Probes (c2prio, not grades) that did NOT move B or C: CDefPointer Release POINTEE / COUNTREF; menu-name temporaries (e1: frame worse,
  so retail used named locals); `if (long h = ...)` (e2), `0 < h` (e3); pShop / highlighted / scope-block placements (va vd ve vf);
  unchecked GetTC (vg); loop-order swap (x1: the rotated loop is always the first normal-arm loop); `!IsTitleShop()` inversion (x2);
  while-form / no-macro buyable loop (d5 / d2); `pMenu = 0` in the normal arm (d6). SELFDELETING Release flips colouring but calls out.
- Next: find a source/header form that keeps const 1 / const 8 out of the buyable preheader block (K 4 -> 2) and keeps the compare out
  of the const-0 piece; both look like one IL detail between the title arm and the normal arm / around blocks 16-28.
- Tools: probe/run.sh, probe/bulk.sh (one-line B/C summary), shares.py (per-block prio shares), cmp.py (use without `swap` now).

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

## Next experiment (run 4 end; not run)
- Free checks against the FableWin listing before any grade: accessor calls the source spells as member reads, and the init order of the
  locals against the declaration order (these two closed 00ee3140's register / spill residue this run).
