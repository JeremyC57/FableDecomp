# CWOUND (homes 007572d0, 00757340; Option S unit)

## Names
- 007572d0 CTCWound::CWound::GetWoundStrength() const and 00757340 ::GetScarStrength() const, both protected and nested in CTCWound: both PDBs and engine/CTCWound.h (read).
- 00757440 CTCWound::CWound::UpdateDecal, protected (IAE, not QAE): both PDBs (read).

## Rows to edit
- 00757570 Update = OWNER: recipes/00757570.cpp (the two getters under auto_inline(off), then Update). Self unchanged.
- 007572d0, 00757340 = THIN: thin/<addr>.cpp, new selves.
- 00757440: recipes_draft/00757440.cpp (NEVER COMPILED): new self; its row-local class goes, engine/CTCWound.h instead. The owner calls it with the protected spelling, so it must land in the same kit.
- 00757760 CTCWound::FrameUpdate: recipes_draft/00757760.cpp (NEVER COMPILED): only two callee names change (Update 00757570, Kill 007573c0). It binds the owner under a stand-in today.

## Settled, do not decide again
- The owner is the caller 00757570, not a home: the body order (getters first, not inlined) is what grades, and B7 graded this form. Both getter bodies are IDENTICAL to the landed homes (objects on disk).
- Parents first: the landed owner's strong getter copies are stand-ins of exactly these two homes and disappear here; no strong copy of any other row (read from its object).
- 007573c0 Kill has the right self; only its binder 00757760 is wrong.
- If the draft 00757440 clashes with a type of the header (CRGBColour, CCompositeBlendDesc): keep the present body and write `protected:` before UpdateDecal in its nested class. The bytes cannot change then. No class name is invented.
- 00757440 and 00757760 have no open claim: claim them with the kit.
- First Option S kits get a look by A before queueing.

STATUS: READY TO TRY (00757440 and 00757760 must be compiled; the unit is RELOCATION_MATCH)
