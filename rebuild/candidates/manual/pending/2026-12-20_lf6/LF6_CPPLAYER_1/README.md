# LF6_CPPLAYER_1: CPlayer::InitModeViewHero's local CCountedPointer model retires onto the shared header, so its copy of the CCountedPointer<NCameraModes::CBase> constructor and its deleter reference take their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPPLAYER_1.tsv`, `logs/edits.patch`). Built at db00df9013. Gated at db00df9013: `KIT_LF6_CPPLAYER_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0056C0F0 `?DeleteData@?$CCountedPointer@VCBase@NCameraModes@@@@SIXPAX@Z` (was `?`).

**Headers.** None changed. The row defines the existing opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY before engine/CCountedPointer.h (DeleteData declared only; its home row 0x0056C0F0 defines it).

**Lead** (coordinator, follow-up to LF6_CPCALL_2): that kit's step 6b listed 0x00636E90 as the one pre-existing pick-any copy of ??0?$CCountedPointer@VCBase@NCameraModes@@@@QAE@PAVCBase@NCameraModes@@@Z that was comdat_cmp DIFFERENT from the home 0x0056C880.
**What differed.** Same 78 code bytes, same selection (2), same relocation count (2), offsets and types (+16 type 20 REL32 ??2@YAPAXI@Z; +38 type 6 DIR32). The only difference was the symbol the DIR32 at +38 names: the count block's deleter. The home and the 7 identical copies name ?DeleteData@?$CCountedPointer@VCBase@NCameraModes@@@@SIXPAX@Z; 0x00636E90's local model named the made-up ?Destroy_0056c0f0@@YIXPAX@Z, which no landed object defines (link_probe2 unresolved). Both name retail 0x0056C0F0, so a linker that picked that copy would run the same constructor body, storing the same deleter address in retail; in our link the made-up name was an unresolved reference.
**Edit.** The local SCountBlock / template CCountedPointer model and the Destroy_0056c0f0 declaration go; the row includes engine/CCountedPointer.h with FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY. The leaf stays RELOCATION_MATCH (301 bytes, the same grade as HEAD), and its inlined count-block store at +0xE1 now names DeleteData's PDB spelling.
**Object.** The copy of the constructor is now comdat_cmp IDENTICAL to 0x00698D10's (which the CPCALL_2 gate read IDENTICAL to the home). Two COMDAT changes: the local ??0SCountBlock@@QAE@PAX@Z helper leaves, and the header's ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z comes in its place (no self row). The object also gains the header's ~CCountedPointer<NCameraModes::CBase> copy (??1?$CCountedPointer@VCBase@NCameraModes@@@@QAE@XZ, home 0x0056C8D0). That copy is comdat_cmp IDENTICAL to the home's object and to 0x00698D10's, which the sibling rows 0x00698D10 / 0x00699970 / 0x0069E5D0 also emit.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 2, NOADDR 6); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x00636E90; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2 / 3: the made-up ?Destroy_0056c0f0@@YIXPAX@Z (unresolved) leaves; 0x00636E90 now binds the PDB spelling that the row 0x0056C0F0 defines, and all pick-any copies of the 0x0056C880 constructor read IDENTICAL.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0056c0f0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPlayer::InitModeViewHero's local CCountedPointer model retires onto the shared header, so its copy of the CCountedPointer<NCameraModes::CBase> constructor and its deleter reference take their PDB spellings, 1 rows, 1 tracker moves (LF6 kit LF6_CPPLAYER_1)`
- Body: `Link-first follow-up to LF6_CPCALL_2: CPlayer::InitModeViewHero 0x00636E90 had a local CCountedPointer model. Its copy of the CCountedPointer<NCameraModes::CBase> constructor named the counted pointer's deleter by a made-up, unresolved spelling. The row now uses engine/CCountedPointer.h, the copy matches the home 0x0056C880, and the deleter binds its PDB spelling. Built at db00df9013: 1 moves expected (split_fixable -> agree_pdb).`
