# 0x00590F0B CTCInventory::GetItemsListUIComponentPC (B12A run 15) -- working, best DIFFER(2912v2907) 116 hunks, 7 grades this run
Name: ?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z (Ego_r + FableWin; A respelled the binding).
## Lessons that apply
1. FableWin (fw/fw.txt via fwdis + fw/ann.py, which follows incremental-link thunks to PDB names) and the FableWin PDB locals
   (llvm-pdbutil dump -symbols -modi 258 on the repacked FableWin.4k.pdb, fw/mod258.txt line 25462) give the real block structure.
2. FableWin locals: this, pparent_list, pframe, pmanager, pcomponent (PC_SUB_LIST) -> plist, pexpressions_container,
   pdummy_bottom_left, assigned_things (vector<long>& = GetQuickAccessItems()), ptitle2, rTextBank (const CDataBank&), menuparam
   (CWideString), all_items/trophies/potions/gifts/produce/other; item loop: count, { is_a_spell, pobject_def, pability_def,
   { phair_card_def, ptattoo_def } }; slot loop: count, { pexpression_containment, name, { paction_observe_dropped_event,
   paction_observe, paction_assign_expression, { pchild } { psprite_in_child, paction_draggable_observe, paction_on_nowhere, pchild,
   paction_set_expression_to_assign, { psprite_in_child_real } } } }.
3. The item loop in FableWin's form (bool is_a_spell=false first; `if (!obj.IsNull() && obj->GetSubDef(&ab)) is_a_spell = true;`
   `if (!is_a_spell && !IsExpression(..)) { hair/tattoo; if (!hair.IsNull() || !tattoo.IsNull()) continue; switch }`) fixed
   the old residues (a)+(b): 172 -> 116 hunks, 2831 -> 2912 (v2907). The bool flag alone (two continues) changed nothing.
4. Inert (same grade and hunk count): assigned_things reference (+ FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26 for the inline accessor), no
   slotNumber local, pcomponent/plist split.
## Residue at c2 (v/c2.cpp = differ/00590f0b.cpp; v/c3.cpp, v/d1.cpp, v/d2.cpp are FableWin-closer equivalents, same grade and hunk count; bytes not compared)
- Colouring: retail `mov ebx,ecx` (this in ebx all along, homed [ebp+5Ch], reloaded into ebx after calls), parent in esi and its
  vtable in edi at entry; `push -1` literal at every CCharString(const char*, -1). Ours: this in edi / [ebp+54h], -1 CSE'd into ebx
  (`or ebx,-1; push ebx`), textBank homed [ebp+64h] (retail [ebp+5Ch]).
- Frame: same 0xD8 frame; the five small vectors sit 4 bytes lower in retail (-3Ch/-48h/-30h/-24h/-10h vs ours -38h/-44h/-2Ch/-20h/
  -0Ch); this/loop/bank homes permuted (+5Ch/+64h/+50h/+60h vs +54h/+60h/+64h/+5Ch).
- Next: find what gives `this` the ebx colour (uses of this in the slot loop: retail reads QuickAccessItems via [ebx+148h] directly),
  e.g. the FableWin psprite_in_child_real block (GFDebugPDynamicCast<CSprite*>) and the exact assign/observe action order; or check
  whether the same-TU GetDef / GetSubDef bodies with auto_inline(off) are still needed (they define template bodies in the row).
