# B_VMAPBOUND_1: CVectorMap<unsigned __int64, CANavQuadTreeNode*>::UpperBound moves onto engine/CVectorMap.h with its caller's std::pair spelling, as the pick-any home of the copy its caller already emits

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_VMAPBOUND_1.tsv`, `logs/edits.patch`). Built at 0da6dfa284. Gated at 0da6dfa284: `KIT_B_VMAPBOUND_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** 0x00A7DCC0 modelled CVectorMap with a row-local, global-namespace `pair`, so it defined
`?UpperBound@?$CVectorMap@_KPAVCANavQuadTreeNode@@...@@QAEPAU?$pair@_KPAVCANavQuadTreeNode@@@@AB_K@Z`, while its only caller
CNavQuadTree::SetSwitchableNodesAsBlocked 0x00A79240 (on engine/CVectorMap.h) spells the std::pair return
(`...QAEPAU?$pair@_KPAVCANavQuadTreeNode@@@std@@AB_K@Z`) and emits it as a pick-any COMDAT of its own: the caller resolved to its own copy
(group 2 split_unknown, W_nonrow_copy_pickany), and the row was dead.

**Row (1).** The row explicitly instantiates the shared engine/CVectorMap.h non-const UpperBound (FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND,
the opt-in the caller uses) over stlport/fable_containers.h. MATCH. 3 / 3 shared pick-any COMDATs comdat_cmp IDENTICAL to the caller's.
No row-local class model (a forward declaration of CANavQuadTreeNode only); no helper; no compiler flag added.

**Name.** In no PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0). DESCRIPTIVE.tsv adds it with basis
`one-source:caller-binding` (the caller binds it; CVectorMap::UpperBound is the Ego_r / FableWin method name of the class's other
instances). The catalog name is unchanged (not stand-in shaped). Old self spelling: no binder, no other definer (A rule 2657).

**Headers.** None changed.

**Link items cleared (group 2 wrong binding).** 0x00A7DCC0.

**Home changes.** The row becomes the pick-any home of its instance; the caller's copy stays (pick-any, IDENTICAL). No copy retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None.

**Moves.** EXPECTED_MOVES.tsv: 0x00A7DCC0 split_unknown to agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CVectorMap<unsigned __int64, CANavQuadTreeNode*>::UpperBound 0x00A7DCC0 moves onto engine/CVectorMap.h with its caller's std::pair spelling as the pick-any home, 1 row, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): the row used a row-local global-namespace pair while its caller spelt the std::pair instance and resolved to its own pick-any copy. The row now explicitly instantiates the shared engine/CVectorMap.h UpperBound (MATCH), comdat_cmp IDENTICAL to the caller's copy; descriptive one-source:caller-binding name. Built at 0da6dfa284.`
