# ACTIONANIMSET: GetActionAnimSetList, two file-local functions with ONE name (00693140, 008f4990)

## Names
- 00693140 ?GetActionAnimSetList@?A0xc58d75af@@YIXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z (right at HEAD). Sources: Ego_r.pdb holds ?GetActionAnimSetList@?A0x..@@YIXAAV?$vector@PAVCAnimSet@@...@@AAVCThingCreatureBase@@J@Z in two units; the landed caller 00694890 binds that form.
- 008f4990 ?GetActionAnimSetList@?A0x24560b5b@@YIXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z (right at HEAD). Sources: Ego_r.pdb holds ?GetActionAnimSetList@?A0x..@@YIXAAV?$vector@PAVCAnimSet@@...@@AAVCThingCreatureBase@@J@Z in two units; the landed caller 00694890 binds that form.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00693250 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ACTIONANIMSET/src/00693250.cpp): replace the local CAnimSetVector by std::vector<CAnimSet*> of stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR; default constructor and destructor inline: three zero stores and one tested free) and declare the callee as namespace { void __fastcall GetActionAnimSetList(std::vector<CAnimSet*>&, CThingCreatureBase&, long); }.
- 008f4aa0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ACTIONANIMSET/src/008f4aa0.cpp): the same edit; its own name becomes the file-local ?GetPActionAnimSet@?A0x..@@YIPAVCAnimSet@@AAVCThingCreatureBase@@J@Z, the byte twin of 00693250 in the second unit.
- 008f4b00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ACTIONANIMSET/src/008f4b00.cpp): declare the callee as namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase&, long); } and pass a CThingCreatureBase reference.

## Settled: do not decide again
- The alias table CANNOT bind this name: after blanking the hash two addresses have it. Only two compile units can: unit A = 00693140 (owner) + 00693250 + 00694890 (+ 00694430, which calls 00693250 under the same doubled name); unit B = 008f4990 (owner) + 008f4aa0 + 008f4b00. Form: B_GETEVENT_1 (owner + thin rows).
- The spelling edits above come first and are useful alone (they turn three wrong names into the right ones); each unit follows as its own kit.
- Unit A needs 00694890, which A holds in flight: do not start unit A before it lands. 00694890 carries its own copy of the home (equal to retail).

## Read or inferred
- Read: 00693250, 008f4aa0, heads of both homes, all binders.
- Inferred: that GetPActionAnimSet is also the name of 008f4aa0 (byte twin of 00693250, same callee shape; Ego_r holds the pair in both units).

STATUS: READY TO TRY (00693250, 008f4aa0, 008f4b00 on std::vector; the unit kits WAIT for the landing of 00694890)
