NF556 R484-1 layout check (tools/laymove548.py: clang MS-ABI -fdump-record-layouts, the NF554 / NF555 tool) on 16 N1 rows: the 15
strong-self header ports still in N1 (0x00DA2A20 0x009CBE10 0x009CCCD0 0x009CC410 0x009CBC20 0x006AFF00 0x009BA9D0 0x00A5ACA0 0x004B19F0
0x0077DBC0 0x0063E3C0 0x005FAE90 0x0082A390 0x00734050 0x00D80BA0) + 0x004BD420. 0x0071DE20, the 16th port of the coordinator's list, was
taken out of N1 first (coordinator) and not run.
spec.tsv pairs each member the HEAD body touches (row-local model, orig/<a>.cpp) with the header member the new body touches (rows/<a>.cpp).
LAYMOVE.tsv is the tool's output as written: 39 pairings over 13 rows, every one SAME_OFFSET. NO_MEMBER.tsv lists the 3 rows whose body
touches no data member (0x009CBE10, 0x009CBC20, 0x0063E3C0): nothing to pair, no layout dependency.
0x00A5ACA0, re-paired once: the first spec paired HEAD's field_d (CBuyHouseDef +0x0D) with CCachedVolumes::NavigationContainmentVolumes and
read `00a5aca0 CBuyHouseDef field_d 13 CCachedVolumes NavigationContainmentVolumes 0 CHECK`. That pairing was wrong: HEAD's body passes the
base subobject at +0 to BaseCopy (the container, = NavigationContainmentVolumes at +0) and then writes field_d at +0x0D, which is the
container's CVectorMap Dirty flag (copied by the inlined CVectorMap operator=), already paired on its own line as
NavigationContainmentVolumes+Dirty 13 / 13 SAME_OFFSET. The spec now pairs HEAD's +0 field (`pad`, 0) with NavigationContainmentVolumes (0):
SAME_OFFSET. Coordinator: rule on this re-pairing if you read the first line differently.
0x00734050: HEAD's model reads the blocker's component as a CTCBase with a made-up m_frameCounter at +0x50; the header names it
CTCCombat::BlockCounterTimer (+0x50): SAME_OFFSET.
Dumps are in work/lay/out (not evidence: size).
