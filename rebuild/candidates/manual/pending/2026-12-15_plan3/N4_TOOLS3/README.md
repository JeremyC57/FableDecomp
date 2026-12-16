# N4_TOOLS3: orphan_check reads the live self; step 6b reads the measured definers of a new self

Tools kit (N4, round 2). It comes from two advisor rulings: item 3 (orphan_check false positives, option (a) with a live reader) and the
N1_MZB 6b gap. The coordinator applies it. Tracker moves: none (tools kit).

- **Patches:** two, independent of each other and of N4_TOOLS2. Each `git apply --check`s at `aa90404265`, and
  they apply together.
- **Test:** `test_n4_tools3.sh WT [OUT]` is the fast test at the tip. It applies both patches, checks them and reverses them; its last
  line is `N4_TOOLS3_TEST_PASS` (`logs/test_n4_tools3.log`). The long replays are under `replay/` and `logs/`.

| Patch | File | What |
|---|---|---|
| `01_orphan_check_live_self.patch` | `coordinator/kit/orphan_check.py` | A removed spelling that is still a landed row's live self keeps its address. Also adds `--symbols FILE`, a report-only census of given symbols. |
| `02_strongdef_newself_definers.patch` | `coordinator/kit/strongdef_check.py` | The new-self check (6b) adds every landed object that defines the new self, measured by `orphan_check.py --symbols`. |

## 01: the live self (item 3, option (a))

**Before.** orphan_check gave a symbol an address only from self_symbols.tsv and reloc_bindings.tsv. 27,974 landed rows have no
self_symbols line; 13,150 of them grade MATCH / RELOCATION_MATCH with a census self that is in no table. A removed spelling whose real
home is such a row therefore read as having lost its last address, and every landed definer read as an orphan. That is the K02 case:
0x0049CDD0 and 0x004A6E30 define `??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z`, whose home 0x0049CDD0 had no self line.

**Where the tracker gets those selves.** `naming_status.py` reads each landed row's `// Leaf:` line (`leaf_of`), resolved against the
reloc_bindings spellings at its address (`resolve_leaf`). A complete mangled leaf is the self. A prefix or plain leaf counts only when it
matches a table spelling. `??_E` is reported as `??_G`. self_symbols.tsv is only the fallback when the Leaf line is not a usable full
spelling. So the source is per-row and live: no snapshot, no sha fallback.

**After.** When the kit removes any spelling, orphan_check adds every landed row's live self, read through that same reader on the tree
being gated, to the "after" addresses. It adds both `??_G` and `??_E` for a deleting destructor, because the tables use both. A removed
spelling that is still some row's self is not censused, and the log says how many were dropped that way. The HEAD side is unchanged
(tables only), so the check is never looser for a spelling that leaves both the tables and every Leaf line.

`--symbols FILE` censuses the listed symbols with the same machinery (tokens, namers, shared cache, compile) and only reports. Patch 02
uses it.

## 02: step 6b's new-self candidates (N1_MZB)

**Before.** strongdef_check's new-self check read only binders:
- the census callers of the address;
- the reloc_bindings rows there;
- the kit's objects;
- uncached rows that name the function.

The 8 Maze parents (0x009026E7, 0x0090270B, 0x0090272F, 0x00902753, 0x00902777, 0x0090279B, 0x009027BF, 0x00902E01) each inline the
derived class's implicit ctor. Its vftable's slot-0 `??_G` calls `??1CAIStateGroup_MazeBase@@UAE@XZ`, so they emit a pick-any copy of
it. They are no caller of 0x008FDF0F. N1_MZB's gate read 16 candidates, and none of them defined the self. `--wide` would have caught
them, but land_check does not pass it, and it compiles every row that names the class.

**After.** strongdef_check runs `orphan_check.py --symbols` on its new selves, so the candidates come from the shared orphan cache, and a
compile happens only on a cache miss. Every landed object outside the kit that defines a new self joins the candidates, bypassing the
name filter because the definition is measured. Those objects are then compared as before: strong stops, IDENTICAL passes, DIFFERENT
stops unless it is booked debt. `STRONGDEF_NO_DEFINERS=1` turns the census off.

