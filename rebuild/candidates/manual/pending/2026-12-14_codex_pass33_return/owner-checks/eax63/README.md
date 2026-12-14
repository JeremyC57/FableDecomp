# Listener context and the two historical caller records

Use the separate 00c64420 setter. Its 426 bytes, six GUID references and 1,440 listener cases pass. The older isolated 00c67ae0 caller is a diagnostic only. Its compiler emits an extra mov ecx,ebp at +EF before the air absorption call, giving 290 bytes instead of 288. Visibility of the distance setter restores the exact instruction stream.

Both GameCODA 2.10 archives put 00c67ae0 and 00c645d0 in EAX4Translation.obj and distinguish 00c60410 in EAXListener.obj. See rows/00c64420/compatibility/guarded/SDK_OWNERS.tsv. CATALOG.tsv records eight old and corrected names with their evidence. Apply EDIT_SCOPE.tsv together, including the seven operand changes and eight missing self records. The destructor at 00c60930 is among the callers. The witness at 00c61610 already used the right spelling.

## Integration

Apply Option S from EXTRA_RULES R3 step 3 and GOTCHAS. Use the two existing source and test paths from UNIT.tsv in this mirror. Retain both member records and link only 00c67ae0.obj, excluding standalone 00c645d0 and earlier alternate objects. The historical file paths are intentional. The local build_candidates.ps1 is a two-record excerpt for the checker. Never overwrite the project catalog with it. The assigned setter remains a single strong definition. This is a tested local proposal, pending application by the coordinator.

Run seax63.py, seaxproof63.py and slabels63.py from pass33 with the lane Python. The two 3077 builds produce equivalent code sections. The unmodified s_unit_check.py verified the member definition with --objdir. The standalone tests pass 750 and 4,500 cases. The combined driver passes 2,889 cases in each production order with seven objects implementing eight functions. REPLAY.tsv and LIVE_FIELDS.tsv check 2,643 bytes and 70 fields per order, including calls to the assigned setter from 00c67ae0 at +D4 and 00c683c0 at +9D. GATES.tsv and COPIES.tsv record the additional checks. No checker exception or shared tree edit is needed.
