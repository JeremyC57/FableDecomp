# Tree node allocator release

## Node allocator and remaining caller work

This is descriptive libpk naming. The diagnostic path names PKCFrallocStatic.h. The constructor at 00C23C10 allocates a 20-byte element and a separate pointer per entry. The seven pools in 00C222D0 are passed to tree views. Insertion at 00C18F19 takes a five-word red-black node through slot 1. Removal returns it through slot 0. The element type is already shared in PKCTRRedblackTree.h. The old CBankArray, map navigation and circle-point names fail to describe these calls. There is no claim of private vendor PDB proof.

The two entry points at 012B3820 are followed by another table. The independent constructor at 00C22C20 installs 012B3828. The corrected Return, Take, GetReadIndex and constructor are 222, 32, 12 and 436 bytes. Both exception handlers retain their exact prologue push operands. See BEFORE_AFTER_FIELDS.tsv per unit for the sites. The isolated tests cover 23,936 Return cases, 11,968 Take cases, 11,968 index cases, 129 constructor capacities and four injected failures. The joint test defines FABLE_TEST_WITH_POOL_OWNERS and links all four methods. Both orderings pass the 9,216 capacity and operation patterns and four injection cases. The actual table supplier changes between constructor and destructor. Each slot still points to its intended method.

All four aggregate primary comparisons pass. The old 00C22520 bank label was replaced at seven sites and 00C44F80 calls the same destructor. These are not ready for a final link. The sound-event tables in 00C22520 and 00C222D0 are incomplete. The two ambient emitter tables have since been rebuilt. TABLE_COUNTS.tsv lists contiguous runs of code pointers for investigation. Runs can include adjacent tables and are not a slot-count proof. The separate event pool needs 00C239B0 and 00C23BA0 resolved together.

## Aggregate execution

All four caller drafts now have independent tests against their own optimized
objects. The FABLE_TEST_LINK_SUBJECT guard hides only the production entry
point in the test translation unit. The 195-byte ambient constructor and
168-byte destructor each passed 4,096 ordered observations. The 583-byte
event set constructor checks all 24 initialization calls and the zeroed
field at +330. Its 594-byte destructor checks all 23 member exits in reverse
order, including seven calls to the node allocator destructor. Both tests
passed 4,096 cases. The constructors use fixture members.

The 00C22520 and 00C44F80 release links use the actual 00C22A00, 00C22920,
00C23DD0, 00C23DF0 and 00C23C10 in both input orders. For each of 4,096
images, the fixture constructs seven real pools or one respectively with
capacities spanning 0 through 32, checks every ring pointer, performs a
Take and Return for each nonempty pool, then executes the aggregate
destructor. The warning services are guarded test doubles. See the two
AGGREGATE_LINKS.tsv and NODE_SLOTS.tsv reports for the 24 body selections
and eight actual slot reads. The corrected pool table is complete.

## Ambient follow-up

See respell/00c44f80/PROOF.md and AMBIENT_NAMES.tsv. The follow-up integration verifies 57 functions and 46 slots per order. No list or visitor fixture supplies any of the six selected tables. The sound-event follow-up below supersedes the earlier table hold.

## Sound-event follow-up

See SOUND_EVENT_NAMES.tsv and respell/00c22520/PROOF.md. In both default and nonfolding links, both orders verify 196 functions, 518 mapped fields and 220 virtual slots. The 00C287E0 handle pool cleanup, inherited service names and callers remain under review.

## Handle-pool cleanup follow-up

The 00C22520 +2F destruction now calls the verified shared 00C287E0 owner and its 00C27E60 buffer release. See respell/00c287e0/PROOF.md for the native and compact header comparison, all three verified exception cleanups, six standalone proposals and three secondary bodies. Both production orders with fixture last pass 4,096 lifetimes with 205 checked functions, 533 fields and 225 slots. Reversing the fixture as well passes behavior but selects 24 weak test list and adapter methods. That negative result remains in OVERLAP.tsv. The old 00C28240 initializer type, the separate 00C28AE0 constructor and external allocator and CString services remain under review.
