# Player targeting search integration

Two assigned tests used to fail at link time. Keep each test's standalone
source-once form. The compiler generates an anonymous namespace token per
translation unit. Do not write that token into an alias. The search at
00807c30 uses the anonymous distance class from FableWin module 262 and
the const reference to NPlayerTargeting::CTargetPoint. Apply the existing
00805920 correction with it. The enemy predicate at 00807f20 is the
specialization used at the caller's second search site.

## Existing caller

The branch version of 00804020 matches over 5587 bytes and 187 fields,
but emits 636 bytes for the three-condition search and 227 for the enemy
search. Both are reached. Its unchanged comparison against the patched
headers therefore did not establish that the selections were safe.
See 00804020-copies.tsv. The first control with just the two shared
predicate options repaired the 480-byte copy and left a 607-byte copy.

group.cpp is a candidate for review outside the landing set. It keeps the
inherited GetTC(id, result) path for the first target loop under a new
default-off opt-in. That loop must call LowerBound while the later
line-of-sight test must expand it. Both early range erases use a saved end
iterator so only erase is kept out of line. The prior whole-unit T68
setting shortened the searches. Use the defaults for the grouped version.
The existing FOV constructor conflicted at link time with the real
006a7150 method. The additional declaration-only opt-in keeps that
production definition unique. Both options are in integration/PATCHES.json
against the combined header tree. They are intentionally separate from
hdr/PATCHES.json while this caller remains held.

COFF_EQUIVALENCE.tsv compares the branch caller and the assigned or
proposed optimized objects with the grouped and exercise compilations.
Both caller sites at +6dc and +d16, all 43 search fields and the 73-byte
distance predicate agree. GROUP_FIELDS.tsv records all 230 fields after
normalizing compiler-generated anonymous namespace tokens. This comparison
includes addends, symbols, destinations and relocation types.

## Execution

The 00807c30-only builds passed 8064 ranges with 3418 hits in both source
and object orders. SELECTED.tsv and LINKED.tsv cover six production
functions and 26 fields per order. The complete caller exercise failed to
link with 41 missing external services. No aliases or placeholder
implementations were added to resolve them.

The paired exercise instantiates both searches through ordinary test
wrappers. Their machine code and fields agree with the copies in the
grouped caller. Each order passed the same 8064 ranges plus 8064 enemy
searches with 3974 hits and 15720 enemy probes. PAIRED_BODIES.tsv and
PAIRED_FIELDS.tsv cover seven production functions and 54 fields per order.
The test supplies AreThingsEnemies and the inverse square root table.
The two FOV operators, FOV constructor and intelligent-pointer getter
come from their own optimized objects. LINK issued LNK4078 on .rdata.

## Remaining holds

GROUP_COPIES.tsv still identifies seven different copies. Three reached
ones are 004dfbc6, 008092d0 and 00809a70. A reached 109-byte fill helper
also lacks a catalog address. The other four differences are 004d7a76,
00434740, 004dbe58 and 004e1aaf. The stock caller had 18 differences.
Do not submit the caller as cleared. STRONG.tsv identifies the existing
strong sibling at 008025d0. It matches 49 bytes and three fields in both
builds. Module 262 gives flags 0x28000 for the FOV helper and 0x28018 for
UpdateTargetList. Neither is declared inline. Use one owner for 008025d0
in a joint unit and exclude its separate definition.
