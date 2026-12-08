# Overlay for 0x00C2CBD0 (B12B run 16)
libpk/CEventScript.h -- copied from the CURRENT repo header (2026-12-08), one add-only opt-in:
- FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER: the owner (+0x04) is CEventScript's first data member and CScriptRoot is a
  data-less interface (implicit default ctor). Default branch unchanged; under the opt-in the existing
  `sizeof(CScriptRoot)==8` assert is replaced by `sizeof(CScriptRoot)==4` + `offsetof(CEventScript,m_pOwner)==4` (the other
  asserts hold unchanged); pin_asserts.py pinned the 7 shifted asserts (FABLE_STATIC_ASSERT_AT(76..82, ...)).
  Evidence: retail 0x00C2CBD0 loads the owner argument after `push esi ; mov esi,ecx ; mov [esp+4],esi` -- the order VC7.1 gives a
  member initialised after an EH-stated base (landed siblings 0x00C1F640 CHashedItem, 0x00C1F720..0x00C1FBE0, same libpk family,
  same prologue); with the owner inside the inline root ctor (default branch) VC7.1 hoists the load above `push esi`
  (pass 23's 132v132 10-byte residue, ~80 receipts). The root vtable 0x012B463C is slots 0..6 _purecall + the deleting
  destructor 0x00C2C710; its destructor 0x00C2C700 only stores the vtable (an interface, no data).
  Header users: none landed (no rebuild/src file includes libpk/CEventScript.h; the pass-23 macro is also defined by
  libpk/CSegmentFile.h, which includes only PKCTRRedblackTree.h). Not an A-area header.
  Second source: retail 0x00C2CD10 is the root's out-of-line default ctor (`mov eax,ecx ; mov [eax],12B463Ch ; ret`, no owner),
  byte-equal to the ??0CScriptRoot@@QAE@XZ this opt-in makes the TU emit.

src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp (row folder, not hdr/) is a copy of the parent row source 00c2cbd0.cpp so the funclet include resolves from the overlay before landing; the landed parent file name is the coordinator's choice (adjust the #include if it differs).
