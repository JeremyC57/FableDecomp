# Navigation route ownership

The seven catalog addresses share one physical VC7.1 translation unit. The regular build compiles the translation unit once for a combined link. The six thin source files select their own decorated leaf for independent verification. Ego_r and FableWin identify the game methods in lib_navigator_a_star.obj. Decision 533 in the naming briefs identifies the five-template-argument STLport 4.6 state tree. Its recursive erase is naturally instantiated by the game methods in this translation unit.

| Retail address | Function | Retail bytes |
| --- | --- | ---: |
| 00A1CC30 | CNavigatorAStar::ConstructFinalRoute | 632 |
| 00A1A7E0 | CNavigatorAStar::GetIntersectionPointsBetweenNodes | 862 |
| 00A1A0A0 | CNavigatorAStar::GetCostFromNodeToNode | 151 |
| 00A1CEB0 | CNavigatorAStar::Initialise | 992 |
| 00A1D290 | CNavigatorAStar::CalculateRoute | 817 |
| 00A1E370 | CNavigatorAStar::InitialiseFromPreCalculatedRoute | 588 |
| 00A21640 | std::_Rb_tree state-map specialization, _M_erase | 90 |

The public virtual InitialiseFromPreCalculatedRoute now takes the original STLport vector of position/layer pairs. The initial steering goal is the first route waypoint. It uses the second point as its next goal when available. The fixture checks different first and last coordinates across four route lengths. The two game methods and the state tree use shared engine class and STLport declarations.

## Data ownership

The original release and debug databases each record NumberOfPeopleCalculatingRoute, NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates, and CallsLeftBeforeDisplayingCounters as module-local long values. Their three PUB32 names place them in the same anonymous namespace. The native object defines one location per value. The current and maximum route counts occupy consecutive four-byte positions, in donor order. Both donor executables initialize the display counter to 50. COUNTERS.tsv records the module-relative symbols, offsets, type indices, storage classes and original decorated names.

The eight retail text operands in counter-uses.txt account for every consumer of the two route counts. The previous split reconstruction referenced externally declared projections across three functions. The single physical translation unit now owns those counters and the fourth participating function. The native production fixture can seed and read the two real local locations using their addresses from its own linker map. Changing the build directory changes the VC7.1 anonymous namespace hash. Both donor PUB32 tables and the actual object provide the underlying names and storage evidence.

The independent NumberOfAStarStates, NumberOfOpenStates and NumberOfClosedStates are public static longs in CNavigatorAStar::CAStarState. Both original PUB32/GDATA32 pairs identify them. The corrected Ghidra catalog labels replace the older NoOfStates names and g_AStarSearchesInProgress. No runtime label or address substitution is part of the game source.

## Verification

VC7.1 RTM 13.10.3077 with /O2 /Oy /W3 reproduces the seven full retail extents. The strict branch-object record lists each matched relocation identity and literal count. All 24 companion bodies identified through the source leaf catalog, registered self symbols and exact caller targets match in full. This includes the 57-byte scalar deleting destructor at 00A205C0, which the cached copy table leaves unaddressed. The direct companion comparison reports zero hard relocation errors and zero name warnings. The fixture object alone cannot link. Adding the optimized release object executes 128 final-route cases, four multi-entry route sequences, 24 crossings, eight cost comparisons and 225 independent subtree shapes and states. These checks cover map clearing, equality at the historical maximum, high-water snapshots, queue removal, layer changes, head and second waypoints, and decrementing the shared count. The regular tests of the prior owners are rechecked separately.

The grouped link compares 50 original physical objects with the 45 objects after consolidation, including bound callers, actual owners, and known copy emitters. The existing duplicate GetCostFromNodeToNode is eliminated. The four surviving diagnostics already exist on the parent branch. A planted second copy of the merged object introduces nine diagnostics. The scope table identifies all tested objects and external data addresses.

## Naming

Opening the full naming tracker before and after adds no target and widens no split. The previous InitialiseFromPreCalculatedRoute stand-in closes. The 00A21640 state-tree split decreases from five spellings to three and the 00A155C0 queue predicate split decreases from four to three. The remaining state-tree stand-ins originate with 00A22130 and 00A21B20. The route's sole raw name_gate FAIL matches the full landed tree self character for character. Decision 533, the STLport source, the 90-byte native owner and the earlier 00A1CB40 binding establish that spelling. Against the completed co-owners, adding ConstructFinalRoute leaves this spelling count unchanged, as required by R-WFM4-4. The older 00A221B0 tree insertion and 00A20750 heap disputes remain on their pre-existing callers. The two PDBs' module-local data records above supply the names absent from the flat public-function corpus.

GCC accepts the production source and fixture as 32-bit C++03. A supplementary native Linux x86-64 build also passes the same behavioral cases. On that target, the harness explicitly instantiates the genuine tree erase and the heap helper with the host’s 64-bit difference type so GCC retains link-visible definitions.

All six prior owners also passed the stock strict recheck through their individual manifest sources and tests. That scratch recheck used decorated names as oracle display labels, producing six nonblocking display-name diagnostics. MANIFEST_CHECKS.tsv repeats the same name check on the same emitted COFF leaves with the real branch catalog names. All six pass.
