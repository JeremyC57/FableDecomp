# PAIR_CCHARSTRING_DTOR: destructor of std::pair<CCharString, CCharString> and clear() of the list base over it

## Names
- 00591f62 ??1?$pair@VCCharString@@V1@@std@@QAE@XZ. Ego_r.pdb and FableWin.pdb. Proven by use: the list of 00593764 is the one whose destructor 00593b03 is landed as ~_List_base<pair<CCharString, CCharString>>.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00591f62 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PAIR_CCHARSTRING_DTOR/src/00591f62.cpp): the shared pair and CCharString, with an emitting helper (form of landed 005f8736); new self.
- 00593764 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PAIR_CCHARSTRING_DTOR/src/00593764.cpp): explicit instantiation of the shared list base (form of landed 0042a18f); new self.

## Settled: do not decide again
- The 30 other definers have the same implicit destructor from the shared header. They stay; compare them with the new home once.
- The deleting destructor 00592701 has no caller in the exe: VC7.1 emits it with a dllexport or debug-style use; not needed for these rows.

## Read or inferred
- Read: both rows, 00593b03, retail bytes, a call scan of the exe.

## Check against the present HEAD (SR26)
- The two rows are unchanged and not held. 00592701 has a generated name now and is in A_INFLIGHT; it calls 00591f62 under a private name: alias, leave.
- 0076eb00 (a definer) changed with B_CONSTRUCT_1: compare only. Fits in one kit with STLHOMES_1.

STATUS: READY TO TRY (compile both: 00593764 must call ~pair, not expand it)
CHECKED AT 5af3fec296
