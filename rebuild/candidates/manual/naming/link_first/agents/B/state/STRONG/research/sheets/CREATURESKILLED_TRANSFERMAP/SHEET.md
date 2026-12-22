# CREATURESKILLED_TRANSFERMAP: CPersistContext::TransferMap<long, unsigned long>(name, map)

## Names
- 005d8c6a ??$TransferMap@JK@CPersistContext@@QAEXPBDAAV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@@Z. FableWin.pdb has this overload (one PDB: note it); its callee 005d8978 is landed as the three-argument overload with the default value (Ego_r.pdb and FableWin.pdb), and landed 00757160 is the same pair for another map. The caller passes CTCInventoryStats::CreaturesKilled, whose binary form 005d8978 reads as map<unsigned long, long>.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 005d8c6a (draft, NOT compiled: /opt/fable_lane/sr/sheets/CREATURESKILLED_TRANSFERMAP/src/005d8c6a.cpp): the two-argument overload over the three-argument one (form of landed 00757160); new self.
- 005d7fab (draft, NOT compiled: /opt/fable_lane/sr/sheets/CREATURESKILLED_TRANSFERMAP/src/005d7fab.cpp): CreaturesKilled is a map<unsigned long, long>; calls TransferMap.

## Settled: do not decide again
- CPersistContext stays the small local model of landed 00757160: engine/CPersistContext.h declares only one named overload, and its opt-ins pull in the bodies.

## Read or inferred
- Read: both rows, the callee, landed 00757160.

STATUS: READY
