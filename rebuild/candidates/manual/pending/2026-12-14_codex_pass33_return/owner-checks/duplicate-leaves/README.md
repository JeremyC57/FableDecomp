# Single definitions shared by two proposals

For each pair, apply just the production unit under **keep** in SELECTIONS.tsv.
The other source is preserved with its original standalone evidence. Both tests
remain valid. Build each test in its own executable with the kept object.

| Address | Keep | Also used by | Why |
|---|---|---|---|
| 009fc3d0 | rows/005b9641/respell/009fc3d0 | 00509a20 | The /Os version emits just the 52-byte CResourceBank::AddToLoadingQueue. The other emits an additional CResourceList helper. |
| 00710540 | rows/005b9641/respell/00710540 | 0070e2a0 | Both emit the same FindDominantAnimation and auxiliaries. This one only opts in to the transition class. |
| 009ad9e0 | respell/009ad9e0 | 004a1cb0 | Both emit the same const lookup and auxiliaries. Keep the root owner with its overload and caller proof. |

These are already the same decorated names. Do not introduce new aliases or
replace the distinct protected non-const lookup at 009ada10. Keep both families'
other required header opt-ins and binding corrections.

The two candidates at each address agree on every leaf byte, COFF field
offset, kind, addend, symbol and derived retail destination. The merged-header
production object under keep was linked against each of the two merged-header
test objects in both orders. All twelve runs passed. The map and live PE check
confirmed which object supplied the leaf, checked all linked fields against
the selected destinations and verified the rebound digest against the retail
extent. The transition comparison uses the single-precision value 0.5. LoadDef
is a test implementation in the lookup fixtures. This proves local
interchangeability for these tests. It does not clear other ownership checks
or demonstrate a full game link.
