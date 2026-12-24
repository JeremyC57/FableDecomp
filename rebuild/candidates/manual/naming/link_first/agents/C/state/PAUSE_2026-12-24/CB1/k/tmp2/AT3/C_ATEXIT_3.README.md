# C_ATEXIT_3: 4 rows, exit destructors of four static strings come from the unit that defines the string

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02. The four exit functions that C_ATEXIT_1 left out. Every row's own function keeps its bytes. No shared header, no initializer and no game function changes.

**Problem and fix.** As in C_ATEXIT_1: the compiler makes a function that destroys a static string at exit. The four stood as separate rows, with a made-up object `g_AutoTinyThunkObject_...` and a made-up method `Invoke`. Each is now an Option S thin row: comments and one include of the file that defines the static.

| Row | Variable | Address | Unit | Destroys |
|---|---|---|---|---|
| 0x01229BA8 `_$E2` | STrapCycle | 0x013BAE00 | 0x00788198, a game function; its initializer 0x0121F074 is a thin row of it already | CCharString, 0x0099EAE0 |
| 0x0122A690 `_$E2` | NBankFileManager::SymbolHeaderDir | 0x013CA7D4 | 0x01224030, the initializer row | CWideString, 0x0099B510 |
| 0x012299B0 `_$E2` | g_CCharString_013bad28 ("%%%NULL") | 0x013BAD28 | 0x0121ECA0, the initializer row | CCharString, 0x0099EAE0 |
| 0x0122A1C0 `_$E2` | g_CCharString_013bafcc ("%%%NULL") | 0x013BAFCC | 0x0121F740, the initializer row | CCharString, 0x0099EAE0 |

**Why a kit of their own.** The four files define something with an external name (three variables, and the function CTCMeleeTrap::InitialiseContinuousPlay). Gate step 7b links the new objects with every landed row whose own name is new in the kit. C_ATEXIT_1 brings initializers named `_$E1`; so the parents of these rows, named `_$E1` too, were linked next to the thin rows that compile the same file, and the linker saw each name twice. These names are static, nothing is defined twice in a link by units. A kit without an `_$E1` does not meet this.

**Evidence.** Two of the statics have an exit procedure in Ego_r.pdb and FableWin.pdb that names them; the row's comment quotes it. The two "%%%NULL" strings have none and keep their landed names, which are made from the address. No source found so far names them. NBankFileManager::SymbolHeaderDir gets its first line in the binding table through 0x0122A690.

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All four are equal, and every address in them (variable, destructor) is the one in Fable.exe (logs/own_functions.txt). Gate step 4c leaves rows that only include another file out.

**Copies.** COPIES

**Selection.** NODUPLICATES -> ANY for all four: before, each row defined a global function; now each is the compiler's own static function, which no other object can see. No line in HOME_CHANGE.tsv.

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (three callers) and 0x0099B510 `CWideString::~CWideString` (one caller).

**Counts.** Three rows of entries 195 and 238 of plan C3. 0x0122A1C0 is in no plan entry. Account B wrote 0x0122A1C0 independently, with the same include.

**Tests.** The four tests are models: a static object of this shape is destroyed once, by its destructor. They do not run the row's code. All 4 pass.

**Checks.** Behaviour tests on the staged kit: 4 PASS (logs/kit_tests.log). Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 4 rows, exit destructors of four static strings come from the unit that defines the string
- Body: the compiler makes an exit function for each static CCharString or CWideString. Four exit rows include the file that defines the static and have no code of their own. The function of every row keeps its bytes. Nothing else changes.
