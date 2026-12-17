# P4A_E1_1 findings: the E1 thin-row route at tip 1a35b27ec0

These are the E1 records in `plan5/assign/a/E1_rtti_emit_deleting_dtor.tsv` that are not t3 and have an emitter in
`plan3/out/E1_EMITTER_GRADES.tsv`: 290 rows, re-screened at the tip with `screen.py` (lane `$S/p4a/e1t/scrall`). The 135 rows whose target
is `??_E` were screened as `??_G`: every one of them has a scalar retail body (`test byte ptr [esp+4],1`; GOTCHAS NF424), and decisions_check accepts `??_G` for them.
A further 161 records have no emitter grade; they are the held no-emitter set and were not screened. 49 records are t3.

| result | rows |
|---|---:|
| CLEAN (screen) | 31 |
| CLEAN and map targets present | 7 |
| dropped by vtgate2 (0x00B8B600 ambiguous retail vftable, 0x00BB1DF0 table one slot short): T3_ADD | 2 |
| **thin rows in this kit** | **5** |
| 0x0054E4F0 (rider, F1 self respell): its global CCountedPointer<NUISystem::CAction> copies grade NEQ (ReleaseData 0x00429160, ShareData 0x0053CEAE): T3_ADD | 1 |
| parent `??_G` bytes differ from retail (BYTES_DIFF against the landed head) | 177 |
| parent object carries NEQ copies | 98 |
| pick-any nohome stops in the parent object | 51 |
| map pair: retail calls a class-specific `~C` (a row of its own) where the parent's `??_G` calls the base `~` directly (`MAP_NO_HOME.tsv`) | 24 |
| parent not agree_pdb / parent thin / other | 22 |

A row can fall in more than one cause. The rest of E1 needs emitter ports: a parent `??_G` that equals retail needs the class's real
destructor shape (implicit versus user-declared, and the class-specific `~C` as its own function for the 24). That is a port plan of its own,
and no emitter is ported here (coordinator, round 19).
