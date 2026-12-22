# LIBPK_WIDESTRING: libpk wide string: assignment, the two constructors, and the records that hold one

## Names
- 00c16950 ??4PKCWideString@@QAEAAV0@ABV0@@Z. Landed 00c16970 (?operator=(const unsigned short*)) and its notes: 00c16950 is the assignment from another string, `Assign(other.text)`. 00c16820 lands as ?Assign@PKCWideString_00c16820@@.. (the class with an address suffix), and 00c16970 binds ?Assign@PKCWideString@@QAEXPBG@Z. The "intelligent pointer of a creature" of the old text has no evidence. libpk has no PDB: descriptive.
- 00c16820 ?Assign@PKCWideString@@QAEXPBG@Z. Landed 00c16970 (?operator=(const unsigned short*)) and its notes: 00c16950 is the assignment from another string, `Assign(other.text)`. 00c16820 lands as ?Assign@PKCWideString_00c16820@@.. (the class with an address suffix), and 00c16970 binds ?Assign@PKCWideString@@QAEXPBG@Z. The "intelligent pointer of a creature" of the old text has no evidence. libpk has no PDB: descriptive.
- 00c168b0 ??0PKCWideString@@QAE@PBG@Z. Landed 00c16970 (?operator=(const unsigned short*)) and its notes: 00c16950 is the assignment from another string, `Assign(other.text)`. 00c16820 lands as ?Assign@PKCWideString_00c16820@@.. (the class with an address suffix), and 00c16970 binds ?Assign@PKCWideString@@QAEXPBG@Z. The "intelligent pointer of a creature" of the old text has no evidence. libpk has no PDB: descriptive.
- 00c16900 ??0PKCWideString@@QAE@ABV0@@Z. Landed 00c16970 (?operator=(const unsigned short*)) and its notes: 00c16950 is the assignment from another string, `Assign(other.text)`. 00c16820 lands as ?Assign@PKCWideString_00c16820@@.. (the class with an address suffix), and 00c16970 binds ?Assign@PKCWideString@@QAEXPBG@Z. The "intelligent pointer of a creature" of the old text has no evidence. libpk has no PDB: descriptive.

## Rows to edit (9; symbols and opt-ins: rows.tsv)
- 00c16950 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c16950.cpp): the shared class; new self.
- 00c16820 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c16820.cpp): the shared class (claim it: not in the 586 list); new self.
- 00c49100 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c49100.cpp): the +0x14 member is a PKCWideString.
- 00c2d5e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c2d5e0.cpp): the request's name is a PKCWideString.
- 00c168b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c168b0.cpp): constructor from text on the shared class; new self.
- 00c16900 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c16900.cpp): copy constructor on the shared class; new self.
- 00c47f10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c47f10.cpp): the request's name is a PKCWideString.
- 00c48770 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c48770.cpp): it is the record's copy constructor (it calls a copy constructor, and landed 00c48e00 binds it as one); new self = that binding.
- 00c48e00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_WIDESTRING/src/00c48e00.cpp): the record's string is the shared class.

## Settled: do not decide again
- In 00c2d5e0 the record SThemeRequest is assigned as a whole: its implicit operator= calls the string's, as before.
- 00c48770: no EH frame is expected, since nothing after the string's copy can throw. If VC7.1 adds one, hide ~PKCWideString there.

## Read or inferred
- Read: all bodies named here.
- Inferred: "text" for the getter.

STATUS: READY TO TRY (compile the constructors 00c168b0 / 00c16900 and 00c48770 first)
