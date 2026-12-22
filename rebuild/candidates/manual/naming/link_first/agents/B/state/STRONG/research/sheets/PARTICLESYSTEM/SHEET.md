# PARTICLESYSTEM

## Names
- 00af5690 CParticleSystem::DeleteDecal(list<CDecal*>::iterator&); 00af58d0 CParticleSystem::ClearAllDecals(CEnginePrimitiveHandle&): both PDBs, namespace NParticleEngine (iterator in retail's STLport spelling).
- 00af5430 ClearDecal, 00af5770 DeleteAllDecals, 00af7c10 ~CDecal: right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00af5430 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PARTICLESYSTEM/src/00af5430.cpp): owner of the unit: use the draft (ClearDecal, DeleteDecal, DeleteAllDecals, ClearAllDecals in retail's order). [HELD: inflight LANE_B7]
- 00af5690 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PARTICLESYSTEM/src/00af5690.cpp): thin row, use the draft.
- 00af5770 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PARTICLESYSTEM/src/00af5770.cpp): thin row, use the draft. [HELD: inflight LANE_B7]
- 00af58d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PARTICLESYSTEM/src/00af58d0.cpp): thin row, use the draft.
- 00af7c10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PARTICLESYSTEM/src/00af7c10.cpp): use the draft: the empty body moves to engine/CDecal.h, the row keeps a harness that calls the destructor. [no claim line yet: claim it]

## Headers
- engine/CDecal.h: new opt-in FABLE_RETAIL_CDECAL_DTOR_BODY (text in src/HEADER_CDecal.txt). Two rows define it: 00af5430 and 00af7c10.

## Settled: do not decide again
- Option S unit, owner 00af5430. Why a unit: both PDBs put the four functions of CParticleSystem next to each other and 00af5770 expands DeleteDecal.
- ~CDecal: rule 3, not the compiler-generated decision (~CDecal is user-declared in both PDBs). Retail 00af5770 expands it and 00af5690 calls it, so the unit needs the body visible. The only landed emitters are this unit and the home.
- If the harness gives ~CDecal short, with the member destructors as calls, use `delete[] p` as harness: B_STRONG_1 needed that for 006b5b00.
- Main: 00af5430 and 00af5770 are on LANE_B7's list; release them to this kit or give the kit to B7.
- The second unit (five callers) can follow: its names become right only after this kit.

## Read or inferred
- Read: recipes, trial objects, retail call targets of all callers.
- The unit text (with the destructor's body in the source file instead of the header) graded RELOCATION_MATCH for 00af5770 and 00af58d0. In the same object all five functions, ~CDecal included, have the retail bytes (read from the object, relocated fields left out). Not compiled: the header form, the harness.

STATUS: READY TO TRY (header opt-in; compile the unit and 00af7c10 from src/)
