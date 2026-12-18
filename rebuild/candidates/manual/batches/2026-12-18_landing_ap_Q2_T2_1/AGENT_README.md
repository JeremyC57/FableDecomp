# Kit Q2_T2_1: eight STLport members spelt from the header retail compiled (PILOT-T2), 8 rows, 8 tracker moves

Producer Q2 (PLAN7, lane B), queue item 2, PILOT-T2: the 40 STL records of plan7/queue/PILOTS.tsv, rulings R7d / R7e (an STLport
spelling's evidence is the vendor header retail compiled, as STLport 4.6.x in stlport/fable_*.h). Built at aace8623cb with
`respell_batch.py prep` / `build`. No shared header changes.

**Tool first.** `hport.py plan` on the 40 addresses: 0 decisions (29 name_evidence_too_thin, 11 not_open). Everything here is a hand port.

**Method.** Each self row drops its row-local stand-in and defines the member from the shared STLport header. Template members are
emitted by explicit instantiation. The non-template inline comparison uses the 0x0041C780 scaffolding (one out-of-line use under
`#pragma inline_depth(0)` in an anonymous namespace). No template argument is guessed: every T is the one in the landed caller's
reloc_bindings spelling (the witness row is named in each row's Identity line and in DECISIONS.tsv).
- 0x0041C820 `std::_Rb_tree_base_iterator::operator==` (stlport/fable_map.h; witnesses 0x00CBFB7D / 0x0041E6D3).
- 0x0042899B `_List_iterator<NUISystem::CActionParam*, _Nonconst_traits<..> >::operator--(int)` (fable_containers.h, the 0x0041E6D3
  opt-ins FABLE_RETAIL_STLP_LIST / _LIST_REVERSE). Its behaviour test linked the old `op_dec_post_0042899b` symbol and is now a
  self-contained model of the STLport postfix decrement (same PassPattern).
- 0x00429CEA `_Rb_tree_iterator<..>::operator++()` for map<CCharString, unsigned long>
  (fable_map.h, the caller TU's `#pragma optimize("s", on)` kept). HAND.tsv maps the stand-in `_Helper` callee to
  `?_M_increment@?$_Rb_global@_N@std@@..` (0x004292C0).
- 0x0040E2D0 `__copy<CActionInputControl*, ..., int>` (fable_containers.h random-access __copy; witness 0x004129F0).
- 0x0040F5B0 `uninitialized_fill_n<CWideString*, unsigned int, CWideString>` (the header's __fastcall opt-in
  FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE; witness 0x004126E0). HAND.tsv maps `?Assign@ULSlot@@QAEXK@Z` to
  `??0CWideString@@QAE@ABV0@@Z` (0x0099B720).
- 0x00414DE0 `vector<CCharString>::vector(const allocator<CCharString>&)` (witness 0x00CBFB7D; was `CIndexBuffer::CIndexBuffer(int)`).
- 0x004127E0 `deque<ETutorialCategory>::_M_push_back_aux_v` on stlport/fable_deque.h (the 0x0059B576 recipe; witness 0x0040B790,
  protected `IAE`). Its callee is 0x00411630, below.

**Access change on 0x00411630 `_M_reallocate_map`.** STLport 4.6.2 stl/_deque.h declares it under
`protected:                        // Allocation of _M_map and nodes`, as
`void _M_reallocate_map(size_type __nodes_to_add, bool __add_at_front);`, after `_M_reserve_map_at_back` / `_M_reserve_map_at_front`.
The shared stlport/fable_deque.h has the same protected declaration, which is what the 0x004127E0 caller now compiles against. The
row-local deque model of 0x00411630 had it public. One `protected:` / `public:` pair around that declaration changes the spelling
- before: `?_M_reallocate_map@?$deque@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAEXI_N@Z`
- after:  `?_M_reallocate_map@?$deque@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@IAEXI_N@Z`
Only the spelling changes: respell_batch proves the row under the rename (OWNERS / LEAFEQ.tsv). The protected `_M_push_back_aux_v`
of the same release is already bound `IAE` at 0x004127E0 by the landed caller 0x0040B790.

**Gate step 4** (`pl_regrade.py`, before the gate): 8 of 8 rows MATCH / RELOCATION_MATCH + PASS.

**Moves (8), all split_unknown -> agree_std:** 0040e2d0, 00411630, 004127e0, 00414de0, 0041c820, 0042899b, 00429cea, 0040f5b0.

**Gate.** `KIT_Q2_T2_1_GATES_PASS` on the third run at base aace8623cb (logs/gate_Q2_T2_1.log).

**Gate history.** Two gate runs stopped at the strong-definition pre-check (gate step S2_CST: a landed object defines a new self of the
kit as a pick-any copy whose bytes differ, and its own code references that copy). Five records were dropped; each self row still grades
MATCH / RELOCATION_MATCH against retail, but the caller TU's copy of the same member is not retail's:
- 0x00429CFB `_Rb_tree_iterator<pair<const unsigned long, NUISystem::CUIState>, ..>::operator++()`: landed 0x00622A00 emits it (62 bytes,
  `_Rb_global<bool>::_M_increment` expanded) for its `insert_unique(iterator, const value_type&)` COMDAT; retail 0x00429CFB is 17 bytes
  with the call.
- 0x0041C830 `_Rb_tree_base_iterator::operator!=`: landed 0x0041E6D3 and 0x00CBFB7D emit 18-byte copies; retail is 22 bytes.
- 0x0040E350 `__copy<CDateAndTime*, ..., int>`: landed 0x0047FE83 / 0x0059AEAF emit 51 / 52-byte copies; retail is 72 bytes. (The old
  row was named for CActionInputControl; the witnesses say CDateAndTime.)
- 0x00412970 `vector<CDateAndTime>::push_back` (and with it the binder record 004125a0): landed 0x0047FE83 emits a 55-byte copy with a
  second relocation; the self is 64 bytes.
Each waits until the caller TU emits retail's body (an Option S thin row of the caller unit or a shared header body) or the gate accepts
the copy.

**Left in the pilot (32, measured, not staged; the five above included).**
- The template T is a stand-in: 0040e9a0 `fill<SCameraTagEntry>` (really pair<float, CSubtitledMessage::CCameraTag>). Waits until the
  element type has its own name (coordinator).
- Binders are row-local list / tree / map models that need rewriting: 0041c780 (5 CRetailListOd binders), 0041c7b0 (binder 0x009F7C20,
  element unknown), 0042ab1c, 0042b755, 0042b467, 0042ad34, 0042a82b, 0042b4f3, 0040f020 (the CVectorMap / CInterfaceMap family), 0040e130,
  0040f0a0, 0040f2c0, 00411a10, 004129f0, 004294e2, 0042a34e, 00429b02, 00429b52, 0042a168, 0042adb6, 0042ae0e, 0042b6dc.
- The list find trio 0x0042A291 -> 00429418 (and the 0x0042A2EC / 0x0042B2EA pairs for 004294ac / 0042a77f): a second T2 kit with the
  0x0041E6D3 out-of-line list find recipe.

## Landing
- Queue subject: `land: Q2_T2_1, eight STLport members spelt from the header retail compiled (PILOT-T2), 8 rows, 8 tracker moves (PLAN7 kit Q2_T2_1)`
- Body: `Eight rows drop row-local stand-ins and define their STLport 4.6 member from the shared stlport headers (explicit instantiation; the 0x0041C780 scaffolding for the non-template iterator comparison). Every template argument is the landed caller's reloc_bindings spelling. 0x00411630 _M_reallocate_map becomes protected, as STLport 4.6.2 _deque.h declares it. Tool first: hport planned none. No shared header changes. Built at aace8623cb: 8 moves to agree_std.`
