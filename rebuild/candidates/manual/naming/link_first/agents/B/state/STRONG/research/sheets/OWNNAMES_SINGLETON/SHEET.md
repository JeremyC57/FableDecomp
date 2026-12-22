# OWNNAMES_SINGLETON: rows that sit on CIndexBuffer's, CPackedUIntArray's and one shared CTBaseSingleton name (blocks 44)

Written for HEAD 5af3fec296. No older sheet covers these rows. 9 edited rows, 1 header (add-only opt-in, header.patch). Nothing was compiled.

## Names
- 00ac1ec0 ??0CIndexBuffer@@QAE@XZ and 00a62ac0 ??1CPackedUIntArray@@QAE@XZ are right and stay. They block 24 + 4 uses only because 0046fece, 004ea2ae and 0066c000, 0066c150 define the same names.
- 0046fece ??0CAppearanceModifierGraphics@@QAE@XZ: FableWin.pdb 01937898 + its only caller, landed 0046fe40, binds it.
- 0046fedb ??1CAppearanceModifierGraphics@@QAE@XZ: FableWin.pdb 01937c63 + the same caller. Not in our list; optional.
- 004ea2ae ??0?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ: FableWin.pdb 01c125ff + its only caller, landed 004ea21e; the destructor 004ea2bb behind it has its traits name already.
- 0066c000 ??1?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAE@XZ, 0066c150 ?Clear@..@@IAEXXZ of the same class: both in FableWin.pdb inside the CTCSoundPlayer run (01e80a10, 01e80b50). In retail
  they stand in the CTCSoundPlayer run too, have no caller, and CTCSoundPlayer::PlayAllSoundEvents 0066b370 expands the same body on its CSmallVector<NAnimationEvents::CEvent, 32> (0066ba15). Read: class and element.
  Inferred: which of the two equal bodies is which (the order in FableWin: destructor before begin / end, Clear after them).
- 004360f0, 004a7d00, 009edb70, 009f0710 ??_G?$CTBaseSingleton@V<T>@@@@UAEPAXI@Z with T = CEngineManager, CSkeletalMorphResourceManager, CConsole, CCodeSectionManager: each is the only slot of the table whose
  type information names CTBaseSingleton<T>; every name is in a PDB as ??_G or its ??_E alias.

## Rows to edit (drafts in src/, tests in tests/; symbols in rows.tsv)
- The four CTBaseSingleton rows: the landed 009c5b60 (CFileInstaller) with another T. T is only declared, so the opt-ins 009c5b60 needs for CFileInstaller.h fall away.
- 0046fece, 0046fedb: engine/CAppearanceModifierGraphics.h with the new opt-in FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME (two declarations). Bodies empty: the array member does the work.
- 004ea2ae: explicit instantiation of the traits constructor from engine/CPersistTraits.h, the form of the landed 0046abc4.
- 0066c000, 0066c150: explicit instantiation from engine/CSmallVector.h. Clear is declared only under the two opt-ins named.
- No caller changes: every caller binds its new name already.

## Settled: do not decide again
- If 004ea2ae does not come out as 13 bytes from the shared headers (value initialisation of a class member may add a zero fill), use the model of the landed 004ea2bb: an explicit specialisation with a
  three-pointer CReplaceableMeshes and the constructor body setting them to 0. Say so in the README.
- If 0046fece does not come out as 13 bytes in size mode, leave out the pragma first.
- Homes: 0046fece, 0046fedb, 004ea2ae stay strong or become an explicit instantiation (allowed, outside rule 3). The ??_G rows are pick-any as before.
- The landed tests of 0046fece and 004ea2ae carry their own copy of the body (004ea2ae: naked + __asm, not allowed): replace them. The tests of the four ??_G rows stay.
- Order: no other sheet edits these rows or CAppearanceModifierGraphics.h. If 0046fedb makes trouble, drop it; keep its line in header.patch.

STATUS: READY TO TRY (9 drafts must be compiled; the four ??_G rows are the landed 009c5b60 with another class). Claim 0046fedb, 0066c000, 0066c150.
