# CX_D8_PKCTRMorphable_1

Base: 67c34f06e3dfe764490be0eeed65a07e0d44a3ee

## Scope and evidence

24 owners in rows.txt. The 12 methods move from standin to agree_descriptive. The 12 unwind rows move from standin to agree_std. No LEFT entries. The replay found the same 43 multiple bindings.

Retail table 012b2dec slots 0, 1 and 4 through 13 identify the same methods in PKCTRMorphable.cpp at lines 26, 32 and 74 through 128. Their implementation pointer at +4 dispatches to the corresponding slots of the interface in libpk/PKCTRList.h. The class and signatures use the existing guarded model in libpk/PKCTRMorphable.h. The constructor, destructor, MorphToArray and MorphToTree stay as they were. DECISIONS.tsv gives the slot evidence. The descriptive status reflects the source of these names.

Header claims: none. Eight shared rows with C are listed in SHARED_ROWS.tsv. The unlisted rows 01211f47, 01211f59, 01211f6b, 01211f7d, 01211f8f, 01211fa1, 01211fb3, 01211fc5, 01211fd7, 01211fe9, 0121202b and 0121203d are the compiler cleanups for the twelve Codex parents. EH_PARENTS.tsv preserves that ownership. The old identifier search covered both source and tests. The unchanged constructor is outside this edit. All eight affected tests use the corresponding source bodies. Coverage includes logging and repair paths with and without a logger, and the return value.

## Proof

The batch mapper missed associative local labels when the parent changed. For the same compiled objects I paired the EH handler and local labels by COFF index, section, offset, type and storage class. Each of the 24 whole objects and each leaf passed with these maps. See logs/object-proof.tsv and LEAFEQ.tsv. No source retry. Strict leaf and behavior checks passed for 24 distinct owners with RELOCATION_MATCH. HDR_AS_HEAD.txt identifies the 12 existing CString warnings. The header comparison found no new warnings or notes across 32 files. The pick-any checks give eight EQ and 64 NOADDR both before and after. No old references were left by the orphan check.

The first gate found both the renamed parent and its EH alias in the explicit self table. SELF_MULTI_OK.tsv records the twelve pairs. The original tracker already gives each parent and cleanup the same leaf, with the cleanup explicitly listed in self_symbols.tsv. Each final symbol covers the same two addresses. Only the documentation of these pairs changed after that stop.

## Gate

KIT_CX_D8_PKCTRMORPHABLE_1_GATES_PASS

The gate reproduced all 24 expected moves. The eight strong-definition hits were existing debts. There were zero new clashes. The owner link returned zero, with no duplicate symbol errors. See logs/gate.log.

## Landing

Queue subject: `land: Name PKCTRMorphable dispatch methods and their cleanups (Codex kit CX_D8_PKCTRMorphable_1)`

Body: Use the declared container interface and retail slots for the two type queries and ten operations. Preserve all twelve existing unwind associations and test the renamed methods directly.
