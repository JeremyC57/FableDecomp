# Link generators (build-only)

Scripts that make linker inputs from the repo's tables, the compiled objects and the user's own `Fable.exe`. They write to the folder
given with `--out`; that output is never committed. Work order and sizes: `docs/ROADMAP.md`, "Linking and building the game".
The objects and tables (`obj/`, `rows.tsv`, `self.tsv`, `coff.tsv`, `unresolved.tsv`) come from `../probe/`. `unresolved.tsv` is written by the
probe's analysis into its own folder (`coffanon/`); give that path.

| script | does |
|---|---|
| `lkcommon.py` | readers: the exe and its import table, COFF objects, which object holds which row |
| `uses.py` | every use of a name at a place with a known retail address, and the address retail holds there |
| `gen_implibs.py` (`implib.py`) | import libraries: takes the ones on disk, writes the missing ones from retail's import table |
| `gen_vendor_objs.py` | vendor objects (CODA, LZO, zlib) behind names no library defines; written only when `lib_verify.py` says MATCH; `--stubs`: the vendor objects behind a list of landed stubs, cut down to exactly these names |
| `gen_layouts.py` | data that a vendor's own object defines (DirectInput's formats, an interface id, Vorbis and Ogg tables): place, size and address words, each byte compared with retail |
| `test_layouts.py` | five deliberate mistakes in the exe or the names; each must refuse exactly the names whose data it touches |
| `test_small.py` | needs no snapshot: the name pattern of `gen_vars.py`; what `gen_data.py` reads out of declarations; which words of a PDB class are addresses, against the relocation table of the PDB's exe |
| `test_vendor.py` | `--stubs` on rows whose source is on disk, a changed byte that must keep every object out, and with `--cut` the real linker on the objects that use these names |
| `check_implibs.py` | imports and C runtime: names in / resolved / refused with the reason, retail's table both ways, a small test link |
| `test_implibs.py` | eight inputs with one mistake each (seven for the check, one for the generator); each must be caught |
| `gen_cut.py` | build-only object copies in which a name with a home row keeps only that row's definition, rows that share a name get one each, copies that differ become private (also a function that an import library defines too), an order to export something is taken out, and the tables no object has right are written from the exe |
| `coffedit.py`, `pdbslots.py` | its COFF writer; slot counts of class tables from a PDB |
| `check_link.py` | plays the link from the objects on disk and follows every use to its function; `--map` compares with the real linker |
| `test_cut.py` | the real linker on a few objects before and after the cut, and two deliberate mistakes |
| `test_names.py` | the real linker on shared names and private functions, and deliberate mistakes: two rows by one name in one object, a use of the wrong row, a shared name that keeps a definition, a private function needed from outside, a function defined twice, an export |
| `gen_dropped.py` | objects to leave out because a library member gives the same code: by rule, with the `lib_verify.py` proof per object |
| `gen_alias.py` | aliases from a name to the landed row at the address retail holds at every use; the rest listed with its reason |
| `check_alias.py` | the aliases against the census (a second reading of retail by other code); `--break N` must fail |
| `link_counts.py` | counts for the reports: differing copies, tables that can be written from landed rows, what a cut of wrong copies removes |
| `gen_vars.py` | one storage per writable variable: build-only object copies whose own definition becomes a reference where retail proves one address, size and first value; cuts start-up pointers that retail's table does not have |
| `test_vars.py` | the real linker on the changed objects (also a section with one variable that went and one that stays), and deliberate mistakes: an object that keeps a definition, a neighbour's address, an extra or a lost start-up pointer, another first value |
| `gen_data.py` (`pdbdata.py`) | one object with the global data nobody defines, in retail's layout and with its first values; aliases for the names that mean a variable or table somebody has |
| `check_data.py` | that object and its aliases against retail, from the files on disk: addresses, first values, addresses or numbers, second copies |
| `test_data.py` | the real linker on the data object with some hundred rows, and deliberate mistakes in both |
| `test_blocks.py` | deliberate mistakes in the data without a name (vendor blocks) and in `_PDATA`; `check_data.py` must report each |
| `chain.sh` | all steps in order, or `chain.sh tests` |
| `gen_reach.py` (`reach.py`, `lk_unreached.cpp`) | what no landed row can reach: takes such code out where it uses a name that nobody supplies; the rest stays open with the path that reaches it |
| `test_reach.py` | the real linker with `/OPT:REF` keeps exactly what `reach.py` reaches, before and after the cut; deliberate mistakes in the whole link: a reached function taken out, a use of the wrong row or table, a wrong slot, two tables exchanged, a row missing |
| `openfacts.py` | for a list of addresses: every name that landed objects use for each, who defines it, whether each copy has retail's bytes there (relocated fields left out, callees not compared), and every use; 10 s; writes `ORIG_OPEN_FACTS.tsv` |
| `open_report.py` | what became of each open name and table, and the list of what is still open: what to do, the rows, the kit that is under way for it and who has claimed a row |
| `test_private_names.py` | two source files that name one variable of an anonymous namespace (other hash, or private to its file): retail's address joins them in the linked image; a wrong name gets no other variable |
| `test_open_report.py` | the kit and claim columns on a made-up tree |
| `gen_exe.py` | the link of the exe itself: settings from retail's header, the objects in the order of retail's start-up table, retail's resources, one response file. Its output holds data of the exe: it refuses a folder inside a git tree |
| `run_link.py` | runs link.exe on a response file, with the seconds at which each of its phases begins, and gives the objects short names while it does (see "Link time") |
| `test_run_link.py` | the same objects linked with their paths and through `run_link.py`: equal exe, map and messages |
| `check_exe.py` | the linked exe against retail, from the two files and the linker's map: header, resources, imports, start-up table, every row's bytes, and for every use where it leads: a function by its place or its whole body, a text, table or variable by all its bytes |
| `exe_size.py` | what the exe consists of: landed rows, private copies, other copies, data, each split into reached and not reached |
| `gap_words.py` | the words between the variables of data.obj that are zero in the build and look like an address in retail: what they belong to, and whether reached code uses it |
| `test_exe.py` | ten deliberate mistakes in copies of the linked exe |
| `row_data.py` | one row's object, its address and Fable.exe: the texts, constants, exception types, jump tables and read-only data that the row's code points at, against retail (0.1 s a row; `--all` for a probe folder) |
| `test_row_data.py` | ten deliberate mistakes in copies of objects; `row_data.py` must report each at its place |
| `test_lists.py` | `gap_words.py` and `exe_size.py` on cases whose answer is known |
| `find_addresses.py` | addresses that a row writes as a number, without a relocation: the linker does not see them (needs capstone). Its list was `LINK_PLAIN_ADDRESSES.tsv` |
| `test_addresses.py` | 60 relocations replaced by the plain address: each must be reported, and nothing else |
| `check_copies.py` | does a copy that differs from retail run in the build: private copies, uses that end at another function, class tables, start-up functions. Follows every use to the object whose copy the linker takes, and compares that copy with retail. Does not see calls through a register or a stored pointer (class tables are list 3) |
| `test_copies.py` | six deliberate mistakes for it, each of which must be reported in its list, and nothing else |
| `test_slots.py` | deliberate mistakes for the scripts of this step (changed byte, changed slot, second address, wrong alias) |
| `rtti.py` | retail's virtual tables by class name, from the type information in the exe |
| `vft_census.py` | counts, per table name, the object copies that equal retail's table (generates nothing) |

