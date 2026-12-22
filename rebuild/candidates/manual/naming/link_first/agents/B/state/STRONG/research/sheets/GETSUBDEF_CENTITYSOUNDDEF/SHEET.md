# GETSUBDEF_CENTITYSOUNDDEF
(One kit with UNIT_0066bc10: B_SOUNDDEF_1, builder B6. Hand-over files: /opt/fable_lane/p9_b5/handoff_SOUNDDEF_for_B_SOUNDDEF_1/.)

## Name
- 0065f604 CDefClassBase::GetSubDef<CEntitySoundDef>: right at HEAD (Ego_r + FableWin). Strong -> pick-any.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 0065f604: SR8's recipe (inline specialization + address helper).
- 00665f90, 0066b040, 006e0be0, 007c04a0, 008c1f70: SR8's recipes; they respell the home. 008c1f70 also adds `#define FABLE_RETAIL_CSOUNDMAP_SHARED_CSOUNDPAIR` (header kit, Recipe changes). 007c04a0's self gains namespace NThingShot (both PDBs).
- 00698a30, 00779ef0, 008643a0: SR8's recipes; their own strong copies (182, 162 and 156 bytes) become the shared pick-any body.
- 00730a00, 0077a180: their pick-any copies differ (51 and 182 v 162 bytes) and are called. No research recipe. B6's trial drafts are /opt/fable_lane/p9_b6/k23/w1_00730a00.cpp and w1_0077a180.cpp (shared headers with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY and CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY); I do not know their grades. The home cannot turn pick-any until both are equal.

## Settled: do not decide again
- 0066b370, 006e3580, 00733b70, 00780d80: right name; rows.tsv shows them as binders.
- 006594bb (no const in the pointer type) and 0066b1d0 (stand-in name) bind the home wrongly. No recipe; they keep their binding lines and follow later.
- 00698b20, 00698c30, 00698e40, 00699090 reach 00698a30 by other spellings. 00698a30 is in an anonymous namespace; leave them.
- 006e0be0's copy of 006e0590 and 00779ef0's copies of 004292c0 and 004294e2 differ from retail at HEAD and stay so; nothing calls them.
- 0071a940 is respelt to CTCParticleAttachmentTracker::SetParticleAsAttached (both PDBs).

## Read or inferred
- Read: recipe objects, HEAD objects, hand-over files, OLD_COPIES.tsv, PDB lists. Not known to me: the results of B6's two trials.

STATUS: READY TO TRY (00730a00 and 0077a180 must compile with an equal copy; everything else graded)
