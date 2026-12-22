# HDR_COUNTED
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 005c04bf (size, 44 bytes): `public: __thiscall CCountedPointer<NInventory::CPerItemData>::~CCountedPointer<NInventory::CPerItemData>(void)`. Sources: FableWin; 10 landed binders. Self right. two PDB names on one address: ~CCountedPointer (10 binders, current self) and ReleaseData (3 binders). The destructor is `{ ReleaseData(); }`. RULED (main): keep ~CCountedPointer, respell the three
- 0098ba10 (speed, 11 bytes): `public: static void __fastcall CCountedPointer<CShaderResource>::DeleteData(void *)`. Sources: FableWin; 1 landed binders. static DeleteData of CCountedPointer<CShaderResource>; an earlier held kit has a source (recipe column)
- 00443540 (speed, 63 bytes): `public: static void __fastcall CCountedPointer<NPlayerGui::CDrawCombatMultiplier>::DeleteData(void *)`. Sources: FableWin; 1 landed binders. CCountedPointer<CDrawCombatMultiplier>::DeleteData, a virtual-delete body; the self Catch_0047e8cc is a wrong guess
- 004da6f7 (speed, 5 bytes): `public: __thiscall CCountedPointer<CTCLightningNode::CLightningBranch>::~CCountedPointer<CTCLightningNode::CLightningBranch>(void)`. Sources: FableWin; 1 landed binders. ~CCountedPointer<CLightningBranch>: 5-byte forward to ReleaseData; the self `Forward` goes. 007f2dc0 is speed code: its copy cannot be the 5-byte body
## Rows: 18 at most to edit (5 certain, 13 only if the compare differs, 0 mode mismatch)
- certain: 00443540 004da6f7 005c04eb 0098b860 0098ba10
- compare first, likely no edit: 00444130 005bf00b 005c0e41 005c12a1 005c1390 005c1946 005c19a3 005c20d8 005c2118 005c2a5c 005c2aa9 005c2ad8 007f2dc0
- measured equal, NO edit: 005c2831
- switches used: FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (engine/CCountedPointer.h); FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY (engine/CCountedPointer.h). Define before the first include of that header.
- have a claim line, ask first: 0098b860
- also named in a kit or older sheet: 005c2118 (booltraits), 0098b860 (B_STRONG_2)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 3 homes and the edited binders)
