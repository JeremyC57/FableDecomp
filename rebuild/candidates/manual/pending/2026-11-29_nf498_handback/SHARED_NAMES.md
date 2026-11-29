# NF498 item 7: the big shared-name groups

The tracker's shared-name rule turns any non-PDB name that is the only spelling of several addresses into `standin` / T3 (it can be
right at most once). These counts are from the `work/st_base2` snapshot. There are no bytes here.

## 485 addresses, 0x01219E90..0x01224CE0: `_$E1` (dynamic initializers)
- **What they are:** the `.CRT$XCU` dynamic initializers, one per TU that has a global with a constructor.
  - VC7.1 names each TU's initializer `_$E1`, a static (TU-local) compiler symbol.
  - The PDBs name the same functions `dynamic initializer for 'X'` (S_LPROC32 proc names, with no decorated public).
  - All 485 are landed rows whose Leaf is `_$E1`, and each catalog label carries the PDB proc name.
- **So the self name is the compiler's own name, and it is right at every address.** It is shared because it is TU-local, not
  because the identity is unknown.
  - It is the same case as the `?A0x<hash>` anonymous-namespace merge the tracker already makes.
  - The open question per address is which datum X the initializer constructs. Datum names (from the catalog label X):
    - **349** whose X is a `dynamic initializer for 'X'` proc name in BOTH Ego_r and FableWin (`E1_DATUMS.tsv`, `tools/e1datum.py`,
      checked against the obj_functions proc names; 0 are in one set only);
    - 136 with no such proc name: 115 have a stand-in or no label (`g_CStatic_0122a6c0`, `_$E1`, an `_<addr>` suffix), and 21 are
      stand-in globals the PDBs do not name (`g_list`, `g_tree`, `g_scaled`, ...).
    - (An earlier regex on the label alone said 360 named. The proc-name check gives 349.)
    - The check proves the datum name exists in both PDBs. That this address is that datum's initializer rests on the catalog label
      (the rows' own identity notes, e.g. 0x01219E90 gIME).
  - What the rows bind (reloc_bindings, by call site):
    - 377 bind only clean spellings or nothing;
    - 45 bind a stand-in callee or datum (4 with a named datum, 41 with a stand-in datum).
- **Can NF496's 0x0122A9E0 form be scripted over them? Only over the 45 that bind a stand-in, and only once each datum is proven.**
  - The form is "the real datum from its class header plus a qualified base-dtor call". It respells what a thunk BINDS (datum and
    callee). It does not change the thunk's own self name (0x0122A9E0 kept `?GlobalMethodTailThunk_0122a9e0@@YIXXZ`).
  - The 4 with a named datum can go now, if the datum's class has a shared header. The 41 with a stand-in datum need the datum's
    identity first. A PDB S_GDATA32 name at the retail address, plus the class from the constructor the initializer calls, gives
    two sources.
  - For the other 440 the form changes nothing: their bindings are already clean or empty, and their self `_$E1` is correct.
- **Ruling needed (R498-2):** count a `_$E<n>` self as agree_std when the row's catalog label is the PDB proc name `dynamic
  initializer for 'X'` with X not a stand-in. That is 349 addresses (X in both PDB proc-name sets). The other 136 stay open as datum identity.
  - It is a two-line change in naming_status.py: exempt `_$E\d+` from the shared-name rule, and test the catalog label.
  - Applied to the 485, it moves 349 to done with no row edits.

## 65 addresses, 0x012288B0..0x0122AE7E: `_$E2` (atexit destructor thunks)
- **What they are:** the same TUs' `dynamic atexit destructor for 'X'`, i.e. `mov ecx, offset X ; jmp X::~X`. Their datum names
  (from the label): 33 are proc names in both PDB sets, 1 is in neither, and 31 are stand-in or have no label.
- **NF496's form fits this group directly** (0x0122A9E0 is one of these thunks). It can be scripted where:
  - the label's X is named in both PDB sets;
  - the destructor's class has a shared header;
  - the thunk binds a stand-in datum or callee.
- Count: 8 bind a stand-in (all with a stand-in datum, so identity comes first); 36 bind clean; 21 bind nothing. Same counting ruling
  as `_$E1` (R498-2).

## 279: `?Reset@AutoTinyCountedHandle@@QAEXXZ`
- **What they are:** byte-identical bodies of a counted-pointer release (decrement, call vtable slot 1 at zero, clear the slot).
  - The catalog calls them `CIVCountedPointer_Release_<addr>`, with file names like
    `Destval std allocator CIVCountedPointer <T>`.
  - Each address is a separate instance: retail kept them unfolded, so they are probably different templates or inlined
    destructors per T.
- **Evidence state:**
  - 0 of 279 have a caller in reloc_bindings: no landed row calls them under any spelling.
  - 0 sit in an RTTI vftable (`rtti/rtti-vtables-full.tsv`).
  - So nothing in the repo ties an address to its T. They are not init / atexit thunks, so the 0x0122A9E0 form does not apply.
- **Route:** identity research per instance:
  - the unlanded callers' PDB proc names, with the caller's CIVCountedPointer<T> member type from struct_layouts_egor.tsv;
  - or the GameCODA / engine template the body comes from.
  - Once an instance is proven, it gets a scripted respell to `?Release@?$CIVCountedPointer@<T>@@QAEXXZ` (or the PDB form).
  - Until then this is C3: one identity ruling for the template, then per-instance proofs.

## 226 (of a 227-address name): `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`
- **What they are:** deleting destructors (`call <dtor> ; if (flags & 1) operator delete ; return this`) of many unrelated
  classes. The catalog labels name some of them (`CKeyedDefStringTable::scalar deleting destructor`, `CVtable_012b4210`, ...).
- **Evidence state:**
  - 0 callers in the table: they are reached only through vftable slot 0.
  - 0 sit in an RTTI vftable.
  - So these are the no-RTTI vftables, R496-3's domain. NF497 is running the R496-3 pilot.
- **Route:** if the R496-3 pilot holds, each one's vftable (the only code reference, stored by the class's ctor / Alloc) names the
  class, and the self becomes `??_G<Class>@@UAEPAXI@Z` (or `??_E`, by the body).
  - That can be scripted, one vftable per unit, like stream B.
  - The 0x0122A9E0 form does not apply.

## 157: `?Release@CIVCP@@QAEXXZ`
- **What they are:** the same release body as the AutoTinyCountedHandle group, landed under a second made-up name.
  - The catalog says `CIVCountedPointer_Release_<addr>`.
  - 0 callers, 0 RTTI slots.
- **Route:** the same as the 279. The two groups (436 addresses) should take ONE template identity ruling (CIVCountedPointer<T>
  release / destructor) and one per-instance proof method. The 0x0122A9E0 form does not apply.

## The next groups (for scheduling)
| Count | Name | What it is |
|---:|---|---|
| 132 | `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z` | flattened member stand-in |
| 89 | `_Compare@8` | libpk / CODA |
| 74 | `?Clear@List@@QAEXXZ` | C3 |
| 53 | `?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | deleting destructors (as the 226 group) |
| 46 | `?VecDel@Slot@@QAEPAXI@Z` | C3 |
| 45 | `_Forward` | |
| 39 | `?OnInitialActivate@@YIXPAVCTCVillage@@@Z` | |

None of them has a caller binding. Only `_Forward` has RTTI slots (9 of its 45 addresses sit in a vftable: a stream B start for those 9). The rest is identity research.
