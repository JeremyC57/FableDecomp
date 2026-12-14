# Standalone 00C20720 decision

The CheckState subject itself is exact and has no extra strong functions. Its independent /Od test links just the assigned object and runs all 851,968 complete-image cases in either order. Its three operands are local addresses. The original 48-byte span includes five alignment bytes. OBJECTS.tsv, TAILS.tsv, REPLAY.tsv and LIVE_FIELDS.tsv document these checks. The 00C213C0 tests in this directory are separate. Their two extra strong helpers remain a hold.

## Why the standalone CheckState cannot yet be selected globally

The four incoming catalog aliases have corrected names in the proposed objects. Two of those objects still define CheckState strongly. Both fail to link with the assigned object in both orders. The corrected common method is identical in bytes and fields to the assigned object. The duplicate symbol remains an error even with that equality. See caller-controls/ALIASES.tsv for names, sizes, retail hashes and merged-header object hashes and caller-controls/CONTROLS.tsv for the captured link messages.

| Caller | State field | Former name | Isolated result with the real state object |
| --- | --- | --- | --- |
| 00C207A0 | +3 | CheckState_00C20720 on the unproven state type | Exact 21-byte IsPlayingVirtual emits a second strong definition. Declaration-only builds grow to 25. |
| 00C21A20 | +7 | Dispatch on the theme display type | Exact 34-byte ResumeAfterData emits a second strong definition. Declaration-only builds grow to 36. |
| 00C21BA0 | +64 | Init on the script base | Both orders select the 123-byte event constructor and pass 256 initial images each. |
| 00C21C20 | +8 | Clear on Row00c21c20::Object | Both orders select the 268-byte Initialise and pass 16,384 event initialisations each. |

The first two retain ECX across the real state check. For example IsPlayingVirtual immediately tests [ECX+AC] against 5. When the compiler cannot prove ECX survives, it saves ESI, moves the receiver there and restores ESI. ResumeAfterData needs the same event for StopWaitingForData before Play. Its declaration-only build restores the receiver after CheckState. Caller-controls/RESULTS.tsv records seven source controls per address. Inline out-of-class, header-declared inline and explicitly outlined inline variants all emit a 43-byte weak helper but change both callers. In-class expansion also fails. The control source under each variation is diagnostic only. Exact proposed objects remain in hdr/regate/respell and use the real shared header. No source override, duplicate suppression or linker alias was used.

The two passing exact caller pairs verify eight bodies and 44 operands. All 40 physical constructor slot selections agree with the event and virtual-player slot spellings of the larger group. Their controlled functions belong to the fixture. See caller-controls/SLOTS.tsv for suppliers. The declaration-only alternatives pass 65,536 state comparisons or 4,096 resume scenarios despite their different bytes. Their four executions contribute only the four exact CheckState bodies and 12 fields to the same receipt. The unequal caller bodies are excluded. In the two setup tests the local CheckState double is removed and observations are taken from the resulting image. All other controlled services remain test-local.

## Conditional production route

PROVIDERS.tsv joins the prior frozen definition and declaration trials under rows/00c20720/compatibility/event-owners and event-managers to the selected physical bodies in both whole links. Thirty old definitions use the shared non-const spelling, one is const and three use address-suffixed state names. Removing the old helper alone preserves 14 primary bodies. Twenty change. The proposed 26-member unit supplies those 20 and six other methods including the real CheckState. Every proposed replacement is measured in the two complete production orders. Do not add a second copy of the standalone body to those links. Selecting the group requires acceptance of the coordinated Option S replacement set in ../README.md. The affected group already has its own registered 00C20720 test and a single physical CheckState owner.

The two isolated caller conflicts are independent of the wider aliases recorded in ../INCOMING.tsv. The 26-member unit passes the scoped catalog and copy checks including all 48 state calls, with one physical CheckState at the same 43-byte extent. These facts support the unit proposal. They do not eliminate the duplicate-definition errors in the isolated links.

To reproduce from pass33, use PYTHONPATH=.:navagent33 and ../venv/bin/python to run navagent33/navsoundsolo.py, navstateisolated.py, navstatecaller.py, navstateproof.py and navstateproviders.py from that script directory. The root guard navstateblock63.txt records the hold. navagent33/navstateblocktest.py executes the guard against the current review and receipts.
