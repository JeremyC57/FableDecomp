# wfm4 SFX: 0x00881C90 NScreenEffect::CScreenEffectPriorityStack::InsertScreenFilterEntry (owner WM4SFX)

Landing order: the one run dir `UNITS/SFX` (unit `00884b60`: the owner 0x00884B60; unit `00881780`: the header opt-in + 0x00881780 +
0x00883F10, called DISP below), then `NEW/` (0x00881C90) with verify_and_land. Every NEW gate below was graded with both units applied: the DISP header overlay, and the sandbox tables and
sources for name_gate and the tracker.

## Two blockers, both fixed by hand
1. **Pick-any `~CScreenFilterEntry` beside a NoDuplicates owner (V1).** The landed owner 0x00884B60 defined the destructor out of
   line under its own opt-in `..._SCREENFILTER_DTOR_OWNER_PASS30`. VC7.1 then emits it as a NoDuplicates COMDAT. The new row (and any
   includer that instantiates the entry's vtable) emits the header's in-class `virtual ~CScreenFilterEntry() {}` as pick-any, so
   linking the two gives LNK2005.
   - Fix (unit SFX): the owner drops that define, so it sees the header's inline body. A TU-internal qualified call
     `entry.NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::~CScreenFilterEntry();` (the NF93 form of 0x0072D990)
     makes VC7.1 emit the body out of line.
   - Read against HEAD symbol by symbol (symcmp): every section is RAW_EQUAL. The leaf COMDAT goes NoDuplicates -> Any (83 bytes,
     4 relocations, same symbols). The object gains one 5-byte helper in the per-TU `?A0x5cefaa71` namespace.
2. **name_gate FAIL (1) at 0x00883FD0 (split_unknown), still there at HEAD.** The row binds the landed self `insert_unique` there. The
   split came from binder 0x00881780's row-local `CKeySet::insert` stand-in, which also used a `list<T>::_Buynode` stand-in for
   0x00883F10, whose own self was the stand-in `CRetailList_00883f10::BuyNode`.
   - Fix (unit DISP): port both rows onto the header's FULL branch. The template is landed 0x00881690 InsertRadialBlurEntry.

## How the DISP port was read and made to match
- Retail 0x00881780 builds the entry in its frame. In order:
  - zero curdurationcount;
  - `__ftol2(time * ConstantFPS)`;
  - copy the colour; store fadingout = 0 and the vptr;
  - load the list head **before** the out-of-line node factory, call it, then link inline;
  - `set::insert(&back())`, with the key spilled into the dead `time` slot.
- That is STLport `push_back(x)` -> inline `insert(end(), x)` -> `_M_create_node(x)` called out of line
  (`FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE`, the 0x006E31E0 precedent), followed by the inline set insert, exactly as
  0x00881690 does it.
- The header had no constructor for CDisplacementMonochromeEffectColourEntry and no InsertDisplacementEntry declaration. Both now sit
  in one add-only opt-in, `FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR` (+16 lines, 0 removed), with the
  FableWin.pdb signature `(const CRGBFloatColour&, long)` and the Ego_r / FableWin self.
- First compile: RELOCATION_MATCH, 157 bytes. Leaf masked bytes are EQUAL to HEAD's. Only two relocations change: `_Buynode` ->
  `_M_create_node` (+0x63) and `CKeySet::insert` -> `insert_unique` (+0x8E).
- pk then showed one gained NEQ copy: `_Rb_global<bool>::_M_decrement`, 64 bytes against 57 at the table address 0x004294E2 (leafref n,
  reach n). The 64-byte copy is the plain /O2 body; retail's owner was compiled size-optimised. The existing NF210 opt-in
  `FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY` (also used by 0x00881C90) brings it back to EQ, and the leaf is unchanged.
- 0x00883F10 is the same out-of-line COMDAT, emitted with an explicit instantiation (the 0x006E4CB0 form). It reads raw-equal against
  HEAD's stand-in object (88 bytes). Its vtable relocations move from the global stand-ins (`??_7CStackEntry@@6B@`,
  `??_7CDisplacementMonochromeEffectColourEntry@@6B@`) to the PDB spellings.
- laymove r3: 12 lines, every one SAME_OFFSET. That includes DisplacementParamStack +0x6C and DisplacementKeys +0x78, the four entry
  fields, and sizeof 0x20 on both rows.

## Strict grade and the catalog label
- With the repo catalog, strict vland on the new 0x00881780 reads RELOC_IDENTITY. The only cause is `RELOC_NAME`: the 0x00883F10
  catalog label is still `CRetailList_00883f10::BuyNode`.
- Graded with `relabel.tsv` applied through a FABLE_ROOT shadow (symlinks plus a relabelled copy of auto-re-candidates.tsv in work/),
  both DISP rows read strict RELOCATION_MATCH PASS.
- land_all applies relabel.tsv **after** the land stage. If land_scripted grades strict, the coordinator has to apply the DISP
  relabel first.

## The new row's test (R-WFM4-1)
- The test pastes the row's body verbatim and compiles it with the row's own defines and includes (six engine headers plus fable_string.h and the two stlport headers), with no
  stand-in classes.
  - It reaches the engine's CThing and CTCGraphicAppearance through derived probes (ThingProbe, GraphicProbe) and uses an
    instrumented SetByPassColorFilter.
  - It runs 288 cases that check:
    - the return handle and the key set;
    - the per-priority list sizes;
    - frames = (long)(t * fps);
    - that the params are copied;
    - the saved bypass flags and the call counts;
    - that the entry does not alias the caller's params.
- It defines 11 STL opt-ins the row does not. Each one adds a body or an accessor and leaves the pasted body's meaning unchanged:
  - tree assign / _M_copy / copy-ctor / map copy-ctor and insert_unique-hint bodies, which the row declares out of line under
    `STLP_MAP_COPY_OUTOFLINE`;
  - set begin / end / size / find and the find template;
  - vector reserve and _vector.c (the test's own vector of arguments);
  - `STLP_LIST_SIZE`, which no header tests.
- Tests compile /Od (verify_and_land.behaviour_of), so the test object's copy of the body is not the row's codegen. The row's bytes
  are proven by the grade, and the test proves its behaviour.
- New real tests for 0x00881780 and 0x00883F10 replace the HEAD stand-in tests, in the same form: row text verbatim, engine header,
  only the members the row touches constructed.
  - 45 cases for 0x00881780, 8 for 0x00883F10.
  - Two mutations of 0x00881780's body (drop the key insert; frames + 1) both make the test FAIL.

## Names
- 0x00881C90 self: Ego_r 0x008C29F0 + FableWin 0x02A58D60. 0x00881780 self: Ego_r 0x008C26F0 + FableWin 0x02A58B20.
- 0x00884B60 self: FableWin 0x02A59110 (one PDB set). The entry constructor's spelling: FableWin.
- 0x00883F10 `_M_create_node` is the STLport 4.6 name (agree_std). Ego_r and FableWin are Dinkumware builds, so no PDB spelling
  exists; landed 0x006E4CB0 sets the precedent.
- No descriptive names. No `Unproven` / `VirtualNN_` / `_<addr>` spelling is left in any unit source or test.

## Gates
See GATES.md: its first paragraph says which gates were re-taken after the wfr3 C02+C03 landing and why the others still hold.
