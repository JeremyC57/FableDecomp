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
| `gen_vendor_objs.py` | vendor objects (CODA, LZO, zlib) behind names no library defines; written only when `lib_verify.py` says MATCH |
| `check_implibs.py` | imports and C runtime: names in / resolved / refused with the reason, retail's table both ways, a small test link |
| `test_implibs.py` | eight inputs with one mistake each (seven for the check, one for the generator); each must be caught |

Run (lane environment sourced, `LP` = the probe's folder, `OUT` anywhere outside the repo; about 45 s in all, the test 60 s more):

```
G=tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen; W=$WINEPREFIX/drive_c/windows/system32
tail -n +2 $LP/unresolved.tsv | cut -f2 > $OUT/names.txt
python3 $G/uses.py $LP/obj $LP/rows.tsv $LP/self.tsv "$FABLE_EXE" $OUT/names.txt $OUT/uses.tsv
python3 $G/gen_implibs.py --exe "$FABLE_EXE" --root $FABLE_ROOT --uses $OUT/uses.tsv --out $OUT/libs \
  --libdir $FABLE_VS2003_LIB --libdir $FABLE_VC71/lib --ordinals $W/wsock32.dll --ordinals $W/oleaut32.dll
CHECK="--exe $FABLE_EXE --root $FABLE_ROOT --uses $OUT/uses.tsv --unresolved $LP/unresolved.tsv --coff $LP/coff.tsv --rows $LP/rows.tsv
  --libs $OUT/libs/imports.rsp --lib $FABLE_VS2003_LIB/oldnames.lib"      # quote the exe path if it has spaces
python3 $G/check_implibs.py $CHECK --out $OUT/check --link $FABLE_VC71/bin/link.exe
python3 $G/gen_vendor_objs.py --exe "$FABLE_EXE" --root $FABLE_ROOT --names $OUT/check/names.tsv --out $OUT/vendor
python3 $G/check_implibs.py $CHECK --lib $OUT/vendor/<each>.obj ... --out $OUT/check_v --link $FABLE_VC71/bin/link.exe
TEST_OTHER_DLL=$W/oleaut32.dll python3 $G/test_implibs.py $OUT/libs -- $CHECK --out $OUT/check
```

`gen_vendor_objs.py` needs `FABLE_THIRDPARTY` (LZO, zlib trees) and `FABLE_LIBSIG_LIBDIRS` with the GameCODA library folder
(`vs2003rtm=<dir>:coda=<dir>`); without them the names stay refused.

What a refusal means: the name has no evidence, or retail contradicts it. The libraries on disk hold more than retail imports, so the
real linker resolves some refused names without a message (`__imp__GetLocalTime@4`); only `names.tsv` shows them. They are wrong rows,
to be fixed in the row. `wrong_uses.tsv` lists calls that use a proven library name where retail calls something else, `wrong_slots.tsv`
vftables in objects that say `_purecall` where retail has a function, `data_twins.tsv` other names of the C runtime's variables.
