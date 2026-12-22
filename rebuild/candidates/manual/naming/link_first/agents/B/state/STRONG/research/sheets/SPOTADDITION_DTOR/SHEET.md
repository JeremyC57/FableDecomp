# SPOTADDITION_DTOR: CTCTavernGameSpotTheAddition: destructor and deleting destructor

## Names
- 007d9ef0 ??1CTCTavernGameSpotTheAddition@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (compiler-generated); the caller 007d9ed0 is slot 0 of vtable 0126F814 (RTTI .?AVCTCTavernGameSpotTheAddition@@).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 007d9ef0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SPOTADDITION_DTOR/src/007d9ef0.cpp): implicit destructor on the shared header (KnickKnacks +0x110 is freed, then ~CTCTavernGame as a tail jump).
- 007d9ed0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SPOTADDITION_DTOR/src/007d9ed0.cpp): ??_G of the same class.

## Settled: do not decide again
- The destructor is implicit: Ego_r.pdb and FableWin.pdb both flag it COMPGEN (type records, read) and retail stores no vftable of its own. Owner rule of 2026-12-19, landed form 0x004E13DF.
- No optimize pragma: retail pops free with `add esp,4`.
- If the copy in 007d9ed0 does not compile (a base without a usable copy constructor) use `delete new CTCTavernGameSpotTheAddition(*thing);` with a CThing& argument: the constructor 007d8da0 is landed under the PDB name and stays a call.
- The constructor row 007d8da0 keeps its local model; no thin row on it (route gthin is not approved).

## Read or inferred
- Read: both rows, 007d8da0, 007d7ec0, the header, retail bytes of 007d9ef0.
- Inferred: that the vftable of the shared class pulls only names that have a landed definer.

## Check against the present HEAD (SR26)
- Both rows are unchanged and not held; the destructor is [COMPGEN] in FableWin.pdb (tpi_flags.py, run again) and 0126f814 slot 0 holds 007d9ed0. Fits in one kit with MEMBERHOMES_1.

STATUS: READY TO TRY (both rows)
CHECKED AT 5af3fec296
