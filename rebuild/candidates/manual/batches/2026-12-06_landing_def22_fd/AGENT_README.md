# runs/fd (DEF22): DEF19's held 0x0054E980 NUISystem::CViewport::FakeChildDying (slot 89; catalog stand-in CScrollingViewport::RemoveChild)

Row and test are DEF19's held/ port onto engine/NUISystem_CViewport.h (unchanged). **Lands after runs/er.** relabel.tsv: NUISystem::CViewport
FakeChildDying (the grade warns STANDIN_LEAF without it). Ruling 3's premise re-measured:
1. Owners: retail FakeChildDying calls __find 0x00535FE4 (landed, /Os, MATCH, its Leaf = the bound spelling) and inlines erase (memmove
   called directly). The erase COMDAT's owner 0x00485468 was landed under a vector<void*> stand-in that does not define the bound symbol:
   runs/er respells it (/Os, 35 bytes = retail, all 5 retail callers type vector<CComponent*>).
2. Census (evidence/CENSUS.tsv, 116 rows + 8 gate re-runs; recheck with catalog flags for 0x0047E196, 0x0053B321, 0x00541120):
   - `__find` (112 v 100, leaf-referenced) is NOT gained: HEAD's 0x0054E980 already emits the identical copy (symeq b7fdac34b952, HEAD pk
     NEQ 1 leaf-referenced) and so does 0x00541120 (leaf-referenced there); 0x0053B321 emits a 103-byte NEQ copy.
   - vector<CComponent*>::erase (42 v 35, not leaf-referenced, symeq f201379f87b9) is the one gained copy; no landed emitter has it
     identical. 0x0053B321 emits a different NEQ copy (43, leaf-referenced); 0x0047E196 defines it EQ but as a strong (non-COMDAT) row-local
     member.
3. Link (evidence/LINK.txt, kept definer + span from t.map): retail order {runs/er 0x00485468, 0x00535FE4, 0x0053B321, 0x00541120,
   0x0054E980} keeps er's 35-byte erase and the owner's 100-byte __find; reversed keeps the row's 42 (48 with padding) / 112. Pre-existing and
   independent of this run: 0x0047E196's strong erase + 0x0053B321's COMDAT already fail LNK2005 (RULINGS_NEEDED line 1).
4. pk (FABLE_ROOT = worktree; er adds no table line, so post-land = new): HEAD 1 NEQ (__find, leaf-ref), new 2 NEQ (+ erase). DEBT.tsv 2.
Grade strict RELOCATION_MATCH PASS; relsym 0 problems; ppcheck same; no ??_7 emitted; leaf in Ego_r + FableWin. EXPECTED_MOVES
0x0054E980 agree_descriptive -> agree_pdb. land_check pre: claim line only; rest PASS.

Addendum (DEF22, after review): retail call scan (evidence/retail_calls.txt): no direct caller of 0x0054E980 (vtable-only). Folding check of
the leaf-called owner 0x00535FE4: its 3 retail callers are 0x0053C91C (std::find<CComponent**, CComponent*>), 0x00541120 (CDynamicList) and
0x0054E980, all a CComponent* range: one instantiation. 0x00535FE4 sits in the 0x00535xxx STLport COMDAT run after the CComponent unit, not in the
0x0054E9xx CViewport unit. Derived slot lines
(evidence/SLOTS.txt): 0x0053E950's ??_7CScrollingViewport slot 89 names ?FakeChildDying@CViewport@NUISystem@@UAEXPAVCComponent@2@@Z: SELF
after the run (CONFLICT at HEAD); no table line needed.
