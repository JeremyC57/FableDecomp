# CNavQuadTree::Initialise

The published VC7.1 RTM 13.10.3077 object matches the 1,665-byte primary at 00A7A8D0 under /O2 /Oy /W3 /Gr. NAV_PRIMARY.tsv records the SHA-256 after resolving all 54 COFF fields. NAV_TARGETS.tsv records the targets and identities, including the five floating-constant occurrences that the branch checker omits. The final ret 4 ends at 00A7AF51, followed by 15 alignment bytes.

## Grid traversal and node classification

FableWin 03290030 and Ego_r 00BC1A80 identify Initialise. The FableWin local records give signed long for both c1 loops and ENavQuadTreeNodeType for node_type. The row uses the usual STLport 4.6.2 vector subscript and the engine's mutable CArray::operator[]. The FableWin preferability lookup calls that subscript directly at +0897 before calling GetPreferabilityCostForNode at +08A5.

The coordinate update tests whether the next grid index crosses a row boundary. The source writes this as (c1 + 1) % trees_wide == 0, updates quad_pos, then increments c1. The FableWin instructions increment c1 before the remainder. The optimized retail code does the same. The expression and the placement of the C++ increment are inferred. The signed increment, signed remainder, tested value, X reset and Y advance are observed. NAV_CONDITIONS.tsv maps the actual conditions, including the debug assertions.

The constructor returns its classification through node_type. Retail loads this enum before it stores the newly allocated root in the node array. The source snapshots the output as root_type before that store so both comparisons see the observed value. The blocked and navigable enumerators have values 2 and 1 in the donor type records. The retained-node assertion checks the non-leaf value 0. The names root and root_type describe inferred locals. With the ordinary index and the next-cell expression, removing the snapshot leaves just eleven differing bytes in instruction scheduling.

## Container and table evidence

Seven same-object copies previously differed. The row's opt-in destructor declaration binds CNavNavigableLeafNode's out-of-line destructor at 00A76A80, and its scalar deleting destructor at 00A80340 now matches. The three keyed-list range specializations copy the key and construct the list in place, preserving the pair copy calls in the single-element paths. The const-range specialization keeps the pair-vector constructor at 87 bytes. The two header changes are recorded in PATCHES.json. The default-off comparison in equivalence/00a7af60.tsv covers 315 code sections, 12,995 bytes and 330 fields.

NAV_COPY_BYTES.tsv and NAV_COPY_FIELDS.tsv establish nine same-object bodies and 29 fields. The action-point erase selects std::__copy<CNavigationPosition*,CNavigationPosition*,int> at 00A7D170. Its 74-byte body also matches the explicit instantiation at respell/00a7d170. The element type follows ActionPoints and the twelve-byte position-plus-layer layout. The copy fixture exercised 1,089 ranges.

NAV_SLOTS.tsv covers all 69 physical targets in three 23-slot tables. CNavNavigableLeafNode slot 7 selects its own GetRegion at 00A75A80. FableWin identifies the override at 0327FDF0. The existing FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION definition enables the override in both translation units. Its four-byte body reads PRegion. The navigation fixture checks GetRegion through a base pointer on every newly constructed navigable cell.

## Naming and tests

The five distinct frozen landed-self conflicts are CalculateNeighbours at 00A769A0, the position copy at 00A7D170, the pair copy at 00A825D0, the destruction helper at 00A827D0 and the keyed-line sort at 00A853A0. The pair copy occurs twice in the primary, yielding six flagged fields. The SetUpRegions call at 00A7A0A0 has a naming warning against the frozen descriptive label and a separate pass 33 row. The published branch checker reports zero hard relocation errors, 49 decoded branch-checker fields and no extra strong production function. The object-level check covers all 54 fields.

FableWin 0328E480 and Ego_r 00BC0810 identify InitialiseLines at retail 00A7A5E0. FableWin 0328EE80 and Ego_r 00BBC890 identify CalculateNeighbours with class vector and allocator parameters. The keyed-line sort uses the CVectorMap's 64-bit UniqueID, list<C2DLineF> and CKeyPairCompareLess. The position helper's descriptive instantiation follows the ActionPoints erase at 00A7AF03. The pair and false tag are struct types in STLport. NAV_TARGETS.tsv preserves the frozen self beside each emitted symbol for independent review.

The normal test and both link orders for the position-copy companion exercise 4,096 cases and 19,475 root cells each. The two compatibility maps demonstrate which object supplies the shared copy. FIXTURE_OWNERS.tsv records 110 catalogue overlaps in the separate fixture object, all COFF selection 2. diagnostics/ preserves an independently compiled exact control that explored expression scheduling before the ordinary-index source matched.

## Additional owner checks

The original pass 32 hold was a code mismatch. The trial produced 1,659 of 1,665 bytes and 1,011 differing overlapping bytes. The vendor dispatch tag alternative reached the right length but still differed at 687 bytes. The extra owner issues below were identified after matching the primary. The 14 proposals under respell/ are dependencies outside the 128 assigned addresses. Their production code uses the packet headers directly.

The seven InitialiseLines and line-list units cover the private member, vector resizing and erasure, fill insertion, overflow, assignment fill and raw-storage fill. The prior candidate header fails C2664 at UpdateLines. Its legacy fixture also substituted 0.5 for the actual 0.125. The new fixture uses an independently computed grid. See respell/00a7a5e0/PROBES.md for the declaration-restored control and compatibility/line_lists for symbol evidence and both link orders.

The seven keyed-list and layer units address two more mismatched selves among emitted helpers, 00A84C20 and 00A85420. These are separate from the five direct target conflicts described above. Their callers and the owners that emitted simplified copies are included. See compatibility/layers for the linked-executable checks and the two additional grid runs. The existing integrated/ fixture is a separate check.

The per-unit BINDINGS.tsv files distinguish leaf replacements, operand respells and unchanged primaries rebuilt to remove differing copies. NESTED_UNITS.tsv indexes the 14 standalone matches. NESTED_BINDINGS.tsv records the complete changes. NESTED_LABELS.tsv and NESTED_NAMES.tsv give the exact selections and source basis.