Run (lane environment sourced, `LP` = the probe's folder, `OUT` anywhere outside the repo; about 45 s in all, the test 60 s more):

```
G=tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen; W=$WINEPREFIX/drive_c/windows/system32
tail -n +2 $LP/unresolved.tsv | cut -f2 > $OUT/names.txt
python3 $G/uses.py $LP/obj $LP/rows.tsv $LP/self.tsv "$FABLE_EXE" $OUT/names.txt $OUT/uses.tsv
python3 $G/gen_implibs.py --exe "$FABLE_EXE" --root $FABLE_ROOT --uses $OUT/uses.tsv --out $OUT/libs \
  --libdir $FABLE_VS2003_LIB --libdir $FABLE_VC71/lib --ordinals $W/wsock32.dll --ordinals $W/oleaut32.dll
CHECK="--exe $FABLE_EXE --root $FABLE_ROOT --uses $OUT/uses.tsv --unresolved $LP/unresolved.tsv --coff $LP/coff.tsv --rows $LP/rows.tsv
  --libs $OUT/libs/imports.rsp --lib $FABLE_VS2003_LIB/oldnames.lib --lib <uuid.lib of the VC 7.1 lane>"      # quote the exe path if it has spaces
python3 $G/check_implibs.py $CHECK --out $OUT/check --link $FABLE_VC71/bin/link.exe
python3 $G/gen_vendor_objs.py --exe "$FABLE_EXE" --root $FABLE_ROOT --names $OUT/check/names.tsv --out $OUT/vendor
python3 $G/check_implibs.py $CHECK --lib $OUT/vendor/<each>.obj ... --out $OUT/check_v --link $FABLE_VC71/bin/link.exe
TEST_OTHER_DLL=$W/oleaut32.dll python3 $G/test_implibs.py $OUT/libs -- $CHECK --out $OUT/check
```

`gen_vendor_objs.py` needs `FABLE_THIRDPARTY` (LZO, zlib trees) and `FABLE_LIBSIG_LIBDIRS` with the GameCODA library folder
(`vs2003rtm=<dir>:coda=<dir>`); without them the names stay refused.

What a refusal means: the name has no evidence, or retail contradicts it. The libraries on disk hold more than retail imports, so the
real linker resolves some refused names without a message (`__imp__GetLocalTime@4`); only `names.tsv` shows them. They are wrong rows,
to be fixed in the row (the build copy uses the import that retail has at that address, by an alias). `wrong_uses.tsv` lists calls that use a proven library name where retail calls something else, `wrong_slots.tsv`
vftables in objects that say `_purecall` where retail has a function, `data_twins.tsv` other names of the C runtime's variables.

Slots, tables and one definition per name, after the steps above (`gen_dropped.py` needs `FABLE_THIRDPARTY` for the zlib and LZO proof;
without it those objects are kept). `$COMMON` = `--exe "$FABLE_EXE" --root $FABLE_ROOT --rows $LP/rows.tsv --self $LP/self.tsv`,
`$LOOSE` = `--loose $OUT/vendor/lzo1x_f1.obj --loose $OUT/vendor/inflate.obj` and the three DirectShow base class objects made first. The class tables
of those classes need them: `STUBS` = `rebuild/candidates/manual/naming/link_first/VENDOR_STUBS.tsv` (53 landed stubs). They
need the unpacked SDK in `FABLE_THIRDPARTY` and `FABLE_WINDDK_INC` (`vendor_libs.tsv` says which). They are not given to check_implibs.py, which is
about imports and the C runtime, nor to gen_dropped.py (`$WHOLE` = the first two), which leaves out objects that a whole vendor member replaces.

```
python3 $G/gen_vendor_objs.py --exe "$FABLE_EXE" --root $FABLE_ROOT --stubs $STUBS --out $OUT/strmbase   # renbase.obj amfilter.obj ctlutil.obj
```

Then:

```
python3 $G/gen_dropped.py $COMMON --objdir $LP/obj --coff $LP/coff.tsv --members $OUT/check/members.tsv $WHOLE --out $OUT/dropped
tail -n +2 $LP/unresolved.tsv | cut -f2 > $OUT/unres_names.txt                          # the names that need an address
python3 $G/uses.py $LP/obj $LP/rows.tsv $LP/self.tsv "$FABLE_EXE" +$OUT/unres_names.txt $OUT/uses_all.tsv
python3 $G/gen_alias.py $COMMON --uses $OUT/uses_all.tsv --defined --unresolved $LP/unresolved.tsv --coff $LP/coff.tsv --objdir $LP/obj \
  --libnames $OUT/check/names.tsv --dropped $OUT/dropped/dropped.txt $LOOSE --out $OUT/alias
python3 $G/check_alias.py $FABLE_ROOT $LP/rows.tsv $CENSUS $OUT/alias/names_alias.tsv
python3 $G/vft_census.py $LP/obj $LP/rows.tsv $LP/self.tsv "$FABLE_EXE" $OUT/alias/names_alias.tsv $OUT/check/names.tsv $FABLE_ROOT $OUT/vft \
  --dropped $OUT/dropped/dropped.txt $LOOSE                                # reads coff.tsv beside rows.tsv
LIBS="--libs $OUT/libs/imports.rsp --lib $FABLE_VS2003_LIB/oldnames.lib --lib $UUID"
python3 $G/gen_cut.py $COMMON --objdir $LP/obj --coff $LP/coff.tsv --alias $OUT/alias --vft $OUT/vft --libnames $OUT/check/names.tsv $LIBS \
  --dropped $OUT/dropped/dropped.txt $LOOSE --pdb <Ego_r.pdb> --pdb <Ego_d.pdb> --pdb <FableWin.pdb> --out $OUT/cut     # 170 MB of objects
python3 $G/check_link.py $COMMON --objdir $LP/obj --objs $OUT/cut/objs.txt --alias $OUT/cut/alias.rsp --libnames $OUT/check/names.tsv $LIBS $LOOSE \
  --dropped $OUT/dropped/dropped.tsv --out $OUT/link                       # add --map link.map after a real link
python3 $G/test_slots.py $LP $OUT $FABLE_ROOT $CENSUS <work folder>
python3 $G/test_cut.py --objdir $LP/obj --cut $OUT/cut --link $FABLE_VC71/bin/link.exe --work <work folder> \
  -- <the arguments of check_link.py without --objdir, --objs, --alias and --out>          # picks its objects itself
python3 $G/test_vendor.py --exe "$FABLE_EXE" --root $FABLE_ROOT --stubs $STUBS --work <work folder> --cut $OUT/cut --link $FABLE_VC71/bin/link.exe
python3 $G/test_names.py --cut $OUT/cut --link $FABLE_VC71/bin/link.exe --work <work folder> \
  -- <the arguments of check_link.py without --objs, --alias and --out>
```

Data, after check_link.py (its `open.tsv` says which names are missing). `$PDB` = `--pdb <Ego_r.pdb> --pdb <FableWin.pdb> --pdb-exe <FableWin.exe>`, the
exe that belongs to the last PDB (it has a relocation table):

```
python3 $G/gen_vars.py $COMMON --objdir $LP/obj --cut $OUT/cut --pdb <Ego_r.pdb> --pdb <FableWin.pdb> --out $OUT/vars        # 4 MB of objects
REACH="$COMMON --objdir $LP/obj --libnames $OUT/check/names.tsv --dropped $OUT/dropped/dropped.tsv $LOOSE"
python3 $G/gen_reach.py $REACH --objs $OUT/vars/objs.txt --alias $OUT/cut/alias.rsp --list --out $OUT/list        # changes nothing
python3 $G/gen_data.py $COMMON --unreached $OUT/list/functions.tsv --objdir $LP/obj --coff $LP/coff.tsv --uses $OUT/uses_all.tsv --alias $OUT/alias --vft $OUT/vft --cut $OUT/cut \
  --vars $OUT/vars --open $OUT/link/open.tsv --libnames $OUT/check/names.tsv --dropped $OUT/dropped/dropped.txt $LOOSE $PDB --out $OUT/data
DATA="--objdir $LP/obj --objs $OUT/data/objs.txt --alias $OUT/data/alias.rsp --libnames $OUT/check/names.tsv $LIBS"
python3 $G/check_data.py $COMMON $DATA $LOOSE $PDB --data $OUT/data/data.obj --vars $OUT/vars/vars.tsv --out $OUT/check_data
python3 $G/test_vars.py --link $FABLE_VC71/bin/link.exe --work <work folder> --cut $OUT/cut --made $OUT/vars <the arguments of check_data.py>
python3 $G/test_data.py --link $FABLE_VC71/bin/link.exe --work <work folder> <the arguments of check_data.py> \
  -- <the arguments of gen_data.py without --exe and --out>            # without them its last test, on an altered exe, does not run
```

Last, what nothing reaches (both steps about 40 s; 11 MB of objects). `cl` must be the VC 7.1 RTM one:

```
(cd $OUT/trap && cp $G/lk_unreached.cpp . && cl /nologo /c /O2 lk_unreached.cpp)
python3 $G/gen_reach.py $REACH --objs $OUT/data/objs.txt --alias $OUT/data/alias.rsp --trap $OUT/trap/lk_unreached.obj --again $OUT/data/discounted.tsv --out $OUT/reach
python3 $G/check_link.py $REACH --objs $OUT/reach/objs.txt --alias $OUT/data/alias.rsp --vft $OUT/vft/vft_names.tsv --reach $OUT/reach --out $OUT/link_reach
python3 $G/test_reach.py --link $FABLE_VC71/bin/link.exe --work <work folder> --reach $OUT/reach --data $OUT/data --cut $OUT/cut -- $REACH --vft $OUT/vft/vft_names.tsv
python3 $G/open_report.py --before <LINK_OPEN_NOW.tsv of before> --tables <LINK_TABLES_OPEN.tsv> --alias $OUT/alias --cut $OUT/cut --data $OUT/data \
  --reach $OUT/reach --libnames $OUT/check/names.tsv --link $OUT/link_reach --out $OUT/report
```

The link takes `$OUT/reach/objs.txt`, `$OUT/data/alias.rsp` and the libraries given to check_implibs.py (uuid.lib is new: two GUIDs of the text services).

What counts as reached. The start is every landed row's own function, the funclets of the thin rows, the start-up pointers, every table written from the
exe (with all its slots, referred to or not), everything in data.obj (so every function whose address it holds) and the vendor objects. From
there every relocation is followed, bound as the linker binds it. A table that an object brings itself counts only if something reached refers
to it, as with `/OPT:REF`; a table that gen_cut.py took out is gone and reaches nothing. Sections that are no COMDAT stay in the image whether reached or not:
gen_reach.py counts what would be open if they were a start too, and only trapped uses may be among it.
A function outside that set comes from the scaffolding of a row (inline copies, helper classes). If it uses a name that nobody supplies, its
section leaves the build copy, with the sections that need it. Where such a use sits in a section that cannot go, it leads to
`__lk_unreached`, which shows a message and ends the process (`trapped.tsv`). Nothing is trapped without that proof.
check_link.py `--reach` does not take gen_reach.py's word for it: a function that was cut although something still refers to it comes up as a new
open name, each row's function must still be there, and the finished link is walked again for the trap.

What stays open is real work: `LINK_STILL_OPEN.tsv` in `rebuild/candidates/manual/naming/link_first/` has the reason, the path from a landed row and what
a person must do; `LINK_CLOSED.tsv` says how each of the others was closed and names the functions that nothing reaches; `LINK_TABLES_NOW.tsv` does the same for the tables.

link.exe does not search the libraries for the default of a weak name, and gives no message then. So an alias to an import needs a use of its own:
gen_data.py writes `/INCLUDE` for those, check_link.py counts any other.

`names.tsv` of gen_data.py has the reason for every name that stays open; `gaps.tsv` the words between the names that are zero in the build although
retail holds an address (or a number that looks like one) there. A row that indexes past the end of its variable would read them.

What link.exe 7.10 does, tested with small objects: names used only in a copy it throws away are still reported, so the copy must leave the
object; it does not follow a chain of aliases (`a=b`, `b=c`), so `a` gets `c` itself, but it does take an alias for the default of a weak name; an alias on the command line and one inside an
object for the same name do not collide.

Where a retail table starts and ends: every table is stored into an object by `mov dword ptr [reg+d], imm32`, and no word inside one is
(all 2,665 tables with type information, `rtti.stored`); so the next stored address bounds a table. `tables_norightcopy.tsv` is the list for
repairing the rows (committed as `rebuild/candidates/manual/naming/link_first/LINK_TABLES.tsv`: names and addresses only;
`LINK_TABLES_OPEN.tsv` beside it lists the 189 tables whose copy the build takes from an object without a comparison, with the rows that emit them).

A table name that means several tables of retail (a class name used for two classes, a base inside several ones) is bound per store, to the table at
the address retail stores there; if no settled table stands there it is written as `__lkvft_<address>` (build copy only). All 18,129 stores in
verified code hold the address of the table they are bound to (at 60702875d4).

Known differences from retail: no type locators (the word before a table is reserved, zero; the exe imports neither `__RTDynamicCast` nor
`__RTtypeid`). `tables_open.tsv` lists the tables whose object copies stay although none is right, `shared.tsv` the names that several rows claim.
check_link.py prints how many of them still have a definition, and how many get one through another name: both must be 0.

Names that several rows claim, and copies that differ, are worked around in the build copies only (the owner decided this). `shared.tsv` stays the list
for repairing the rows:
- Each of these rows is defined as `__lkfn_<address>`. A use goes there only if its own retail address can be read, one relocation at a time
  (`moved.tsv` has all of them, with the reason where a use stays). Nobody defines the shared name, so the other uses stay open.
- An edited row object no longer proves anything about retail; proofs use the original objects, never these.
- A modded function that calls a shared name cannot be matched to the exe: there is no retail address for a new call, so its name stays open.
  Real names are still needed.
- A function without a landed row whose copies differ is private to each object that has one (`private.tsv`; names in
  `rebuild/candidates/manual/naming/link_first/PRIVATE_COPIES.tsv`): storage class 3 and the selection `no duplicates`, as cl writes a static function.
  Before, the link kept the first copy for all. An object that needs the name and has no copy finds none any more.
- link.exe 7.10 does not take a private function as the default of a weak name (`??_EX` for `??_GX`; tested), and it reports an undefined or weak name
  that nothing uses. So such uses go straight to the private function, and names without a use leave the symbol table.

One storage per writable variable. An object that defines a variable has a place of its own for it, so two rows of one retail variable worked on two.
gen_vars.py says when a definition becomes a reference to data.obj; the lists are in `rebuild/candidates/manual/naming/link_first/` (names and addresses only):
- `SPLIT_VARIABLES.tsv`: the addresses that have several storages, with the rows that use each. The build has one where the second
  column says yes; the rows still need one name.
- `VARIABLE_NAMES.tsv`: the names made from an address (`__lkvar_<address>`), only for file-local variables. An external name always stays as it is.
- `VARIABLES_LEFT.tsv`: the variables that keep their own storage, with the reason. For an external name it is all or nothing.
- `DATA_VALUES.tsv`: definitions with another first value or size than retail. The rows need the repair; the build does not merge them.
- A start-up pointer that is not one of retail's 490 becomes a zero word, which `__initterm` skips. A variable that keeps its own storage and was filled by
  such a constructor stays zero (`loses_its_constructor` in `VARIABLES_LEFT.tsv`, 34). 32 of them have no use in a landed row's own function (only copies and
  scaffolding read them), so nothing misses the value; the two with an address belong to rows that need a repair. The order of the start-up table is not
  retail's yet. One of the 490, `___security_init_cookie`, comes from the C runtime's
  `secchk.obj` (`.CRT$XCAA`), which the link pulls anyway.
