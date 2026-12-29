# 0x00CBFB7D RunCutsceneMacro without the 29 dead asserts (draft, not landed)

`00cbfb7d.cpp` + `headers.diff` (six new switches, off by default, in five shared headers): 74,778 bytes and 4,602 references equal to Fable.exe
(exe.py and retail.sh), compiled twice: by the agent and again by the coordinator. No assert, asm or volatile in it.

Cause: the landed text used other statement forms and inline bodies than the original. They give the same code, but VC7.1 weighs a call site with the
size of the whole caller, so other calls were expanded; the asserts were padding. The forms now follow the debug build FableWin.exe (0x035A1B36).

Open, to be said in the kit's README:
1. One x87 operand order (0x00CC5962) fits with this number of locals and one fewer, not with one more. Weak evidence for that one place.
2. Three members are forced inline (CVectorMap::Find, the key compare, CRGBColour::Initialise): needed, Fable.exe expands them, no second source.
3. CDefPointer::operator-> goes through Get(), the debug build returns the member directly.
4. 0x00CD2D0B is landed as ~vector<long>; both PDBs say ??1?$vector@PADV?$allocator@PAD@std@@@std@@QAE@XZ: rename with this kit, then use <char*> here.
Before a kit: header proof over all readers (fable_string.h: 9,828 rows), the row's test with error controls, Inline-budget lines for point 2.

Other rows with such asserts: 145 rows, 584 statements. The assert in GFDebugPDynamicCast can simply go in 0093aa40 00ba6fa0 00ba77b0 00ba50a0.
Largest others: 00b77370 (89), 004a3740 (80), 00502e90 (22), 00bb3e80 00b10b10 (11 each).
