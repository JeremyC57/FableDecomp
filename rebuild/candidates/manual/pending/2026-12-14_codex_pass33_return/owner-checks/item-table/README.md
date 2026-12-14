# Separating the item table from the intelligent pointer constructor

## Decision for Claude

Keep the engine CBaseIntelligentPointer constructor at 00a01b10.
The frozen 00c35170 constructor was named from the same 16-byte compiler
pattern. Its data relocation at +4 names a different table. The proposed
libpk name CSingleItemTable_012b504c is already used by the landed Insert
and GetColumnCount methods. It is descriptive. There is no PDB evidence for
an original libpk spelling. Treat this as a held proposal for one coordinated
replacement. Do not apply a global text substitution.

The 0129c95c table has an RTTI locator at 013569d0 with type descriptor
013760b4 identifying CBaseIntelligentPointer. Its first slot is the
deleting destructor at 00a01c50. In contrast, 00c35170 installs 012b504c,
whose first slot 00c35180 returns item type 0x10100. Its Insert at 00c350f0
admits only one entry at row zero. Its GetColumnCount at 00c35120 reads
the entry pointer at +4. Its final slot at 00c35190 calls 00c1f540 which
reinstalls 012b3444. Validate and Find are common to both 12-slot tables.
The packet's libpk/CItem.h identifies the member at +8 in both callers.

## Measurements

The candidate and the frozen 00c35170 agree after rebinding the single
table field. The proposed header change uses a default-off branch. The
abstract table annotation is limited to the derived constructor. Without
it the first link selects a 30-byte base deleting destructor for the
31-byte slot at 00c1ede0. See negative/SLOTS.tsv. With it, both orders
pass all 24 slot comparisons, including the pure virtual targets, and
8,192 behavior cases each. The deployed table check reads the PE and
the selected object's own fields. Repeated inherited slots appear twice
in BODIES.tsv. Linker identical-code folding was disabled to distinguish
the two separate constant-return functions at slots 1 and 2.

Both incoming constructor operands at +36h change to the same C++ name.
The 78-byte CHashedItem and 105-byte CNamedItem constructors agree on
all 6 and 8 fields respectively. Each /EHsc object reproduces its own
primary. Combining both objects conflicts because CNamedItem also emits
the hash constructor. See negative/duplicate.log. The paired test uses
the named-item object for both functions, with 8,192 cases per constructor
in both link orders. The linked functions each select 00c35170.obj for
the table constructor. The base item operation stubs are tripwires.
CString construction and destruction are simulated.

## Remaining review

This is evidence for the name correction, outside the list of independently
verified rows. In particular the callers' separate virtual tables and EH
cleanup functions need their own checks. The header-defined hash constructor
in the joint test is a control. The separate compilation still has a duplicate
definition. No blind updates to other labels or existing callers have been
applied. The old single-slot generated models, including the former
landscape alias at 00c35190, must be reviewed with this unit. LNK4078
remains in local tests. The source and manifests here are private proposals,
excluded from the consolidated header changes until this group is resolved.

Reproduction in the lane uses single63.py, singlelinks63.py, singleproof63.py,
singlecall63.py, singlefixture63.py and singleevidence63.py in that order.
Use stock bodies at 00c350f0, 00c35120, 00c348f0 and 00c34930.