- A COMDAT variable takes the sections associated with it along when the linker drops it; `coffedit.cut(alone=True)` keeps the constructor and its
  start-up pointer, because they belong to the row.

Data from vendor objects (`gen_layouts.py`). Every block stands in retail byte for byte outside its address words, and each address word leads to data or a landed
row that the vendor's object names there. `layouts.tsv` has the library and member of each block; a block that differs is in `layouts.tsv.refused` with its reason
and stays open. Checked 2026-12-23 (39 blocks, none refused):

| from | blocks |
|---|---|
| `dinput8.lib`, DirectX SDK Summer 2004: `dilib1.obj`, `dilib2.obj`, `dilib3.obj`, `dilib5.obj` | `c_dfDIMouse`, `c_dfDIKeyboard`, `c_dfDIJoystick`, `c_dfDIMouse2`, each with its object table `c_rgodf*`, which lies in `.text`, in the library as in retail |
| `dxguid.lib`, same SDK: `dxguid.obj` | the nine `GUID_*` that those tables point at |
| `strmiids.lib`, same SDK: `strmiids.obj` | `IID_IPinFlowControl`, used only by the DirectShow base classes |
| libvorbis 1.0.1: `registry.c`, `window.c`, `mapping0.c`, `res0.c`, `floor0.c`, `floor1.c`, `psy.c` | the registry, the export bundles, the windows, `FLOOR1_fromdB_LOOKUP`, `ATH` |
| libogg 1.1.1: `bitwise.c` | `mask` |