## Results

### Fast test at the tip (`logs/test_n4_tools3.log`, about 9 s): N4_TOOLS3_TEST_PASS

| Check | Result |
|---|---|
| `--symbols` census of `??1CAIStateGroup_MazeBase@@UAE@XZ` lists all 8 Maze parents as definers (13 definers at the tip) | PASS |
| live self: a HEAD self line for `?GFClearBadExitFlag@@YIXXZ`, whose row 0x00401780 has no table line but names it in its Leaf, keeps its address (0 symbols lose their last address) | PASS |
| control: a symbol no Leaf line names still loses its last address | PASS |
| strongdef_check calls the census and honours `STRONGDEF_NO_DEFINERS` | PASS |

### 01: the pre-3d sweep's 361 symbols rerun at f9639fdf2a (`replay/pre3d_rerun.sh`, `logs/pre3d_*`)

This uses round 1's HEAD tables (`$S/tools1/pre3d/hs.tsv` / `hb.tsv`, not committed because of size). `ORPHAN_CACHE_KEEP=99` keeps this
old-tree run from pruning the shared cache.
- 361 symbols leave the tables. 1 of them, the K02 spelling, is still a landed row's live self, so 360 are censused. 16,320 live self
  addresses were added.
- 30,927 candidates, all 30,927 cache hits, 0 compiled; about 18 min with 2 jobs.

| | Round 1 (unpatched) | Patched |
|---|---|---|
| `??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z` (K02): 0x0049CDD0, 0x004A6E30 | 2 ORPHAN | **gone** (not censused: 0x0049CDD0's Leaf names it) |
| `??1CBaseClassNonCopyable@X_006e11f0@@UAE@XZ`: 0x006E11F0 references | ORPHAN | ORPHAN |
| `?GetChunkInfo@C3DMeshFileEngineMaterialChunk@@UBE?AVCCharString@@XZ`: 0x00AC56F0 references | ORPHAN | ORPHAN |
| `?_M_insert_overflow@?$CResultVector@...`: 0x006C1DD0 defines | ORPHAN | ORPHAN |

### 02: N1_MZB through the patched gate at `067595242a^` (`logs/gate_MZB*`)

`KIT_N1_MZB_GATES_PASS`, 41 s in all, 6b 9 s.

| 6b new-self check | Candidates read | Define the self |
|---|---|---|
| unpatched (the coordinator's landing run) | 16 | 0 |
| patched | 11 | **11, all comdat_cmp IDENTICAL (SAME)**: the 8 Maze parents plus 0x009007C7, 0x0090082B, 0x0090088F |

### 02: how many landed kits' 6b would have gained candidates (text only, `replay/size_6b.py`, `logs/size_6b.txt`)

The count covers every plan3 kit's SELF_SYMBOLS lines for kit rows. It compares the objects that today's orphan cache (newest entry per
row) lists as defining the symbol against what 6b read: census callers, reloc_bindings rows, kit rows and their Option S unit.

**23 kits would have read 269 more candidate objects.** By kit:
- K02: 75
- N1_TCP: 44
- N1_DIS: 22
- N1_E1C: 18
- N1_RS: 18
- S2_SPS: 11
- G05: 10
- N1_E1B: 10
- N1_E1A: 9
- N1_MZB: 8
- the other 13 kits: 1 to 6 each

This is an upper bound: a SELF_SYMBOLS line already at HEAD is not a new self, and the cache is today's, not each kit's tree. Whether any
of those copies differ is not measured here; patch 02 makes each future kit's gate compare them.

**Cost.** The census reads the shared orphan cache, so a warm run is preprocessing only: N1_MZB's 6b took 9 s. A kit with many new selves
on common classes pays the same per-symbol census that step 3d pays for removed spellings.

## Files

- `patches/`: the two patches.
- `test_n4_tools3.sh`: the fast test.
- `replay/`: the pre-3d sweep rerun, the N1_MZB gate replay and the 6b sizing.
- `logs/`: the outputs.
