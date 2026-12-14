# Haunted House Main at 00E93EB0

Use selected/00e93eb0.cpp and selected/00e93eb0_test.cpp together with the merged header patch in hdr/PATCHES.json. The earlier rows/00e93eb0 source reproduced the bytes only in a group which also defined CSingingStone::Init, DepopulateLevel and the Haunted House factory. Exclude that group. The new primary has no other externally shared strong function. The anonymous reference names Main alone. It disappears from all seven links. The earlier 5-byte level cleanup and wrong 00D80C00 association no longer occur in this object.

## Why this spelling

FableWin module 23 marks this virtual Main inline with frame flags 0x28030. The opt-in FABLE_RETAIL_HAUNTED_MAIN_PASS33 puts it in the class. The only method reference in the anonymous namespace is a qualified call to make the compiler emit the virtual body. No other script body or factory helper is included.

The compiler expanded three indexed candle loops and retained the subscript call in the last one. The first three now use Candles.begin()[i], with the same bounds and element type. The last one uses Candles[i]. VC7.1 uses the existing explicit instantiation in 00CD1FB1 via an extern template declaration. This MSVC extension produces warning C4231 on 3077 and is guarded for other compilers. The final termination branch invokes the same empty Return through a typed local member pointer. That expression is inferred. The compiler folds it to the direct call to 00E95380 at +139F. No fabricated address or instruction is involved.

The original grouped /d2inlT73 threshold stays in the flags. The default produces 5,221 bytes. At 72 it produces 5,157. With the normal inline subscript in all loops and a typed final return the earlier isolated build lost the last call to the subscript. Forcing only that subscript using inline_depth(0) recovered all the fields but required 5,333 bytes. The external instantiation gives 5,321 bytes and 204 fields. With this declaration alone and a plain final return it gives 5,305 bytes and 203 fields. See controls/COMPARISON.tsv, control010 and selected. No depth pragma is needed in the final source.

## Apply together

* Stage the four rows under rows/00e93eb0/respell and the 00CB7940 replacement from respell. callers/EDIT_SCOPE.tsv gives six self records including the new Main, two changed operands and eleven superseded Add bindings. The typed AddSpawnedFunction witness at 00CDD380 remains. The callback at 00CB8D10 replaces the generic vtable description with CCountedPointer<CSpawnedFuncBase>::DeleteData from FableWin and two callback uses. See stage/CATALOG.tsv and the four PROBES files for evidence. Do not install the checker's local oracle mirror.
* The two production orders prove the 22 thread polls, four binding constructions, one thread queue insertion and one vector subscript against the corrected symbols. All 28 earlier name conflicts on this row are covered. The 597 caller fields include both deletion fields and the 41 RunCutsceneMacro vector accesses. The five sites in callers/UNBUILT.tsv are beyond the relevant compiled extents. They have no old in-scope COFF operand to rename. Keep them for future function discovery.
* The separately compiled test constructs the quest with the shared type. Its temporary callback services check the calls and arguments. In integrated tests the production owners are selected ahead of the host. The fixture-only 00CD1FB1 provider in the standalone test is the vector implementation itself. Windows LINK reports LNK4078 for section attributes. No duplicate or forced link is used.

## Results

The primary and five companions pass the staged leaf, relocation and copy checks. MERGED.tsv confirms code, operands, selection and tables for twelve merged builds including tests. The primary has 11 equal copies and 23 unreachable unregistered copies. GATES.tsv counts 178 checked symbol references for the primary. LIVE_FIELDS.tsv also checks the other fields for 204 total. SUMMARY.tsv has the seven passing images. Each checks 91 table slots. Each of the two largest selects 23 measured bodies and 213 fields. Five runs cover 49,020 cancellation and ordinary paths each. Two runs cover 2,160 paths each with real thread termination.

The supplemental active/ pair compiles the existing 00E95F80 with its recorded /d2inlS20. Both orders dispatch the real creation slot and pass 4,096 allocation and deletion cases. Both check the 53-byte binding constructor, 4-byte getter, 272-byte creation function, 48-byte deleting destructor, 17 fields and nine slots. Six of the nine slots are controlled services. The active test and its copy of the unchanged 00E95F80 source are evidence only.

Replay with the lane Python from pass33 using hauntlive63.py, hauntcontrols63.py, hauntproof63.py, hauntstage63.py, hauntcreate63.py and hauntactiveproof63.py. Use the supplied caller scope before running the staged checks.

The [spawn caller](callers/spawn/README.md) also passed both link orders with the real 00E95F10. Each order checks 27 selected bodies, 222 operands and 105 table slots, then exercises 2,160 paths. The caller scope and the selection records distinguish proposed owners from test services.
