# CTCMeleeTrap::PerformPossibleTrapDamage

The primary is **DIFFER**. VC7.1 RTM 13.10.3077 produces 473 bytes against 466 retail bytes, with 16 relocated call fields. The shared-header candidate agrees through offset 0x12A except for a forward exit-branch displacement. The first different instruction is the outer iterator's entry at +0x12B. Retail jumps to the bottom test. The candidate compares the initial iterator immediately, saves it to a frame slot and reloads it. This changes the later counter slots and the first vector cleanup. The 466-byte extent includes the entire epilogue and callee-popped return. The next function starts immediately at 00788AEF.

## Source evidence

Ego_d places the weapon-trail output pointer in the function scope, the three vectors in the conditional scope and the two iterators, object pointer, trail reference and signed counter in the nested scopes. FableWin calls the typed GetTC, the trail collector, both transforms, GFFilter_Bind4, GetTrapDef, GetPos, ToC2DCoordI, GetWorld and the rough-area search. It checks IS_THING_ALIVE before entering the trail loop and obtains both point pairs through the mutable vector subscript. The anonymous unary filter classes have no data members. Both the editor and retail pass the enum value 0x77 for TCI_SHOT_DEFINITION. The nontrivial destruction is for vector<vector<pair<C3DVector,C3DVector> > >. The only direct retail caller passes 0.25f and the definition's TrapDamage.

## Compiler probes

| Source shape and compiler setting | Measurement |
| --- | --- |
| Supplied archival body with local models | 463/466. It uses the wrong enum name, misses the assertion and uses a filter-operator chain that differs from the editor. |
| Shared headers, typed GetTC, real filter factory, standard transform, explicit frame and size mode | 441/466 before restoring Find and ToC2DCoordI expansion. |
| Restored expansions, empty filters modelled with unary_function bases | 472/466. Their value initialization misses the two byte stores that both native builds perform. |
| Two empty trap-local filter classes and shared direct HasTC implementation | 479/466. The two byte stores, 0x77 and the native LUT access return. |
| Conversion via field assignments, split casts, result constructor, copy constructor or Initialise | 472–482 bytes in the comparison families. Field assignments can recover X-then-Y but introduce an extra coordinate spill. The editor's actual conversion calls the two-argument constructor. |
| Shared C2DBoxI constructor with the four member initializers visible | 473/466. VC7.1 emits a 44-byte copy matching its other retail owner. The original ToC2DCoordI expression now produces the complete retail search setup without an extra temporary. |
| Visible rough-area template and the full map-cell walk | 473/466 with the same first iterator difference. |
| Pre/post increment, direct and negated end comparisons, while form, explicit advance, alternate release assertion forms, ternary conditions and integer-counter variants | No supported form improved the 473-byte source. A redundant bound check produces 489 bytes. The retained source uses the iterator and condition forms observed in FableWin. |
| Processor, alias and inline flags | /Oa gives 462 bytes but changes frame slots before the otherwise exact search setup. Other tested modes kept the outer prologue, changed helper boundaries or added mismatches. |
| Copy visibility and optimization scope | Restoring owner optimization modes gives exact copies of LowerBound (60), bitset::test (63), C2DBoxI constructor (44), both transforms (55 each), back-inserter assignment (20) and the nested vector destructor (35). The unused HasTC copy is 8 bytes against 58. Its separate speed-owner setting gives the 58-byte copy but changes the primary dispatch. |

The production object emits no vtable. Every one of its 16 operands was matched by call order and semantics against the direct retail destinations. The primary's first 12 call fields occur at the retail offsets. PRIMARY_OPERANDS.tsv gives both the native field and the candidate offset for each call. PICKANY.tsv and COMDAT_CENSUS.tsv identify every mapped copy and every emitted function. No equality claim is made for an unmapped copy.

## Owner ports and callers

Six owner units under respell use shared headers and match their complete native extents. OWNER_REGRADES.tsv compares actual stock and replacement symbols, normalized code and the locations of all relocated fields. The minimum-size body of the STLport back-inserter assignment at 0078945E also matches all 20 bytes in the enclosing object, including its call to 0049C450. 00879900 is an independent packet primary whose source already uses vector<const CThing*>::push_back at 00879F80. The existing 0049C370 growth owner already has the canonical STLport spelling. The stock transform tracker displays only _Transform for each specialization. OWNER_REGRADES.tsv gives their actual, distinct COFF names.

The two held callee owners are documented in NAME_CONFLICTS.tsv. The raw call census covers the executable code section. HEADER_USERS.tsv includes all 13 directly including landed units for the two affected headers. They emitted identical function bodies and relocation lists on the stock and final include trees. The existing caller 00788AEF remained 27/27.

## Fixtures

The main /Od /W3 C++03 fixture exercises 1,152 cases twice. Standalone compiles the actual row source, and the linked run selects the optimized primary from its object. The cases cover absent and present weapon trails, empty and nonempty results, empty and multi-segment trails, independent hit and immunity exclusions, all four predicates, negative and fractional coordinates, the truncated search radius, and the order and identity of the two point pairs passed to each strike. Each accompanying owner has separate standalone and linked fixtures. They check empty and partial transform ranges, pointer stride and returned inserters, vector growth, perceived-thing ordering, and empty, partially populated and fully populated nested-vector cleanup.

## Bottom-tested outer loop

The editor at 0266CFF1, 0266D14C and 0266D1CD shows the always-false guard used to retain VC6 loop scope. Testing the three guards and the assertion, the UpdateStrikeAction caller, speed/size settings and STLport allocator and subscript variants did not recover the native bottom-tested outer loop. Native jumps to its condition at +19F. The current object duplicates the empty-range guard at +12B, affecting iterator allocation and cleanup. STRIKE_CONTEXTS.tsv adds a reconstruction of the adjacent ProcessPossibleStrike, with the debug cast, three-vertex triangle query, normalized direction, HitParameters, OnHit and cooldown pair from editor 0266D41B. Each of eight source orders and call contexts retains 473 bytes against 466. These experiments do not change any registered owner or grade.

## Matched primary

The selected source and object are in matched/. All 466 bytes agree after binding 16 call operands. The target order and offsets agree independently with the earlier native call census. Both the full rough-area template instantiation and the ordinary visible vector::push_back and _M_insert_overflow bodies are required in this build. VC7.1 can then establish the lifetime of the reported things vector. It emits the original jump to the loop footer and the cleanup slots from the native function. The three loop scope guards seen in the editor are retained. The 144 builds in matched/VISIBILITY.tsv include controls for ProcessPossibleStrike and the trail producer. Neither extra definition is necessary for the match. The retained source uses only its own original TU and the shared search and STLport definitions. Previous fixture and selectable reports in the parent directory refer to the earlier 473-byte primary. Full verification of matched/ is open.
