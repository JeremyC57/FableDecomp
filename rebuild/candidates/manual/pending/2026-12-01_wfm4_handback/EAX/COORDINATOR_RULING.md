# Coordinator ruling R-WM4EAX-1 (2026-12-02): YES, 0x00C52840 lands in the unit (configuration B)

It is a strict improvement on HEAD: leaf raw-equal, non-strict RM PASS both sides, strict HEAD LEAF_MISMATCH -> new RELOC_IDENTITY
(caused only by the stale 0x00C51A20 catalog label), name_gate FAIL(6) -> FAIL(3) with all three pre-existing, three LOCAL_CLASS
stand-ins removed, and it closes the 0x00C4E2F0 split. The `SetEffectProperty_00c68f90` callee spelling is HEAD's landed spelling, not
introduced by this unit; its SDK respell (?EAX4FXSlot@CEAXListener@@..., NAME_FIXES_QUEUE land1120nf165) is the queued cluster port
F-WM4EAX-1. Conditions for the fix round:
1. VERDICTS.tsv: 00c52840 ready (R-WM4EAX-1), consistent with RESULTS ACCEPT.
2. DEBT.tsv: one line for the kept _00c68f90 spelling (-> F-WM4EAX-1), one for the strict RELOC_IDENTITY cause (0x00C51A20 label;
   if a relabel.tsv line for 0x00C51A20 in PDB / SDK spelling clears it, add that line instead and re-grade strict).
3. EXPECTED_MOVES per stage: UNITS/EAX/EXPECTED_MOVES.tsv = the moves the land_all tracker sees after the UNITS run alone (against the
   pre-unit base); NEW/EXPECTED_MOVES.tsv = the moves the tracker sees after the NEW row lands on top. Take both from real dry runs.
4. GATES.md name_gate statements per configuration actually landed.
5. The coordinator closes HOLDS line 323 (0x00C604E0) and lands NEW straight after UNITS.
