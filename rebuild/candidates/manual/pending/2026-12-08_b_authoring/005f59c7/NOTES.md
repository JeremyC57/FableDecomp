# 005f59c7 CTCInventoryAbilities::ConstructPCExpressionsList -- B12A run 3 (2026-12-08)
Lessons that apply (from wfB1 agents 1-12, codex pass26/31):
- Residue is pure c2 colouring: textBank (prio 56 = tail-block K 8 x cost 7) wins edi before const 0 (48). Retail needs a code-free
  colouring cut after the 4th category call (+ no GetTextBank inline-this, or a 2nd cut before categoryTitle's ctor).
- ~300 measured negatives (scopes, zero-code constructs, late-folded conditions, __assume, _ReadWriteBarrier, header opt-ins,
  pragmas, flags, try/catch (EH frame), arm duplication). Never repeat them.
- MSVC resolves stlport/fable_containers.h through the includer's directory: overlay copies are inert unless the row includes it first.

## Run 3 (B12A): 2 grades, bounded check of what is new since the twelfth agent
- Baseline on today's headers (after A's DEF58 CTCInventory landing): wfB1 differ (v/b0.cpp) and codex pass26 draft (v/c0.cpp)
  both DIFFER(2649v2652) hunks=174 -- unchanged.
- FableWin.exe bytes (now on the lane; agents 8-11 said only these could reopen the row): fwdis 0x01EC9345 len 0x1B37 (fw/fw.txt).
  Tail = exactly the draft's text: `const CDataBank& textBank = PeekComponent().GetTextBank();` (PeekComponent 0x02191560 ->
  GetTextBank 0x0187B450, stored in the reference local [ebp-88h]), `CWideString categoryTitle;` default ctor, 4x
  `categoryTitle = textBank.GetTextBySymbol(CCharString)` + ConstructPCExpressionCategoryList(categoryTitle, subList, vec, parent,
  CCharString ring, CCharString tag), `return subList;`, then scope-end dtors only: ~CWideString(categoryTitle), 3x
  ~CCountedPointer<CComponent> (title, positionDummy, itemsContainer), 5x ~vector<pair<long,long>> (stealth, alignment, renown,
  social, all), ~CDefPointer<const CUIMiscThingsDef>. No extra statement, helper, scope or branch between the 4th call and the
  dtors, so the debug build gives no source construct for the cut. The inline-this of GetTextBank is real (debug calls it through
  PeekComponent's result), so model A's "no #78" has no evidence either.
Decision: nothing new -> BLOCKED.md (technical, not policy).
