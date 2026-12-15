# Advisor work kit r15: the PKCFrallocStatic<PKCTRRedblackNode> family (RULINGS 0x00C22A00 family kit, 2026-12-15)

RULINGS "0x00C22A00 `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic`, one libpk family kit". The class at vftable 0x012B3820 is
put on the shared `libpk/PKCFrallocStatic.h` (its PASS32 tree-node branch, which already declares these members). Staged and gated, nothing
landed. Gated by `land_check.sh` on origin/FullDecomp with the files of r07 and r11 to r13 applied (local base; none of them touch these
files). The last line of a passing run is `ADV_R15_GATES_PASS`. In-place kit: 8 owners, 3 renamed files, 3 table lines.

## Naming
- Template `PKCFrallocStatic`: two sources. The exe holds `d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h` at VA 0x012B26FC. The
  constructor 0x00C23C10 loads that address at 0x00C23C83, after it stores vftable 0x012B3820 at 0x00C23C32.
- Element `PKCTRRedblackNode`: one source, the node that the landed `libpk/PKCTRRedblackTree.h` model allocates from this pool (`m_8`).
  `Take` 0x00C23DD0 already lands with this spelling and a descriptive line.
- `Return` is a descriptive member name.
- So the three respelt selves and the vftable 0x012B3820 get `descriptive_names.tsv` lines (`DESCRIPTIVE.tsv`) with basis `string:libpk\PKCFrallocStatic.h + style` and
  the note: insufficient naming evidence for the element.

## Rows
| address | was | now |
|---|---|---|
| 0x00C22920 | `?Return@?$PKCFrallocStatic@VCUnprovenFrallocElement_00C22920@@@@UAEXPAV...@Z` (row-local model) | `?Return@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@UAEXPAUPKCTRRedblackNode@@@Z` |
| 0x00C22A00 | `?ChangeScene@@YIXPAVCGraphicDataBank@@@Z` (propagated label, vftable typed in as a constant) | `??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ` |
| 0x00C23C10 | `??0CEventSubscription_00c23c10@@QAE@K@Z` (class named by address, InitEntry for Return) | `??0?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@K@Z` |
| 0x01212A90, 0x01212F10, 0x01212F18 | EH funclets of 0x00C22920 / 0x00C23C10 (Option S thin rows) | include path and self lines follow the parents |
| 0x00C22520 `~CSoundEventSet` | 7 local `CBankArray` members | `PKCFrallocStatic<PKCTRRedblackNode>` from the header (binder port) |
| 0x00C44F80 `~CAmbientEmitter` | local `CBankArray` member at +8 | the same (binder port); it also gains its missing `// Leaf:` line |

- The three family rows are renamed to `00/c2/PKCFrallocStaticPKCTRRedblackNode_*` (Module `PKCFrallocStatic<struct_PKCTRRedblackNode>`,
  the catalog spelling Take uses). Catalog, oracle-name and manifest relabels are in the kit's TSVs. 0x00C22A00's pass line becomes
  `00c22a00_TEST PASS`.
- Bodies:
  - The dtor is the explicit `throw()` specialisation that the header declares under `FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32`. Its
    vftable store is now the class's own `??_7` (EXTRA_RULES "typed-in retail addresses").
  - The ctor and Return are template members with explicit instantiations, using the shared `engine/CString.h` builders (the row-local
    CString / CDebugBreak copies are gone).
  - The ctor and dtor declare the MSVCR71 array operators (`operator new[]` 0x00BFEB22 / `operator delete[]` 0x00BFEB1C). The lane `<new>`
    declares neither, and without a declaration VC7.1 calls the scalar ones (measured: `??2` / `??3`, RELOC_IDENTITY).
  - The ctor's loop calls `Return` unqualified. VC7.1 calls it directly inside the constructor, as retail does.
- Tests: the three family tests and the three funclet tests now include the row's unit (the ctor's test also includes Return's), with
  fixtures for the CString builders, the sink, CDebugBreak and the array operators. They replace the old host models. The ctor test does not
  exercise a failed ring allocation: retail then stores through the null ring and faults.

## Tables (`TABLE_CHANGES.tsv`; census 0 residual)
- replace `??1CBankArray@@QAE@XZ` -> `??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ` at 0x00C22A00 (witness 0x00C22520). The
  CBankArray spelling leaves the table at this address.
- replace `??_7CEventSubscription_00c23c10@@6B@` -> `??_7?$PKCFrallocStatic@UPKCTRRedblackNode@@@@6B@` at 0x012B3820 (witness 0x00C23C10).
- delete `?InitEntry@CEventSubscription_00c23c10@@...` at 0x00C22920 (witness 0x00C23C10): the ctor now calls Return by 0x00C22920's self.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | every owner and includer MATCH / RELOCATION_MATCH with test PASS. HDR_AS_HEAD: 0x00C22520 (its local `CSoundEventSet` aggregate predates this kit; HEADER_POLICY at HEAD too) |
| pk_all | 0 gained NEQ |
| vtgate2 | 0x00C22A00, 0x00C23C10, 0x01212F10 and 0x01212F18 emit `??_7?$PKCFrallocStatic@UPKCTRRedblackNode@@@@6B@`. vtgate2 finds retail tables only through RTTI, and libpk has none, so it reads "retail vftable not found". `VT_ACCEPT.tsv` + `logs/VT_PROOF.txt` give the hand proof: retail 0x012B3820 = 0x00C22920, 0x00C23DD0, and each object's table is exactly those 2 slots (Return, Take), both bound by self lines. The owners 0x00C22520 / 0x00C44F80 keep their HEAD verdicts |
| real VC7.1 link (7b) | the owners + 22 landed definers (`OWNER_DEFINERS.txt`, `logs/DEFINER_CENSUS.tsv`, from a compile of the 93 rows naming the family), compared on the full link logs: 0 LNK2005 symbols gained (new owners 3 lines, HEAD owners 5) |
| tracker | 6 moves = `EXPECTED_MOVES.tsv`: 0x00C22920 / 0x00C22A00 split_unknown -> agree_descriptive, 0x012B3820 standin -> agree_descriptive, the funclets 0x01212A90 standin -> agree_std and 0x01212F10 / 0x01212F18 standin -> agree_unverified (the tracker's reading of a thin row whose self is its parent's). 0x00C23C10 does not move: the stand-in spellings of 0x00C222D0 / 0x00C44EB0 still name it (below). No address gains a spelling |

## Left for later (FINDINGS / naming queue)
- 0x00C222D0 and 0x00C44EB0 still construct the pool under stand-in spellings (`??0CTable_00c23c10@@QAE@J@Z`, `??0CPart8_00c44eb0@@QAE@J@Z`,
  which take long where the header has unsigned long). The view constructors take `CTable_00c23c10*`. Porting those rows onto the header
  is the next family step. This kit leaves their table lines alone (no census reach).
- 0x00C22520 can move onto `libpk/CSoundEventSet.h` (`FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE` + `LIBPK_EVENT_LISTS_PASS33` model the same
  pools) to clear its HDR_AS_HEAD.
- 0x00C44F80's `CLast_00c44f80` destructor binds 0x00C61BD0, which is labelled `CPKArray::~CPKArray`.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r15. Independent of r10 to r14. Changes 3 reloc_bindings.tsv
lines (2 replace, 1 delete), so it is held for t02 like r12.
