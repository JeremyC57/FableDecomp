# Landing DEF52 (2026-12-07): the EBOOL `??_G` respell with its five definers, and the CActionParam inline-dtor ports

Four runs land (25 rows), with 1 tracker move.

| record | rows | kind |
|---|---|---|
| this (eb) | 0x0047CEF3 respelt from the unscoped `??_GCActionParam@@UAEPAXI@Z` to FableWin's `??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z` (one PDB; RTTI 0x012366FC slot 0), on engine/NUISystem_CActionParamEBOOL.h with the add-only `FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR` (both PDBs: user-declared public virtual dtor). The five landed definers of the EBOOL `??_G` define the opt-in, and their copies go NEQ → EQ at 0x0047CEF3: 0x004804DE, 0x004830A1, 0x0058AF10, 0x005C47D5, 0x005C3E91 | respell + port x5 |
| `..._oc` | Q50-2 precondition (a): the 4 out-of-line `??_G` copies now have the inline `/O2` shape. 0x00535AB0 / 0x00535AC0 / 0x0054DF50 make their row-local `~CActionParam` inline; 0x00544D20 moves onto the shared ULONG header | port x4 |
| `..._bp` | 0x005A3E47 / 0x005A79E6 ConstructBuyActionsList(PC): DEF50's held/bp recipe plus an include-only engine/CThingPlayerCreature.h (Q51-2). Strict goes HEADER_POLICY → PASS, vtgate2 BAD → OK; 6 copies per object go NEQ → EQ | port x2 |
| `..._od` | Q50-2 precondition (c): 13 rows already on the shared headers each define the existing SLONG / State / ULONG inline-dtor opt-in. Leaves unchanged | port x13 |

## Rulings
1. **Q52-2 (advisor decision, 2026-12-07): Q50-2 condition 1 becomes reachability.** It replaces Q51-4's "leaf relocates to `??_7X`, same X",
   which was too narrow: a leaf that builds a derived object never relocates to the base vftable.
   - A copy qualifies when it is reachable by relocations inside its own object from a retail-verified root.
     - The root is the matched leaf, or another function in that object that pk reports EQ at its own bound address. Unverified scaffolding
       does not count.
     - Each intermediate `??_GY` in the chain is itself EQ at its bound address or already on RETAIL_DISCARDED.tsv. So the derived classes are
       bound first and the base last.
   - (a) The 12 chain copies qualify, with the whole chain recorded per copy. `??_GCActionParamString` has no bound address yet, so
     0x0054DF50 / 0x0055B040 / 0x0055FEC0 wait until it does.
   - (b) The 5 objects whose leaf references no vftable are decided per object: find the function that holds the vftable relocation. For the
     0x00535AB0 / 0x00535AC0 thunks, pk must report the embedded 0x005334A0 body EQ. If no EQ function holds it, the row stops emitting the copy
     or holds that symbol.
2. **F52-6 (advisor): a vftable slot that relocates to the weak alias `??_EX` counts as slot → `??_GX`.** The classifier reads `??_EX`'s
   weak-external record in that object and confirms its default is that object's `??_GX`; it does not infer this from the name.
3. **Q52-3 (advisor): yes, one exempt shape per (symbol, proven flag set).** Conditions 1 and 3 still apply. 0x0047E196's frame-pointer
   copies are exempt only if both hold:
   - another copy in its object is EQ at its bound address only under `/O1 /Oy-` (name DEF50's three);
   - a shared-header TU compiled with those flags reproduces d7f26ae05d81 / 6e2bea93edfa under symeq.
   A mismatch holds the binding.
4. **Q52-1 (advisor): yes, oc lands.** This is not R57-3 itself, which covers respells, but the same parity: HEAD fails strict on the same
   classes.
   - HEAD's warnings (head_vland.log): 0x00535AB0 / 0x00535AC0 C2DVector, CObserver, CRGBColour; 0x0054DF50 CDefPointer, CHoverable,
     CIVCountedPointeeBase, CObserver; od's 0x0058807D CThingPlayerCreature.
   - The port onto engine/NUISystem_CComponent.h is queued.
5. **Q52-4 (advisor): split.**
   - 0x0056AD40: no pull. nf383 says "when next touched", and this touches it, so it lands with `RELEASEDATA_DECL_ONLY` or waits.
   - 0x0058578B: nf391 may be pulled and restored if pk shows the list-iterator copies it names are identical in HEAD and new.
6. **bp's pk FAIL is R42-2 debt (as R50-3).** The two `CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound` copies per object were NEQ at HEAD
   (64 bytes, retail 60) and are still NEQ (61); never EQ → NEQ. Each object goes from 5 EQ to 11. The witness and rename stages then ran
   alone: 2 / 2, control 3 / 3.

## Coordinator checks
- The EBOOL header is unchanged since the agent's worktree, and add-only apart from one static assert pinned at its old line. No source
  changed since the worktree names CActionParam or includes CThingPlayerCreature.h.
- eb lands whole (6 / 6), as its binding needs. The EBOOL header's two includers outside eb, 0x0041E6D3 and 0x00449980, compile SAME with
  HEAD header v new header at one path (`coordinator/EBOOL_INCLUDERS_ONE_PATH.txt`). DEF52's census covers the rest: no object becomes newly NEQ.
- oc / od, by symeq on the 17 landed objects: every CActionParam-family `??_G` copy is one of two shapes, `/O2` 47f4026e5097 (retail
  0x0054A480's form) or `/Os` b74d9e1c349c (`../..._od/coordinator/SYMEQ_AND_PARITY.txt`). pk reports these copies NOADDR while their spellings
  are unbound, so symeq is the proof.
- land_check: pre PASS; land 6 / 4 / 2 / 13, 0 held; pk OK on eb, oc, od (each NEQ line also NEQ in HEAD's object); witness OK on all four.
- Derived lines: 16 `??_E` slot lines, none applied. od's one hand line, `_Rb_tree<long, pair<const long, CComponent*>>::_M_erase` at
  0x00592BCE, is skipped: it conflicts with that address's made-up self `?BuildTreeArray@@` and its made-up `?_M_erase@CRbTree@@` binding
  (queued).
- Tracker: exactly 1 move, 0x0047CEF3 agree_std → agree_pdb. agree_pdb is now 34,095.
- F52-4: DEF51's text says 0x0054B4B0's leaf stores `??_7CActionParam`. It does not: it relocates only to the Float and SLONG vftables.

## Held, and open (`PRIORITY def53`)
- **The Q50-2 binding**, last, under rulings 1 to 3. `held_bind/BLOCKERS.txt` lists every copy. Before it:
  - the out-of-line copies left in 0x004804DE, 0x004830A1 and 0x0058AF10 (od's recipe);
  - `??_GCActionParamString` bound;
  - the census widened to every tree (F52-8).
- 0x0056AD40 (with `RELEASEDATA_DECL_ONLY`) and 0x0058578B (nf391 pull, if pk-identical): ruling 5.
- The CTCFishing.h port, the four Q50-1 opt-out re-ports, the 53 flattened sources, F49-5, 0x004292C0, and the C-pragma probe.
- The NUISystem_CComponent.h port of oc's three rows.
- 0x00592BCE's self and its STLport `_M_erase` binding.
