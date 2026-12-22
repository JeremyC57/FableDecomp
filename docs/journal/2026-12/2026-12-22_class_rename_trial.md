# Class-rename trial: invented class names replaced by the real ones (2026-12-22)

**Question.** Is it safe and affordable to rename an invented class (`CVtable_<address>`, a placeholder) to its real name everywhere it is used?

| kit | files | link names fixed | functions compared | whole object equal | own function equal |
|---|---:|---:|---:|---:|---:|
| NE2_CLASS_1 | 19 | 5 | 10 | 6 | 4 |
| NE2_CLASS_2 | 29 | 12 | 21 | 4 | 17 |
| NE2_CLASS_3A | 74 | 8 | 74 | 73 | 1 |
| total | 122 | 25 | 105 | 83 | 22 |

- Every compared function still compiles to retail's code. "Own function equal" are units whose class gained its real virtual functions, so other parts of the object (class table, inherited copies) changed on purpose.
- Cost per class: 20 to 30 minutes of agent time and 5 to 15 minutes of building and testing.
- The numbers come from the kits' pre-checks. The full gate runs at landing; at the time of writing the three kits wait in the queue.

**Decision.** The owner approved the rename of all remaining invented classes on 2026-12-22, and asked for the unresearched ones to be researched by the swarm first (EXTRA_RULES, same date).

**How many are left** (census 41, `link_first/agents/RC/CLASSES_ALL.tsv`): 2,319 invented class names with an unsettled function, 3,655 functions.

| group | classes | functions | of these break the link |
|---|---:|---:|---:|
| automatic answer or a name to check (RTTI, `_Methods` / `_Retail` suffix, PDB name plus address, DirectShow, template functions that are no class) | 438 | 721 | 25 |
| to research | 1,881 | 2,934 | 187 (134 classes) |

The lists count classes by name: one invented name that several unrelated classes share counts once. Wave 1 (RC1 to RC3) researches the classes that break the link.