`floor1.c` and `psy.c` fail with the recorded `/Gr`; the tool compiles them without it. That changes names and calls of functions, not the data.
Seven variables of FableWin.pdb carry a wrong type record (listed in `test_small.py`), so their size from the PDB is wrong too; none is a name the link needs.

All of the above in one call: `chain.sh` (its head names the variables), `chain.sh tests` for the test programs. A probe folder is made by `../probe/build_objs.py` and
`../probe/tables.sh`; `../probe/carry.sh` carries one forward to a newer commit. It is proven on a real case: from fa48c665c6
to d9be0fb1ba 509 of 55,371 objects were compiled again; of 420 kept ones that were compiled for the test none differed.

Names that need no kit any more: the vendor data above; `?gSkinIME@@3UIMEUI_APPEARANCE@@A` (its class in the PDBs says that the word 0x00404040 is a colour, not an address);
`?ApplyFilterOrder2_quad@CReverbFnsSSE@@...` (the member `ReverbFns_SSE.obj` of the CODA library is proven for this function and cut down to it, because its other
functions are landed rows); a library member is always cut down to the proven names.

## Link time

link.exe 7.10 compares the name of each new object with the names of all earlier ones. With full paths that share their first 130 or so letters the reading grows with
the square of the number of objects and takes more than two hours for the whole link. `run_link.py` therefore links through names of four letters that differ from the
first one on (hard links, same files, same order) and puts the real names back into the log and the map. Processor seconds until the linker stops at its open names, first objects of the link:

| Objects | Full paths | `o\<address>.obj` | Address backwards |
|---|---|---|---|
| 1,000 | 3.2 | 0.5 | |
| 2,000 | 12.3 | 1.5 | |
| 4,000 | 46 | 5.5 | 1.9 |
| 8,000 | | 14.5 | 7.0 |
| 16,000 | | | 30 |

The 9,730 aliases cost nothing that can be measured (4.9 against 3.2 s at 1,000 objects, 12.0 against 12.3 s at 2,000).
