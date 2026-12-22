# bribe (homes 007b42d0, 007b5370; Option S unit)

## Names
- 007b42d0 CPersistTraits<CCrimeWaitingForBribe>::TransferBinaryIn(CMemoryDataInputStream&, CCrimeWaitingForBribe&): Ego_r.pdb 007B4EE0, FableWin.pdb 026E2830 (read).
- 007b5370 GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe>(...): Ego_r.pdb 007B5550, FableWin.pdb 026E2700 (read).
- 007b5470 CPersistContext::TransferVector<CCrimeWaitingForBribe>: caller 007b3760 already spells it with the allocator form; same template as the landed siblings (read).

## Rows to edit
- 007b42d0 = OWNER: recipes/007b42d0.cpp (both bodies: the member under auto_inline(off), then the explicit instantiation). Stays strong; IDENTICAL to the landed home (objects on disk).
- 007b5370 = THIN: land thin/007b5370.cpp. recipes/007b5370.cpp is the same unit with the other Leaf line and only shows that it grades. Its body is pick-any in the unit.
- 007b5470: recipes_draft/007b5470.cpp (NEVER COMPILED): landed sibling 006c9ee0 with this element type. It binds 007b5370 under a stand-in today, so it must change in the same kit. Its other callees: 007b4bb0 clear (right home name), 007b3b80 GFSerialiseVectorBinaryOut.

## Settled, do not decide again
- Owner is 007b42d0, not 007b5370: the strong body belongs to its own address and nothing else is strong in the unit.
- Parents first: the landed owner emits no strong copy of another landed row (read from its object). Say "none" in the README.
- If the draft 007b5470 does not match: include engine/CCrimeWaitingForBribe.h before the instantiation (GetCount needs sizeof) before trying anything else.
- 007b3b80 still has the self ...@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@VCCrimeWaitingForBribe@@@std@@@Z. Its right form is the one 007b5470 will bind (rows.tsv; engine/CPersistContext.h declares it so). Until a kit respells it, 007b5470 needs a reloc_bindings line for it. Separate follow-up; not claimed.
- First Option S kits get a look by A before queueing.

STATUS: READY TO TRY (007b5470 must be compiled; the unit is RELOCATION_MATCH for both rows)
