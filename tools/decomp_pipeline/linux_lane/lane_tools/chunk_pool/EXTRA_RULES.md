# Extra rules for every chunk agent (on top of your PROMPT.md)

- No git at all, not even read-only commands (git log/show/status/diff/grep).
- Never write anything under /home/user/FableDecomp; work only inside your own agentNNN directory. Never delete or move your src/, test/ or STATUS.tsv; they are the hand-over. Do not `cd` into your directory; use absolute paths, and always source the env lines the brief gives before compiling.
- Never kill processes you did not start; if a cl.exe of yours hangs, kill it by its explicit PID only (never pkill -f).
- Respect the 10-grade budget per row (owner 2026-11-10: "make it 10 grades to make getting matches more likely", was 4; keep a per-row count in STATUS.tsv notes): the budget is 10 grades per row PER PASS (owner 2026-11-11: "it can do 10 per row per pass"; grades of earlier passes do not count); after 10 grades in a pass, park the row with its best source and a one-line "next idea". Grade with gall.sh or p.sh: g.sh ignores the `// Leaf:` and `// Flags:` lines, so /Gr and /GS rows show a false DIFFER through it. Keep exactly one real `// Flags:` line per source (any comment line starting `// Flags:` is parsed as flags).
- No `__asm`, `naked`, `_emit` or `volatile` anywhere, tests included, and no identifiers containing the substring `_emit` (use `gEmitter`, not `g_emitter`). A dead load that survives a constant-true condition is the signature of a volatile member: park such rows after 1 grade as "volatile candidate". A test that needs an SEH fault calls `RaiseException(0xE0000001, 0, 0, 0)` declared as `extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long, unsigned long, unsigned long, const unsigned long*);` -- do not include <windows.h> in lane tests (cl hangs). Keep every source self-contained: an #include of a file missing from the work dir hangs cl with no error. VC7.1 `<cwchar>` has no `std::wcsrchr`; naming `wchar_t` needs `<stddef.h>`. VC7.1 tests cannot use local structs as template arguments; a brace-initialised iterator in a `for`-init is a syntax error.
- Jump-table switches: relocation masking cannot check which literal goes with which case, so verify every case-to-string pairing against the retail table by hand.
- Import thunks: 0x00BFEB22 is MSVCR71 `operator new[]` and 0x00BFEA1A scalar `operator new`; call the one retail calls (the lander rejects a mismatch as RELOC_IDENTITY).
- The oracle rows were bounds-checked before cutting (rebuild/candidates/manual/BOUNDS_FIX.tsv). One known exception: a function whose last instruction is a noreturn call (or `throw`) owns the 0xCC VC7.1 emits after it, which the cutter strips; if your object is exactly one 0xCC longer than the row for that reason, note it in STATUS.tsv as "int3-after-noreturn", keep the source and its passing test in differ/ (as <addr>.cpp and <addr>.test.cpp) with LINE 1 the usual `// <Module>::<Name>(<params>) -- ...` line and LINE 2 a `// Grade: DIFFER(N+1vN) -- int3-after-noreturn ...` line (it is landed against the N+1 span). Any other row that looks cut wrong: say so in NOTES.md with evidence.
- **[Superseded 2026-11-05 by `docs/pipeline/ASM_RULES.md`: no `__asm` in a row source any more; asm only in shared helpers.]** Retail inline asm (`rdtsc`, a bare `fistp dword`, `fnstcw`/`fldcw`, `cpuid`, esp stack switches, hand SIMD kernels) cannot come from C++. Owner 2026-10-27: such a row is reconstruction, grade `retail_asm` (crawl/purity.py), with no instruction-count cap: write C++ around the retail `__asm` block, add a `// Retail-asm:` line citing the retail address(es) and naming the instruction(s) no C++ route produces (and the routes you ruled out), no naked/_emit, no `ret` inside the asm. Keep such sources in a `retail_asm/` folder (the land scripts' grep refuses `__asm` in src/; the coordinator lands them with vland.py). The x87 operand order of a double global times a float/long (`fld qword [g]; fmul dword [x]`) is a known lane gap: park after 1 grade.
- STLport-over-CCharString algorithms: put the real `CBasicString<char>::operator<` body (landed 0x00429950) above the callers under `#pragma auto_inline(off)` (read `other` first). More generally, when the retail TU holds a callee's body, a same-TU stand-in body under `auto_inline(off)` + `__declspec(noinline)` lets VC7.1 keep registers and home temporaries in dead argument slots; if retail homes an STLport tag on a LIVE argument slot, give the tag-taking callee a same-TU noinline body that never touches the tag. `__false_type` and iterator tags need a user constructor or VC zero-stores them. In STLport sorts with a by-value comparator, compile operator() as a same-TU noinline stand-in (except in `__unguarded_insertion_sort_aux`, where it stays declaration-only).
- STLport 4.6: model containers and algorithms as templates in namespace `std` (owner 2026-10-25: retail's STLport has no own namespace, RTTI is `.?AU?$pair@...@std@@` and Fable.exe holds 0 `@_STL@@`; never write `_STL`, and not plain non-template functions) so the mangled names match retail; `__fastcall` goes on the template definition; explicit instantiation emits inline templates as their own COMDAT rows; model char_traits/allocator as `class`; vector ctors need the real `_Vector_base` + `_STLP_alloc_proxy`; `find`/`lower_bound` wrap out-of-line `_M_find`/`_M_lower_bound` returning node pointers; map walks use the static `_Rb_global::_M_increment(node)`; map::operator[] = `__default_constructed((_Tp*)0)` + map::insert wrapping insert_unique; iterators passed by value need a user copy ctor (list: split `_Nonconst_traits`/`_Const_traits`); a pair with a user ctor returns through a hidden pointer; `copy_backward`/`__pop_heap`/`__copy`/`__linear_insert`/`__uninitialized_copy`/push_back may need `__forceinline`; under /Gr STLport's free inline operators are `__fastcall`. Two-call float comparators where retail loads the second argument before the first result's `fstp` are a known lane gap: park after 2 grades. Generated engine headers for string-bearing classes may carry Ego_r layouts (0x1C strings); TLC STLport strings are 12 bytes.
- Return-block order: two identical early returns keep the merged block on the fall-through; one `||` moves it to the function end. Anonymous-namespace functions must be defined inside `namespace { }`; their leaves end in `?A0x` and match by prefix (`?Name@`).
- GetInterface: the one-ternary store `*ppOut = (T*)((it==last || t<it->type) ? last : it)->component` and the if/assign form compile to different loads; try both. GetInterface templates are `__forceinline`. CBaseClass is polymorphic.
- Interface type numbers come from GetInterfaceType (vtable slot 21): CTCHeroStats 4, CTCCarryable 0x47, CTCWeapon 0x48, CTCWeaponTrail 0x4C, CTCQuestCard 0x6C, CTCSpecialAbilities 0xA7, CTCCreatureHitNotification 0xCD.
- egor_pdb_names.tsv / fablewin_pdb_names.tsv are keyed by DONOR (debug-build) addresses, not retail: use them as name sets, never by address. FableWin.pdb `@Name@N` names are extern "C" `__fastcall`. PDB def types are `class` (mangled `V`), not `struct`; nested classes mangle with their outer class; STLport list/allocator are `class` but `pair` is a `struct` (PDB name sets mangle U?$pair@, never V). Retail STLport lists are 4 bytes and vectors 12, so PDB member offsets run high in STL-bearing classes. C3DVector is 1-aligned (pack(1)) in retail. engine/CTCBase.h models the vptr as a data member: never add a `virtual` derived override on top of it. Retail CThingPhysical has Scale at +0x9C and Health at +0xB4 (the generated header is off).
- Retail STL is STLport 4.x (not Dinkumware): name algorithm rows with the STLport spelling, not the propagated Ego_r spellings.
- Vtable RTTI names in rebuild/manifest/rtti-vtables.tsv drop template arguments; demangle the full `.?AV?$...` type descriptor with tools/decomp_pipeline/naming/msvc_demangle.py (read-only).
- Every source needs a `// Leaf:` line naming the exact object symbol (mangled prefix for operators/ctors/dtors/templates, e.g. `??$uninitialized_fill_n` so it doesn't also match `__uninitialized_fill_n`; function and member templates `??$name@`; member-template operators `??$?R...@`); check it against `objdump -t` of your object -- a leaf that names no symbol silently grades the largest function.
- finish.py's line-1 parser splits on `::` before the first `(`: keep template arguments that contain `::` out of line 1, but do not invent class names to do it (write the plain template name without arguments instead, e.g. `CVectorMap::Add(...)`). If no PDB name exists for a function, say "descriptive name" in NOTES.md.
- g++ test models that check `sizeof`: `unsigned long` is 8 bytes on x64, use `unsigned int`. VC7.1 has no NRVO: test helpers return temporaries, not named counted locals. Compare floats in tests with a tolerance.
- Run finish.py last, then reply with a short report: matched/parked counts, per-family summary, parked rows with what still differs, label corrections (incl. already-landed rows whose names look wrong), and GOTCHAS one-liners.
- (chunk 422) Same-TU `__declspec(noinline)` bodies of out-of-line callees that take a local's address make VC7.1 treat the local as uncaptured; try this before calling a register/dead-store diff an LTCG gap.
- (chunk 422) Catalog labels propagated across byte-identical bodies are often wrong for STLport helpers (sort/heap/list); name from the PDB name sets + callers, not the catalog.
- (chunk 431) The landing purity grep rejects `volatile` anywhere, even in a Win32 prototype: declare `InterlockedDecrement(long* addend)` (same `_InterlockedDecrement@4` import).
- (chunk 432) A `// Leaf:` whose class/struct letter (V/U) disagrees with the source matches no symbol and grading silently falls back to the largest function: always confirm the leaf with `objdump -t`.
- (chunk 433) 0xC08AE0..~0xC40000 is the libpk audio/middleware library: no PDB/RTTI, Dinkumware STL (also namespace `std`), LTCG static helpers with esi/edi/ebx register args (lane gap). Reuse $S/w22/agent431 and agent433 NOTES.md models.
- (retry pass 2, overrides earlier "park" advice) The x87 double-global-times-float gap is a spelling: write `(float)g_Double * x` (no code emitted without /Op; gives retail's `fld qword [g]; fmul dword [x]`). The map::operator[] late pair store is NOT a gap: give `insert_unique(hint, v)` (reading v) a same-TU noinline body. Rows over invented flat containers often match once rewritten as real STLport 4.6 templates (`_STLP_alloc_proxy`, `_Rb_tree_iterator` over `_Const_traits`/`_Nonconst_traits`, static `_Rb_global<bool>::_M_increment`).
- (chunk 437) The scratch grader ignores relocation identity: a call to scalar `operator delete` (??3) where retail calls the `operator delete[]` import 0xBFEB1C grades RELOCATION_MATCH but vland rejects it. Check that each call target matches retail's import.
- (chunk 439) Declare `void* __cdecl operator new[](unsigned int);` or `new T[n]` calls scalar new; declare ceil etc. `extern "C" __declspec(dllimport)` for the IAT call. Check every call target against retail.
- (chunk 441) vland also rejects one modelled global that binds several retail addresses: model each retail global separately.
- (chunk 446) 0xC89xxx..0xC9Exxx is Xiph Ogg Vorbis (libVorbis I 20030909, post-1.0.1 CVS) inside libpk: write rows from the Xiph sources under their real names; LTCG API = `extern "C" __fastcall`; memmove etc. need `__declspec(dllimport)` for the IAT call.
- Call-target check before finish.py: q.py masks call targets, the lander does not. Run
  `A=$S/w22/agentNNN python3 $S/w22/calls.py` over your rows, or
  `objdump -r` your object, and confirm every call goes to retail's target (e.g. STLport list nodes allocate
  with malloc 0xBFEA0E, not ::operator new).

## Owner rules and decisions, 2026-10-26 (override anything above that disagrees)
- CLASS KEY = RETAIL'S. MSVC mangles struct as `U`, class as `V`. Use the key retail's PDB name sets show for each type
  (grep `V<Type>@@` vs `U<Type>@@` in ghidra_out/egor_pdb_names.tsv + fablewin_pdb_names.tsv). For a `V` type write
  `class X { public: ... };` (leading `public:` keeps access). The generated engine headers still say `struct` for every
  type (a class-key pass is regenerating them): when a header's key is wrong, your own local declarations/forward decls
  and every `// Leaf:` must still use retail's key; note the header in NOTES.md "Header debt". C structs retail keyed `U`
  (and STLport `pair`) stay `struct`.
- RETAIL CONTAINER SIZES (STLport 4.6, verified against landed byte-exact code): list 4, vector 0xC, map/set/multimap
  (_Rb_tree: header +0, node_count +4, compare byte +8) 0xC, basic_string<char> 0xC, deque 0x28 (iterators 0x10 each),
  CVectorMap 0x10, vector<bool> 0x14. Ego_r-generated headers use Dinkumware sizes (list 0xC, vector 0x10, tree 0x10,
  string 0x1C, deque 0x18), so every member after a container is at the wrong offset (CStringParser real size 0x28,
  CAIBrain 0xA8 with Output +0x44, CGameCameraManager PObservedThing +0x100, CTCHeroStats off). Take offsets from
  retail code, never from those headers; record each header you had to work around in NOTES.md "Header debt".
  Exception: libpk (0xC08AE0..~0xC40000) really is Dinkumware.
- NO INVENTED STAND-IN TYPES for library code: no new CRetailTree*/CRetailList/CRetailVector-style classes; write the
  real STLport 4.6 template (`std::_Rb_tree<K,V,KoV,Cmp,Alloc>` etc.) instantiated with the PROVEN key/value types
  (owning class member type from the PDB, node size from the allocation, signed/unsigned compare from setl/setb).
  STLport _Rb_tree access (STLport 4.6 _tree.h): _M_insert/_M_copy/_M_erase private, _M_create_node/_M_clone_node
  protected. If the types are unprovable, use a descriptive `CUnproven<Kind>_<addr>` type and say so in NOTES.md.
- ONE RETAIL ADDRESS, ONE NAME. Before declaring any callee/global, look up its retail address in
  rebuild/oracles/reloc_bindings.tsv (symbol, target, address) and the catalog row's own name. If a PDB-confirmed
  spelling exists, use exactly that symbol (same class, key, access, const-ness, calling convention). Never invent a
  new spelling for an address that already has a correct one, and never declare an inherited base member on a derived
  stand-in struct (that mangles as Derived::f): reach it the way retail does (derive from the base, or the
  layout-rename include pattern: include the engine header under a layout name and derive from it). If every existing
  spelling is invented, prove the real one (PDB name set + vtable/RTTI + callee chain) or reuse the catalog row's
  current name; list every such callee in NOTES.md "Callee names".
- A destructor's identity is the vtable it stores first (e.g. 0x993B10 stores .?AVCDataStream@@ -> CDataStream::~CDataStream,
  not the derived class that called it). Derived destructors chain to the base destructor symbol.
- NScript script classes (CV_*, CQ_*, CQR_*) live in `namespace NScript` and are `class`-keyed, as both PDBs spell them.
- Names: from evidence only (PDB, vtable/RTTI, callers, strings). Propagated catalog labels are wrong more often than
  not. Where nothing proves a name, use one descriptive name and mark it "descriptive" in NOTES.md.

## Owner rule, 2026-10-28: names right the first time (overrides anything above that disagrees)
The owner wants every name an agent writes to be as close to retail as evidence allows, so that no later renaming pass is
needed. This covers the row's own function, every callee and global it declares, its class and template arguments, its
member names, and script names (NScript quest scripts: check work/aeon_lua_ports and docs/scripts/AEON_LUA_PORTS.md).
- **Prove before you write.** Settle each name from at least two sources: a PDB name-set entry plus donor order or size,
  an RTTI vtable slot, the sole caller's argument types, a literal string, or the real library source (STLport 4.6).
  Catalog and manifest labels are hints only; most small-function labels are propagated and wrong.
- **Exact spelling.** Class key (pdb_class_keys.tsv), namespace, const-ness, access (public QAE / protected IAE /
  private AAE, and the virtual / static forms), calling convention, return and parameter types: all as the PDB mangles
  them. Confirm the emitted symbol with `objdump -t`.
- **One retail address, one name, everywhere.** Before declaring a callee or global, grep `rebuild/oracles/reloc_bindings.tsv`
  for its retail address. If the bound spelling is right, use it exactly. If it is wrong, use the right one and record
  the fix (below); never copy a wrong spelling to keep the verifier quiet, and never bind a name that already belongs
  to another address. Byte-identical bodies at two addresses are two functions (retail has no identical-code folding).
- **No placeholders where evidence exists.** `vfunc_N`, `sub_<addr>`, `FUN_<addr>`, `_gapscan`, `Helper`, `Wrapper`,
  `View`, `Access`, `Methods`, `_Retail`, address-suffixed classes and free `@name@4` stand-ins for member calls are
  not acceptable when a real name can be found. A name that stays unproven after a real search is `CUnproven<Kind>_<addr>`
  or listed as Descriptive, with the search recorded in NOTES.md.
- **Fix what you find.** Hand back `NAME_FIXES.tsv` (`address<TAB>correct_symbol<TAB>evidence<TAB>wrong_spellings_seen`)
  for every retail address whose landed spelling (in reloc_bindings.tsv, a landed source or the catalog) you proved
  wrong. The coordinator respells the landed callers in the same landing and rechecks them, so no separate pass is needed.

## Owner decisions, 2026-11-01 (delegated to the coordinator under the rule "do what retail did"; override anything above that disagrees)
- **`volatile` where retail's bytes prove it.** A member that retail re-reads from memory with no intervening call or store
  (`cmp [ebp+N],reg ; je ; mov ecx,[ebp+N]`) and that another thread writes (completion records, thread flags) carries the
  qualifier in the retail class: write it with `volatile` and a `// Retail-volatile: <address>: <instruction pair>; <who writes it>`
  line (0x009C42F0 / 0x009C4F20 CFileInstaller::PCompletedRead). Still never as a spill trick: no `volatile` on a local, a
  parameter, or a member only one thread touches; the lander's grep is relaxed only for a source carrying the evidence line.
- **Portable spelling (owner, 2026-11-08):** write `FABLE_FORCEINLINE` (rebuild/include/fable_compiler.h), never a bare
  `__forceinline`: it is `__forceinline` under MSVC (same bytes) and `inline` elsewhere; the lander rejects a bare one (NOT_PORTABLE).
  Everywhere below, "`__forceinline`" means that spelling.
- **`__forceinline` on Lionhead header helpers is retail.** GetTC / PeekTC / GetInterface, C3DVector arithmetic and GetLength,
  CCountedPointer copy / Release: no out-of-line copy exists in the Ego_r / FableWin PDB name sets or in retail Fable.exe
  (thousands of use sites, all expanded), and plain `inline` leaves a call under VC7.1's budget. Keep `__forceinline` there;
  no re-author pass. Where an out-of-line copy DOES exist (HasTC: one in each PDB; GetInterface: one retail instance), prefer
  plain `inline` when the bytes hold and record which form the row needed. STLport members stay `inline` (their source is known).
- **(Superseded 2026-11-08 by the owner's library rule below.)** ~~libpk / GameCODA / Vorbis rows are ordinary C++ reconstruction.~~ The Rich header puts every compiled object on cl 3077, there
  is no vendor `.lib` to prove `toolchain_library`, and no PDB: author them as C++ under their own header names from the trace
  strings (GOTCHAS 0xC1xxxx..0xC9xxxx lines), Dinkumware STL for libpk.
- **Data-symbol spellings (VIRTUAL_SCREEN_WIDTH / HEIGHT, PMainGameComponent) stay as established** until a PDB data-symbol dump
  exists on the owner's machine (`cvdump -s` of Ego_r.pdb, S_GDATA32 / S_PUB32); keep them gated for respell waves, use the
  established spelling in new rows.
- **Parked pairs land together.** 0x00626E40 ConstructItemCategoryList is reconstructed first (same retail TU, before
  0x006276F0 GetItemsListUI); 0x00935E40 PutOutFire with its identical sibling 0x009363D0. Cut as one "pairs" chunk.

## Owner direction, 2026-11-08: third-party library code is isolated, identified and linked, not hand-written
Owner, verbatim: "if the audio code is a library, then we can typically skip it in a byte matching decompilation. The core strategy is
to isolate, identify, and link original or rebuilt library object files rather than rewriting them by hand."
- Third-party vendor code is not chunk material: the VC7.1 CRT, zlib 1.2.1, LZO 1.08, Xiph libogg 1.1.1/1.1.2 + libvorbis 1.0.1
  (except Lionhead's patched vorbisfile.c, which stays reconstruction), DirectShow BaseClasses (strmbase), DXUT ImeUi.cpp. Region map:
  docs/pipeline/LIBRARY_MAP.tsv; sources, versions, flags and routes: docs/pipeline/LIBRARY_LINKING.md.
- The route for those bytes is the one `toolchain_library` already uses (docs/pipeline/LIBRARY_SIGNATURES.md): build the vendor's
  original source unmodified with VC7.1 at the matching flags (or the vendor's shipped .asm), prove it against retail with the signature
  tools, and link it. Proven 2026-11-08: zlib 1.2.1 `/TC /MD /GS /DZ_PREFIX` grades RELOCATION_MATCH for z_inflate 0x00C02470.
- Correction (research, 2026-11-08): the audio block is NOT a vendor library. libpk + the "CODA" audio engine
  (0x00C086C0..0x00C89C10) and LHNetworkLib are Lionhead in-house code compiled in Lionhead's tree by the game's own cl 13.10.3077
  (Rich header: no foreign compiler; `d:\dev\audio\ver_fable_1.5_b\libpk\` paths and same-directory `.\PKC*.cpp` /
  `.\CCodaFrameStreamer.cpp` asserts). No legitimate source, SDK or object exists for them or for Sensaura's GameCODA (leaks are
  never used). The owner's condition ("if the audio code is a library") does not hold, so they stay reconstruction and are chunk
  material again.
- Already-landed hand-written library rows (owner answer, 2026-11-08: "Keep, label as library"): they stay landed and keep their
  grades; they are labelled as library code and reported apart from game code. When a vendor-built object is proven for the same
  range, the linked object becomes the row's provenance and the hand-written body stays as a readable reference.

## Owner decision, 2026-11-08: inline-budget residues may use an inline control (overrides the 2026-11-02 / 2026-11-03 bans)
Owner, verbatim: "as long as it does not affect portability, matches retail bytes, behaves the same as retail, and is clean c++.
then whatever you need to do, you can do it" (answer to: may a row whose only residue is VC7.1's inline-budget split -- retail
expands an inline callee at some sites and calls it at others -- use a compiler inline setting?).
- Scope: residues that are inline decisions (expanded vs called copies of an inline function, inline depth, caller-size cap).
  Not register choice, not block layout, not anything that needs asm; ASM_RULES and byte purity are unchanged.
- Order of preference: (1) plain C++ with retail-plausible control flow (the 2026-11-03 note below); (2) a per-row compiler flag
  with the source untouched: payload `"flags": ["/d2inlT<N>"]` / `"/d2inlS<N>"` (or a documented `/Ob<n>`), which becomes the
  catalog `CompilerFlags` and the row's `// Flags:` line -- the least invasive device, no effect on any other compiler;
  (3) a source-level MSVC inline control scoped to the affected code: `#pragma inline_depth(N)` ... `#pragma inline_depth()`,
  `#pragma auto_inline(off)` ... `(on)`, `__declspec(noinline)` / `__forceinline` on a row-local helper. A source device must
  leave plain, portable C++ for other compilers (pragmas other compilers ignore, or `#ifdef _MSC_VER` around the declspec).
- Conditions, all required: vland MATCH / RELOCATION_MATCH; the behaviour test PASSes (same behaviour as retail); no
  `__asm` / `naked` / `_emit` / `volatile`; shared headers as usual, no invented duplicate class model (two-view CScriptThing
  is NOT covered); pick the smallest N that matches and say why.
- Mark it: line 2 (or the line after the Leaf/Flags header) `// Inline-budget: <device> -- <which callee/sites; diagnostic evidence>`.
- The 65 landed `// Revisit: inline-depth` rows are compliant under this decision; their markers stay as provenance. The
  2026-11-07 ruling against a row-local `__forceinline` helper (0x0094AB00) stays for non-inline residues; for a pure
  inline-budget residue this decision allows it (preference 3).

## Coordinator note, 2026-11-03: per-call-site inline splits without pragmas
Retail mixes expanded and called copies of one plain-inline function inside one function; VC7.1 decides per call site from c2's
static block frequency (docs/pipeline/INLINE_DEPTH_REVISIT.md, 2026-11-03 section). Reproduce a split with plain `inline` and
retail-plausible control flow: a `do { ... } while (0)` statement macro used uniformly (e.g. at every terminate check), a loop
guard, a real loop. (2026-11-08: when this fails, the owner decision above allows an inline control.) Wrapping only some exits is accepted
only with a line-2 note that retail's construct there is unproven.

## Owner decision, 2026-11-02: inline_depth rows kept and marked
- The 129 landed rows with `#pragma inline_depth` regions and the 17 two-view CScriptThing rows stay. Line 2 of each carries `// Revisit: inline-depth` or
  `// Revisit: two-view-CScriptThing` (docs/pipeline/INLINE_DEPTH_REVISIT.md). (2026-11-08: `#pragma inline_depth` allowed again under the owner decision above; the two-view model is still banned.) A chunk that finds a pragma-free
  shape for one of them reports it; the coordinator tries it on the family and removes the marker from every row it redoes.

## Owner 2026-11-02: SDK packing boundaries retail used
"If that is how retail did it then you should too." Where the retail bytes prove a structure was compiled byte-packed by a Microsoft SDK
header (member offsets that natural alignment cannot give), include the SDK's own boundary exactly as the SDK header does:
`#include <pshpack1.h>` ... `#include <poppack.h>` (rebuild/include/pshpack1.h / poppack.h, directive text only). Cite the offsets in the
header comment. This is not a licence for authored `#pragma pack`: no packing without byte evidence (first use: CImaAdpcmCodec 0x00C5FA50,
mmreg.h's tWAVEFORMATEX / ima_adpcmwaveformat_tag).

## Owner decisions, 2026-11-03 ("faithfully recreate what retail did"; override anything above that disagrees)
- **D1 -- STLport `_Rb_tree::find` / `_M_find` are member templates.** Stock STLport 4.6.1 `stl/_tree.h` lines 457-467 declare
  `template <class _KT> iterator find(const _KT&)`, the const twin, and the private `template <class _KT> _Rb_tree_node<_Value>* _M_find(const _KT&) const`
  whenever `_STLP_MEMBER_TEMPLATES` is set (VC7.1: yes). Spell them so: `??$_M_find@<K>@?$_Rb_tree@...@std@@ABEPAU?$_Rb_tree_node@...@1@AB<K>@Z`
  (private `ABE`, node return, never `_Rb_tree_node_base*`, never a member of `map`/`set`) and `??$find@<K>@?$_Rb_tree@...` (`QAE` iterator /
  `QBE` const_iterator, hidden result). `map::find` / `set::find` stay non-template wrappers over `_M_t.find(k)`. The tree always has the five
  STLport arguments (`_Select1st` / `_Identity`, `less`, `class allocator`). A definer instantiates the member template explicitly
  (`template ... _Rb_tree<...>::_M_find<K>(const K&) const;` -- `template class _Rb_tree<...>;` does not instantiate member templates).
  `stlport/fable_map.h` already models it. Records: `rebuild/candidates/manual/naming/2026-11-03_decisions/`.
- **D2: STLport dispatch tags have an empty user constructor.** `stlport/fable_containers.h` declares `struct __true_type {
  __true_type() { } };` / `struct __false_type { __false_type() { } };` on the default path (the old opt-in
  `FABLE_RETAIL_STLP_TAG_CTORS` branch is gone). Retail never zero-fills a tag temporary: it passes the tag's address without a
  store (UpdateShadowedSpotLights 0x00B47F82..91, SwitchDoorsOnAndOff 0x00DEFB10). Include the shared header; do not declare the
  tags locally. Rows that still do are listed in `rebuild/candidates/manual/naming/2026-11-03_decisions/MIGRATION_TAGS.tsv` (2,464
  with a local user ctor, 630 without; untouched, migrate in a wave). All 2,263 landed includers rechecked byte-identical.
- **D3: GameCODA 2.10 EAX translation uses the SDK names.** Class `CEAXListener` (vtable 0x012B9340, was `CEaxContext`),
  `CEAXBuffer` (0x012B9344, was `CEaxSource`), `CEAXBufferList` (0x012B9338, was `CEaxSourceNode`), root `CCodaObjectBase`
  (0x012B5868, was `CPKObject`); the notification packet is `_CHANGES` (was `SEaxEvent`). One model each:
  `engine/CEAXListener.h`, `engine/CEAXBuffer.h`, `engine/CCodaObjectBase.h` (+ `EAXNativeTypes.h`, `CodaEnvironment.h`,
  `CodaMemory.h`, `DSound3D.h`); SDK member names with the offsets listed in the headers. Memory is the SDK's extern "C"
  `CodaMalloc` / `CodaFree` (0x00C3C360 / 0x00C3C370); `CCodaObjectBase`'s operator new / delete are inline forwarders to them,
  never a `??2`/`??3` symbol. SDK-proven method names: `AddToChangesList` 0x00C5FFB0, `Set3DBuffer` (private) 0x00C60FF0,
  `CommitEAX3` 0x00C65A00, `GetEAX4FXSlot` 0x00C66330, `GetEAX4Source` 0x00C66C90, `IsNaN(const _D3DVECTOR&)` 0x00C60B30;
  the rest keep their descriptive names on the new class. EAX 4.0 GUIDs are extern "C" (`DEFINE_GUID` = `EXTERN_C`;
  GameCODA EAX4Translation.obj relocates `_EAX_REVERB_EFFECT`): `_EAX_NULL_GUID` 0x012B9438, `_EAX_PrimaryFXSlotID`
  0x012B9458, `_EAXPROPERTYID_EAX40_FXSlot0..3` 0x012B9468.., `_EAX_REVERB_EFFECT` 0x012B94B8 (all in `engine/EAX40.h`).
  Exception by the same evidence rule: the SAL module's own copy at 0x012BEE90 is the C++ `?SAL_EAX30_ListenerProperties@@3U_GUID@@B`
  (the original GameCODA Update object relocates it; CSalOpenALReverb::Update 0x00C71870 is byte-identical). Local models spell
  the SDK struct tags (`_GUID`, `_EAXVECTOR`, `_EAXREVERBPROPERTIES`, ...), never `SGuid` / `EAXVECTOR` tags.
  Records: `rebuild/candidates/manual/naming/2026-11-03_decisions/`.

## Owner decision, 2026-11-03 (portable C++): asm only in shared helper headers
**[This section and its 2026-11-04 bullets are superseded by `docs/pipeline/ASM_RULES.md` (owner-confirmed 2026-11-05). Where they disagree, that page wins; notably the fixed "impossible list" is replaced by "the original code used asm", proven from retail bytes.]**
The end goal is a port with identical game logic, so no row source may contain `__asm`. Where retail itself ran an
inline-asm helper (bare `fistp`, `fnstcw`/`fldcw`, `rdtsc`, `cpuid`, `frndint`/`fscale`, the SSE vertex kernels, the libpk
MMX mixers), that helper lives in ONE shared header under its PDB name with two paths: the byte-matching `__forceinline`
`__asm` body (with the `// Retail-asm: <retail address, instruction>` line; grade `retail_asm` is unchanged) and, under
`#ifdef FABLE_PORTABLE`, plain C++ with identical semantics -- a compiler intrinsic only where plain C++ provably cannot
reproduce them. The rounding mode the asm depends on is stated in the header (a bare `fistp` rounds per the control word,
it is not floor). Every helper has a dual-path test (rebuild/tests/portable/) that runs both paths on the same inputs and
asserts equal results; a row that needs a helper calls it and is otherwise ordinary C++. Agents hand back new helpers as
headers, never as asm in the row.
- **Reaffirmed by the owner 2026-11-04:** rows are C++ recreations of retail's own code. Exhaust C++ spellings first (operand
  order, casts, temporaries, inline helpers, same-TU noinline callees); asm is the last resort and only for instructions VC7.1
  cannot emit from C++ (bare `fistp`, `fnstcw`/`fldcw`, hand SSE/MMX kernels). Isolate it: the shared helper header carries the
  `__asm` path and a pure C++ fallback under `#ifdef FABLE_PORTABLE` (the platform switch), so a modern compiler builds the same
  logic without asm. The lander rejects `__asm` in a row source or test.
- **Owner 2026-11-04, priority order:** (1) no asm: pure C++ is the goal; (2) only where that is proven impossible, the isolated
  helper above. "Impossible" needs proof, not assumption. Proven under VC7.1 (GOTCHAS rasm1 line, re-tested 2026-11-04: `(long)x`
  gives `__ftol2`, `/QIfist` gives `fistp qword`): bare `fistp dword`, `rdtsc`, `cpuid`, `pushfd`, MASM-aligned SIMD kernels. These look
  like asm but are C++: `exp`/`cos`/`sqrt` via /Oi, `#pragma intrinsic(log10)`, `_MM_GET/SET_ROUNDING_MODE`, and `(float)g_Double * x`.
  NOTES.md lists every helper call a row makes, with the reason it is unavoidable.
- Owner 2026-11-04: a row that needs an impossible-list instruction still LANDS (grade `retail_asm`): the row itself is C++ and calls the isolated shared helper (`__asm` path + `FABLE_PORTABLE` C++ fallback + dual-path test). It goes in src/ like any other match, never in differ/.
- Owner 2026-11-04 (C++ exhausted first, per site): before any row calls an isolated helper, every normal C++ method must be tried at THAT rounding/asm site and recorded. (1) Confirm in the retail disassembly that the site really is a bare `fistp dword` / `fnstcw`+`fldcw` / `rdtsc` / hand SIMD, not `__ftol2`, `fistp qword`, `cvttss2si` or a same-TU C++ callee. (2) Compile each C++ spelling: `(long)x`, `(int)x`, `(short)x`, a cast through a temporary, `(long)(x+0.5f)`, floor/ceil with /Oi and `#pragma intrinsic`, /QIfist, float vs double operands, a same-TU static/inline C++ callee, local vs member store; and grep landed rows that matched the same retail sequence without a helper. (3) Only if all fail, use the helper, and NOTES.md must carry a "C++ attempts before helper" table (site address, retail instructions, each spelling tried, what VC7.1 emitted). No table, no helper: the coordinator rejects the row. Never use a helper, asm or pragma for a non-rounding residue.
- Owner 2026-11-04 (intrinsic and macro wrapping): at every rounding/asm site the order is (1) plain C++; (2) compiler intrinsics -- pure C++, a match is genuine, not retail_asm. VC7.1 RTM ships `<mmintrin.h>`/`<xmmintrin.h>`/`<emmintrin.h>` (`_mm_cvtss_si32`, `_mm_cvttss_si32`, `_mm_cvtsd_si32`, `_mm_getcsr`/`_mm_setcsr`, packed `_mm_*`, `_m_*`) and `#pragma intrinsic` (`_rotl`, fabs, sqrt, log10 with /Oi); it has NO `__rdtsc`, `__cpuid` or x87-fistp intrinsic, so check what each emits; (3) macro wrapping -- the isolated asm may be a macro in a shared header (e.g. `GF_FLOAT_TO_LONG_NEAR(dst, src)`: `__asm` by default, plain C++ under `FABLE_PORTABLE`, `// Retail-asm:` line, dual-path test). An `__asm` macro names the caller variables directly (no parameter copy), a `__forceinline` function routes the operand through a frame slot, so pick the form whose bytes match retail and test both; (4) the existing `__forceinline` helper functions. The NOTES.md per-site attempts table records the intrinsic and macro-vs-function trials. The hand SSE/MMX parks (0x00988E80, 0x00989230, 0x00A9D480/580/750, 0x00ADF960, 0x00AE1320, 0x00AE29D0) and the landed asm_bake rows get the same order.

## Owner decisions, 2026-11-04: vendor-code names (libpk, GameCODA, strmbase)
- Vendor code with no PDB is named "as accurately named as you can based on either vendor code or based on what the code is doing".
  - A name from the vendor's public source (DirectShow BaseClasses, Xiph, MFC) is preferred.
  - Otherwise, a name describing what the body does is allowed in place of an address placeholder.
  - The class comes from the `__FILE__` / vtable / structure evidence. The method name must describe the body accurately; record that
    behaviour in the evidence column.
  - One retail address keeps one name, and the landed callers are respelled with it.
  - Fable code keeps the two-source PDB rule.
- Accepted: respells that replace a wrong propagated Fable label on a vendor callee (e.g. CTCOnHeroPush::IsAngry on a libpk
  function) with the vendor wave's decided name, even though vland then reports RELOC_NAME against the old label until the label is
  applied.

## Owner decision, 2026-11-05: stand-in names
- **The rule:** "stand in names are fine as long as they are consistent and named as accurately as possible based on what the code is
  doing and how lion head names things in retail."
- **A row may grade a stand-in symbol** instead of the catalog function's own symbol, when retail's exact form cannot be emitted
  from that TU. Examples:
  - a free `CEngineMap_PeekWaterHasType` for `CEngineMap::PeekWaterHasType`;
  - the real method on a stand-in class named after the real class.
- **Accurate** means the name says what the code does, with the real class and method names where they are known, in Lionhead
  style (`Class_Method` for a free function standing for a member). Never accurate:
  - generic placeholder classes or methods (`T`, `Slot`, `Sub`, `Owner`, `M` ...);
  - address-only names, when a behaviour name can be proven;
  - a name that belongs to a different function.
- **Consistent** means one retail target has one stand-in spelling across every row that binds it. The symbol index's MULTINAME
  checks this.
- **verify_and_land prints a non-blocking `WARN STANDIN_LEAF`** only for an inaccurate stand-in, with its reason
  (`tools/decomp_pipeline/standin_leaf.py`).

## Owner decision, 2026-11-05: asm rule set (confirmed with the owner; supersedes the 2026-10-24 in-row allowance)
**Canonical text: `docs/pipeline/ASM_RULES.md`.** This section is its summary. The 2026-11-01 `__forceinline` rule for Lionhead header helpers is about retail's inlining, not asm, and is unchanged.
1. **Plain C++ first, always.** Try every C++ spelling (statement order, temporaries, types, inline or out-of-line callees,
   flags the TU already uses) before anything else.
2. **Anything beyond plain C++ is allowed only where the original code used asm.** The owner put it as: "the asm rule set past
   plain c++ rule should only be needed if the original code used asm."
   - The evidence is retail bytes that no VC7.1 C++ spelling emits: an instruction or sequence the compiler never generates. Cite
     its retail address and instruction.
   - A register choice, scheduling, frame-slot or other compiler residue never qualifies. A row whose only gap is a residue stays
     parked until a C++ shape matches.
3. **Where step 2 applies, in this order:**
   1. a compiler intrinsic, if one emits the instruction (genuine);
   2. an isolated, macro-wrapped `__asm` in a shared header, with a `FABLE_PORTABLE` plain-C++ twin, a `// Retail-asm-helper:`
      and `// Retail-asm:` evidence block, and a dual-path test (`tools/decomp_pipeline/portable_twins_check.py`);
   3. a `__forceinline` helper, only if necessary: for example, VC7.1 never auto-inlines a function that contains asm, so a
      wrapper that retail expanded must be forced. It lives in the helper header's retail branch, so the FABLE_PORTABLE build
      never sees it.
4. **Each site keeps a table** of the C++ and intrinsic attempts made before the helper.
5. **No `__asm`, `naked`, `_emit` or `volatile` in any row source or test.** A row reaches asm only through a shared helper
   header, and grades `retail_asm`.
6. **Existing code:**
   - The 99 landed `retail_asm` rows that carry their `__asm` in the row source move it into shared helpers, with identical bytes.
   - The 14 `naked_asm` / `emit_bake` oracle bakes go through steps 1-3. Those that match land; the rest stay parked answer keys.
   - The 160 tests that contain asm are rewritten as plain C++ calls.
- **Agent briefs** (owner, 2026-11-05): every delegated agent is briefed as an expert in reverse engineering and decompiling retail x86 game code into clean, portable C++ (chunk_pool/BRIEF.md opening).
- **Never park on "register colouring", "slot order" or "scheduling"** (owner, 2026-11-09: "find any means possible to get them to
  match bytes, behavior, without compromising portability"). VC7.1 is deterministic: measure the first wrong decision in c2 and
  turn it into an inequality. Prove the lever with a throwaway diagnostic build, then search source shapes for the natural spelling
  with a cheap fitness. Read docs/pipeline/MATCHING_PLAYBOOK.md before parking any row. It lists the measured c2 rules (regime-1
  priorities, enregistered globals, the frame packer, inline frequency, cross-jump edge order, x87 / scheduler order) and the
  measured dead ends. A park needs the measured reason for each residue, not a guess.
- **Made-up names (owner, 2026-11-10):** "you can use a made up name only if you cant find original name anywhere, are consistent in the names usage, and the name is as accurate as you can make it and makes sense". Search every name source first (Ego_r / FableWin / Ego_d name sets, Fable.exe strings, refs/fse_api_manifest.json, EgoCore, the sibling repos); then one descriptive name per address used everywhere, saying what the body does (not `VirtualNN_<addr>`, not `*_Unproven`), marked "descriptive" in NOTES.md.
- **Best-guess names (owner, 2026-11-25):** "for anything where proving a name is impossible, as long as you try to make it as close to what you believe retail would have named the function based on what it does, it should be fine". Search first, as above. When two sources cannot be found, land the best-evidence name instead of holding the row: a one-source name (one PDB name set, a GameCODA SDK `.lib` name, the retail-layout T predictor, a caller binding), else a name in retail's own style for that class and module (its PDB neighbours' prefixes, verbs and Hungarian). Rules: never replace a name two sources prove; one address = one name everywhere; no placeholders (`VirtualNN_`, `Unproven`, `sub_`); add one line per address to `rebuild/oracles/descriptive_names.tsv` (address, symbol, basis = one-source:<which> / style, note) so later evidence can correct it. The tracker counts these as `agree_descriptive`, apart from proven. This relaxes R-NF428-1 and R-NF430-1: a held row whose only gap was the second source may now land on its best name.
- **One PDB (owner, 2026-11-30):** "One pdb, use the name but note that it is one".
  - A name in one PDB name set (Ego_r, FableWin or Ego_d) is used and counts as `agree_pdb`. It takes no `descriptive_names.tsv`
    line.
  - The tracker notes it: each agree_pdb record carries `pdb_sets`, and
    `rebuild/candidates/manual/naming/status/ONE_PDB.tsv` lists every one-set address, with whether another landed row witnesses a
    binding.
  - This replaces "one PDB name set" in the best-guess rule's one-source list above. GameCODA SDK names, layout predictors,
    caller bindings and style guesses still take a descriptive line.
  - The 23 lines that only recorded "in one PDB set" were removed on 2026-11-30. Lines that record an identity caveat stay: a
    per-TU `?A0x` hash, an anonymous namespace, or a split row.
- **Ego_d is a PDB name set (owner, 2026-11-25, research A2):** `ghidra_out/egod_carved_names.tsv` (Ego_d.pdb names carved from the PDB) counts as the third PDB name set beside Ego_r and FableWin, in `naming_status.py` and `descriptive_check.py`. Only lines llvm-undname demangles (column 3 = `1`), and never `@std@@` / `@stdext@@` names: Ego_d is a VC10 Dinkumware debug build, so its STL spellings are not retail's STLport. An Ego_d name is a PDB name for "two sources" and for the registry (a guess an Ego_d name contradicts is corrected).

## Library code and naming (owner, 2026-11-12)
- Bytes the build takes DIRECTLY from a library (grade `toolchain_library`: VS 2003 CRT objects, import thunks, a vendor's assembled `.asm`) get no naming work.
- Library code this project reconstructed by hand (vendor rows written as C++) gets a LIGHT renaming only: readable descriptive names so the code can be followed, marked as made-up in NOTES. Do not spend naming agents hunting exact names for it.
- Engine rows keep the full rule above: exact PDB spelling, two sources.

## Naming is paused (owner, 2026-11-12)
- Placeholder-family naming waits until byte matching is done. Do not launch naming agents for `sub_<addr>`, `_unattributed::`, `CUnproven*`, `vfunc_N` or address-suffixed names.
- The name-fix queue stays: every landing still records landed names it proves wrong (NAME_FIXES_QUEUE.tsv). Clear the queue in one short pass at about 30 entries, or at once for a binding conflict (one symbol bound to two addresses).
- Author agents still spell every name in a NEW row right the first time (the rule above); pausing naming does not relax that.
- Run two author agents instead of one author plus one naming agent.

## Inferred statements (owner, 2026-11-12)
- When the retail bytes prove a source construct existed but not its exact wording, an inferred statement may land if the row then behaves exactly as retail (the bytes match and the statement cannot change the result).
- Mark it in the source header (`// Inferred:` + the retail bytes that require it + what was ruled out) and in the batch README. Prefer a wording a programmer could plausibly have written (e.g. a test whose arm was compiled out).

## 2026-11-19 owner: include order is an accepted lever
"header includes can be order sensitive, so if you find a row with an issue that seems similar, then try header order variants."
c2 numbers candidate records partly by c1 symbol ordinal, so the order of a row's #includes can decide a register / reload /
scheduling tie (0x00680050, landed 2026-11-19). On a tie that survives every statement-level variant, permute the row's includes
(real shared headers only; adding an include the TU plausibly had is fine; no new declarations). A row matched this way carries an
`// Include-order:` note: the order, the measured mechanism, and that it is fragile to shared-header changes (recheck after them).

## 2026-11-19 owner: grouping brackets are an accepted lever
"it seems like a lot of stuff needs brackets so we should allow them."
Brackets that emit no code (c1 PAREN tuples, opcode 0x269) move VC7.1's 81-tuple scheduling-region cuts and list-scheduler order; today
they closed 0x00F361D0, 0x0047ED76, 0x0047D296, 0x0047DD9D, 0x00853670, 0x008539C0 and 0x007BBB3B, and they are reproduced across six
same-TU CTCInGameMenu rows. They change neither behaviour nor portability, so a bracket is now an accepted spelling, like include order:
- Allowed in the row source and in shared helper text (a helper bracket goes under a NEW nested opt-in; regrade every landed user of
  that helper). Prefer the placement a programmer would write -- grouping a sub-expression (`(w * 0.5f) - x`, `(a + b) + c`), a
  bracketed return or argument -- over pure redundant wraps (`((f()))`); when several placements match, take the most natural one or the
  one with a same-TU precedent. A redundant wrap is acceptable only when no natural placement matches.
- Mark it with one `// Bracket:` line: which bracket is byte-required, the retail address it fixes, and (if measured) which other
  placements match or fail. No `// Inferred:` note and no owner review is needed for a bracket alone.
- It does NOT cover other unsourced constructs (extra locals, references, by-value parameters, dead code): those stay `// Inferred:`.

## 2026-11-19 advisor decision (owner delegated): Inferred scope / lifetime constructs need no review flag
When retail's frame size, stack-slot sharing or code size fixes a construct's scope or lifetime (an inner `{ }` block, a named local in an
inner block where a temporary or a function-scope local gives the wrong frame) and only the wording is unsourced, the row carries its
`// Inferred:` note (with the measurements) and lands without an owner-review flag. Fitted tie-breakers that the bytes do not otherwise require
(an extra reference local, a by-value operand, a dead test) remain `// Inferred:` with the evidence and are reported in the batch README.

## 2026-11-19 owner: rows byte-identical to the GameCODA SDK library may take the library grade, if portability is kept
Owner, verbatim: "if it does not interfere with portability, it should be fine" (asked whether rows byte-identical to prebuilt GameCODA CODAApi.lib
functions may be graded as library code like the CRT rows). Shape: advisor decision (owner delegated).
- **Author first.** Write the row as plain C++ on the shared audio headers from the CODAApiDbg.lib CodeView, the recipe that closed 0x00C54C10. If it
  matches, it lands as ordinary C++. Library grade is only for a row that still differs after a bounded effort, with no 100-grade chase.
- **Library grade = proof + portable twin.** CRT stubs are portable because every target has a CRT; CODAApi.lib is binary-only Win32 x86, so a bare
  body-less stub would break the portable build. A library-graded GameCODA row therefore needs all three of:
  - a `// Toolchain-library:` proof that libsig `lib_verify.py` reproduces, with every resolvable relocation agreeing, not "relocations masked", and the
    member's `@comp.id` checked against the Rich header;
  - a plain-C++ twin under `FABLE_PORTABLE` with the same semantics;
  - a dual-path test, as in ASM_RULES.
  Until all three exist the row stays held.
- **Wording:** "byte-identical to GameCODA 2.10 <lib> member <obj> <symbol>", never "linked from". Retail linked a different SDK build (member offsets
  and channel counts differ in places).
- **Scope:** CAGE / Toolkit ship source, so hits there follow the vendor_libs.tsv rule (compile the unmodified vendor source), not this one. Landed C++
  hits stay C++.

## 2026-11-19 advisor decision (owner delegated): `__assume(0)` as an unreachable-end marker
The owner's acctC rule (WF_RULES.md line 117) rules out `__assume` as a spelling of a release ASSERT. That stands.

A separate, narrow use is accepted: `__assume(0)` as an `_MSC_VER`-guarded unreachable marker, the same form the shared CPersistContext.h switch
defaults use. All of these are required:
- retail lacks the guarding test at cited addresses;
- a second release build (Ego_r VC10) drops the same test;
- the plain fall-off-end spelling was graded and differs.

Rules for the source:
- Write `#ifdef _MSC_VER __assume(0); #elif defined(__GNUC__) __builtin_unreachable(); #endif` so the portable build has a terminator.
- Mark it with an `// Inferred:` line.
- Never use it for its side effects (GOTCHAS: it changes float parameter forwarding and scratch rotation).

First case: 0x005DC340 CAnimationSet::GetAnim (hand4f b2).

## 2026-11-20 advisor decision (owner delegated): explicit-instantiation scaffolding for private members

The nf86 / nf88 pick-any scaffolding (GOTCHAS) names the COMDAT member from an anonymous-namespace helper. When that member is private and
the derived-class helper cannot name it, a row may instead name it as the template argument of an explicit instantiation in an anonymous
namespace (`template class CIsEqualReference<&CNavigatorAStar::IsEqual>;`; access is not checked there, C++03 14.7.2/8):

- Only for a private member the derived-class helper cannot name; otherwise use the nf86 / nf88 form.
- Mark it `// Fidelity: scaffolding, not retail`. Check with objdump that the helper symbol is in the per-TU `?A0x...` namespace.
- Never widen the member's access in a header opt-in (it changes the leaf, `ABE` -> `QBE`), and never add a `friend` to a shared header.

First case: 0x00A1A170 CNavigatorAStar::IsEqual (landing nf150).

## 2026-11-20 advisor decision (owner delegated): a static's initializer / atexit-destructor pair may land with its known LNK2005
- A static's dynamic initializer and atexit destructor are emitted only by a TU that defines the static. When the two are separate
  rows, each row must define the static, so linked together they give LNK2005 on it. No row-level respelling removes it.
- Such a pair may land when all of these hold: it is the initializer and the atexit destructor of one static; both rows are in the
  same landing; no other landed object defines the symbol. Record it as DEBT in NAME_FIXES_QUEUE.
- The fix is the TU-emitter rule (queued at the nf159 landing): one TU emits the initializer, the destructor and the static.
- This is not the 0x00DCF6E0 case (nf163). There a row-level fix existed (make the owner's copy pick-any), so the row was held.

Cases: 0x0121F0E0 / 0x01229BE0 CTCAIScratchpad::ActiveGossipCategories (nf89; clashes at HEAD), 0x0121E030 / 0x01229280
CCreatureActionBase::RegisteredActionEvents (nf164).

## 2026-11-20 advisor decision (owner delegated): `engine/_quarantine/<Class>.h` is not a shared header for the local-model rule
- gen_class_headers.py writes a class to `_quarantine/` when donor and retail disagree on its layout (a GetSizeofClass size
  conflict, or more conflicting files than agreeing ones). Such headers are kept off the rewriter path.
- The verifier's shared-header test (verify_and_land.shared_header_redefinitions, the SHARED_HEADER_AVAILABLE warning) does not
  flag a local model of a quarantined class. Landed 0x0096CD70 models CAIStateGroup_EatAtTable locally with no warning.
  So for the rule a quarantined class is header-less: a row may model it locally, in the landed sibling's shape (q11715).
- A quarantine header may still take declaration-only opt-ins for callers (nf160, CEngineLandscapeMap). It never models
  `this`, a base or a by-value member of a landed row.
- Take any spelling that passes such a class as an argument from the PDB symbol, not from the header: the 2026-10-26
  class-key pass left most CAIStateGroup_* / CCombatSequence* keys unproven.
- The end state is each such header's promotion to `engine/` (queued). Until then, the generator's hand-edit guard covers only
  `engine/` (RETAIL_MARK). A regeneration would overwrite a hand opt-in in `_quarantine/` (queued as a tools item).

## 2026-11-20 advisor decision (owner delegated): pick-any copies of functions that have their own landed row
- A row's object may define a pick-any (COMDAT) copy of a function that has its own landed row only if that copy grades MATCH or
  RELOCATION_MATCH against the owner's address (or is byte-identical to the owner row's body, relocations aside: see the 2026-11-20
  relocation-target addition below). A NEW copy with a
  different body is held, or made declaration-only through a header opt-in (the `FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY` pattern).
  Copies already present at HEAD are debt, queued, not licence for more (NF176 0x0051BCD0, NF173 q6927 / 0x007502D0, NF178 `_M_erase`).
- Stand-in DATA COMDATs (a row-local stand-in vtable) follow the HEAD-counterpart rule: if the stand-in already differed from another
  landed row's copy at HEAD, a further change lands and the port onto the shared header is queued (nf176 0x00502170).
- Landings check it: every symbol a changed row newly defines that the binding table maps to another address is compared with its owner
  (`symdiff.txt` TABLE: lines; `$S/tools/cmpbody.py`).
- Ownership comes from the address, not from a table line (advisor, nf181). A binding-table line made by another row's stand-in
  binder is a split to queue, not proof that the address owns the symbol. Before holding on a DIFF, check two things. First, what does
  the changed row itself bind at that address (gate pairs)? Second, what does the address's body say (the vtable it stores, the row's
  Leaf)? If the row binds the owner's own Leaf there, and the address's body is another function, the new copy has no owner: it lands,
  and the wrong table lines and labels are queued (nf181 0x00485CF1 / 0x00485420 against 0x00993B10 = ~CDataStream and 0x009BBBF0 =
  CheckUnknownSymbols). A row that binds the copied symbol itself at a retail site, with different bytes, is held.
- Copies with no table line (a self leaf of an unreferenced owner) are compared by hand against the owner's object (nf181 0x009568E0
  against 0x009566C0).

## 2026-11-20 advisor decision (owner delegated): size-pragma scaffolding for pick-any copies; STLport spellings for STL instances
- A shared-header opt-in may wrap an inline definition in `#pragma optimize(...)` (marked `Fidelity: scaffolding, not retail`) only
  to give a pick-any COMDAT the owner's body. All three conditions must hold:
  - the row's own body grades the same with the macro removed, and only that one COMDAT changes;
  - the owner row sets the same pragmas itself (cite it in the opt-in comment);
  - the comment says the block ends with `optimize("", on)` (VC7.1 has no push / pop for optimize), so a row using it must not
    carry a row-head optimize pragma before its include of the header. A row-head pragma placed after that include is untouched by
    the reset and is allowed (advisor decision, owner delegated, landing nf189: 0x005D66BA includes fable_map.h, then sets
    `optimize("y", off)` / `("s", on)` as its owner TU did).
  The owner's strong out-of-line copy then gives one LNK2005 with identical bytes; queue the owner's port onto the header (nf184:
  FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY vs 0x0042AAB3, FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY vs 0x005B33F4).
- STL template instances: the PDB name sets (egor / fablewin / egod) hold no STL instance names, so the attested spelling is the one the
  repo's STLport headers produce (descriptive-by-library). A count-neutral move of a caller from a fake stand-in (e.g. `set<>::insert_unique`)
  onto that header spelling lands when the self row's body is that STLport function; queue the self row and the other binders to
  converge (nf184 0x009A7D40 -> 0x009AAEB0).

## 2026-11-20 advisor decision (owner delegated): per-TU anonymous-namespace hashes are one spelling
- VC7.1 names an anonymous namespace `?A0x<hash>` from the compile path, so each row (its own TU) emits its own hash for one retail
  anonymous-namespace name, and no row text can reproduce retail's. Count spellings with `\?A0x[0-9a-f]{8}` stripped: the name is the
  identifier plus its type code plus "anonymous namespace" (nf192: the streaming-font glyph-cache statics 0x013BDA24..0x013BDA40,
  Ego_d PUB32 `?A0xfe46a155`; same ruling for q11864 GFontTextureCache 0x013C5A80).
- After the strip, each address must still have exactly one spelling, type code included. A leftover stand-in or a different type
  code is a split as usual.
- Leaf lines, queue lines, NAME_FIXES and READMEs write the PDB spelling with the PDB's hash (as 0x009A3640's Leaf does);
  RENAMES may write `?A0x<tu>`. A hash found in no PDB came from a rebuild object: correct it to the PDB's.
  (2026-12-25, A) Where Fable.exe's own RTTI has the hash of the namespace, that one is retail's and goes before the PDBs' (GOTCHAS,
  landing nf252): Kraken actions `?A0x29922355`, Summoner actions `?A0xe09fd86b`, Screamer `?A0x6cb5dcbb`, hero dummy `?A0x13af75c9`,
  CShaderStats `?A0x2365ad56`. It holds for Leaf, table, catalog and label lines alike. No RTTI hash: the PDBs' one.
- Until gate.py / tablecheck strip the hash (queued), judge GREW / CREATED lines at such addresses by the normalised count.

## 2026-11-20 advisor decision (owner delegated): "relocations aside" means relocation values, not relocation targets
- A pick-any copy matches its owner only if its bytes match AND each relocation binds the same symbol as the owner's. Only the
  relocation values (the bytes the linker fills in) may differ. If one relocation points at another symbol, that is a different copy:
  if the linker keeps it, the image differs. Example: an equal-bytes copy that binds a `""` literal where the owner binds
  `?NullChar@CCharString@@1DB`. Hold such a row, or make that function declaration-only through an opt-in (nf201 0x008E9850, held).
  `cmpbody.py` reports both, as `bytes equal` and `relocs equal`; both must be True.
- (nf205 amendment) "Same symbol" means the same retail address: a relocation that names the owner's stand-in spelling for the same
  retail address (both symbols external, both bound at that address in reloc_bindings.tsv) is not a different target, so the copy
  matches and the stand-in is queued for respelling (0x008E9850's GetCRC copy: ?NullChar@CCharString@@1DB against 0x00404310's
  ?g_EmptyString@@3QBDB, both 0x0129AAF4). A symbol defined inside the row's own object (a string literal COMDAT) is always a different target.
  (nf212 refinement, advisor decision, owner delegated) The exception is a pick-any COMDAT defined in the object under the exact
  spelling the owner's own copy names: the linker keeps one body for that name, so the call resolves to the same function. All three
  must hold: (1) the owner's copy names the same symbol (objdump -dr on the owner object); (2) the in-object symbol is a pick-any COMDAT
  (no LNK2005 on it in the landing link); (3) it is itself equal to its own owner (pickany_check OK). 0x00A2ED10 / 0x004B4A10:
  push_back reaches the in-object IAE `_M_insert_overflow`, which equals 0x00433530 (316 = 316), and owner 0x0044BFF0's push_back names
  the same symbol. A different spelling (the 0x006EAC50 hold at nf210) or a strong definition is still a different target.
- (nf203) A function copy that the HEAD object already defined, and that already differed from its owner, may change body in a port and
  stays debt (the function-copy counterpart of the nf176 data-COMDAT rule). A row is held only for a newly defined copy, or for a copy
  that matched at HEAD and stops matching (0x00993B20's ??_GCDataStream / ??_GCDataInputStream: 34 v 36 at HEAD, 28 v 36 after).

## 2026-11-21 advisor decision (owner delegated, landing p25): pick-any checks for new rows; size-pragma condition 2
- A NEW row has no "before" object, so its pick-any check compares every function COMDAT its object exports that the binding table
  maps to another address with Fable.exe at that address (relocation fields zeroed on both sides; full symbol names, never
  truncated). An owner-object comparison that reports MISSING (the owner names another spelling) does not count as checked.
- Every differing copy gets the two checks from the 2026-11-20 rule: does the row's own leaf relocate to the symbol, and did HEAD
  already bind that symbol there? Leaf-bound, newly bound and different: the row is held (p25: 0x0078FD60 / 0x00795300 on
  GetAllThingsInRoughArea, map::operator[], vector::push_back). Not leaf-bound and bound at HEAD: debt, queued. Not leaf-bound and
  the table line is a folded alias of another function: lands, with the split queued (p25: 0x00B0DC20's 5-byte
  ~CIntelligentPointer<CParticleEmitter> thunk against ~CBaseIntelligentPointer 0x00A01C10).
- Size-pragma scaffolding, condition 2 ("the owner row sets the same pragmas itself"): it is met when the pragma restores the owner
  row's command-line mode (e.g. `optimize("t", on)` in a `/Os` row, for an owner built with the default /O2 /Oy /W3). Cite the owner's
  catalog flags in the opt-in comment. Conditions 1 and 3 stay as written. (p25 0x0064FDB4 Clear: the device worked, but HasTC and
  LowerBound still differed, so the row was held after its one bounded attempt and the header change did not land.)

## Coordinator note, 2026-11-22: the authoring checklist from Codex pass 28
Before declaring a long row stuck or parking it, run the 20-item checklist in `docs/pipeline/CODEX_P28_LESSONS.md` ("Authoring checklist"):
regrade the draft on today's headers, finish every block, prove the mangled Leaf, copy the TU flags, no local types, every debug-record local in
its scope, callee signatures and the wrappers the source called, branch order as written, the NScript generator form, callee-body visibility
toggles, cleanup / termination targets, expression shape last, a behaviour test with distinct arguments. Park only after at least five genuinely
different logged source shapes that do not shrink the residue. Item 19 (donor debug-build code) is not available on the lane yet.

## 2026-11-24 owner decision: a build mode that compiles rows in retail's object grouping and order
Owner (2026-11-24), on Account B's finding that some residues come from compile order inside one retail object: "2 sounds promising" --
option 2 of three (1: accept a per-row workaround device; 2: add a build mode that compiles rows in retail's object grouping and order;
3: leave the rows open). Evidence (B24A5, 0x00E93EB0 CV_HauntedHouseScript::Main): a gdb hook on c2 shows retail compiled Main BEFORE
`TRetVoid::Return` and `vector<CScriptThing>::operator[]` and every other callee before Main, which reproduces retail's two odd calls exactly
(budget 34701 accepted / 35072 rejected at the 35000 limit); Ego_r puts every quest script in one object, register_scripts.obj. A one-row TU
always compiles callees first, so no row spelling can express that order. Affected so far: 0x00E93EB0, 0x00E20600; likely the late-function
inline residues of other quest scripts and the TesselateEdge twins (0x00BE4660 / 0x00BE4FE0, one object with 0x00BE3970).
Consequence: rows whose residue is proven to be compile order are NOT to be fixed with row devices (option 1 is not chosen); they wait for the
build mode. Design and ownership are agreed in docs/journal/2026-11/COORDINATION_LOG.md.
**Safeguards (owner, 2026-11-24: "ensure that this doesnt cause any issues with byte matching accuracy and code behavior matching retail code
behavior").** Object mode is allowed only behind these gates; each is a hard rule, not a guideline.
- **What is measured and what is not.** Measured: with a gdb hook forcing two callees down c2's budget path (plus an unexplained +250
  caller-growth bump), 0x00E93EB0's late calls come out as retail's (that object still graded DIFFER 5333v5321). NOT shown: that putting rows in
  one TU makes stock c2 compile them in that order -- B24A4 measured that c2 compiles callees first whatever the definition order, and a large
  TU changed nothing. So the approval is for a mode whose working form is still unproven.
- **Gate 0 (blocks everything else; scratch only, touches no landed row):** stock cl 13.10.3077, real landed sources, no hook, no patched
  c2, no bump: 0x00E93EB0 must show both odd calls and the `~vector` call. Tracing to observe is allowed; anything that forces a decision is
  an oracle, not a build. If Gate 0 fails, report that the approved option has no working form yet; never substitute a forcing device.
- **Same comparison:** same oracle, same relocation masking, same grader core as the per-row path. Object mode changes what is compiled,
  never how it is compared. Object-mode rows get their own grade label; the default per-row build and its grades are unchanged.
- **Order from evidence, fixed per object:** one order per retail object, taken from evidence (retail address order / Ego_r module order),
  checked on a small control object the lane links itself to confirm that address order reflects emission order; fixed before any grading and
  never tuned per row.
- **One flag set and one header configuration per object:** rows carry their own flags and `FABLE_RETAIL_*` defines, and with include guards
  the first row's defines would silently win: any conflict is an ERROR, not a merge. Pragma and macro state (`inline_depth`, `optimize`, the
  VC6 for-scope macro) must not leak across row boundaries. (Note: landed /d2inlS15 rows and the stock-flag 0x00D0A830 come from the same
  retail object, so one of those flag sets is a fitted device; object mode has to settle that, not paper over it.)
- **Mates:** only landed, verified sources; no stand-in or invented bodies. The mate set of every object-mode row is recorded; any later
  landing into that object rechecks all of its object-mode rows.
- **Regression control:** every landed row of the object is regraded in object mode; each one that changes is reported as a finding, never
  patched to fit. **Negative control:** a deliberately wrong body and a permuted order must grade DIFFER.
- **Bindings and pick-any** are checked in object mode too: with more declarations visible a relocation-masked match could hide a different
  callee; every COMDAT copy in the object is compared with retail.
- **Behaviour:** a row's source is byte-identical in both modes and still compiles alone, so the portable (`FABLE_PORTABLE`) build and the
  behaviour tests are unchanged. `vt.py` compiles test fixtures standalone, so the tests do not exercise the grouped build: behaviour equality
  in object mode rests on the byte match plus the binding check, and is stated that way.

## 2026-11-24 advisor decision (owner delegated): a new row whose leaf calls a NEQ copy identical to one already landed
Amends the 2026-11-20 entry ("Copies already present at HEAD are debt, queued, not licence for more") and the 2026-11-21 entry
("leaf-bound, newly bound and different: the row is held") for one case. A hold exists to make the author take the fix. When the only
copy-EQ texts move the row's own leaf and the cause sits in many landed sources, the hold never ends and buys nothing: the row's copy
is the one the linker can already pick. The row lands as debt only when ALL of these hold:
1. **Same copy already landed.** The NEQ copy equals a landed row's HEAD copy at object level: bytes, relocation symbols and COMDAT
   selection (compare the two objects; "same form" is not enough). This one blocks the landing.
2. **No fix on record.** Measured probes show every copy-EQ text changes the row's leaf, and that record is committed (an agent hand-back).
3. **Nothing else.** Every other leaf-called copy is EQ under both checkers (`pickany_vs_retail.py`, `pk_all.py`) on the lander's object.
4. **Booked.** The row carries a `// Pick-any:` note, and the copy's T3 line lists it as an emitter.
Where a fix exists the row still holds and takes it (0x00839940 waits for NF341's GetDef<CMaterialDef> repair). The section 6 reason
(NAMING_AND_HEADERS: the linker can pick your copy and break the other function) does not apply: the copy is identical to one already
in the link. First use: 0x00ED8680 CTB_Bard::Main (~CScriptGameResourceObjectMovieBase 0x006E7B80, identical to landed 0x00D62480's copy;
NF343 group 2: both copy-EQ texts move the leaf 3636 v 3652; batches/2026-11-24_landing_acctB_b24d).

## 2026-11-25 advisor decision (owner delegated), landing nf398: size-pragma scaffolding, a narrow extension
- Condition 1 ("only that one COMDAT changes"): a compiler-generated function that is instantiated inside the wrapped definition may
  change along with it, as long as its new copy is EQ at its bound retail address. Example: the `??_G?$pair` that the wrapped
  `_Destroy` calls became the 31-byte body of 0x004DBE39, where the plain /O2 copy is 33 bytes.
- Condition 2 ("the owner row sets the same pragmas itself"): when the wrapped function's own retail home has no row, the condition is
  met by two things together. First, a unique tier-2 home for the copy (here 0x004DD6F3, which has no E8/E9 references). Second, an
  owner row for its callee that sets the pragma in its source, not through CompilerFlags (here 0x004DBE39 and 0x004DFB8F, both
  `#pragma optimize("s",on)`). A later row at the home address makes the condition literal.
- Each opt-in in a block is checked on its own with the others in place. For example, 0x00813460 without
  FABLE_RETAIL_STLP_GROUP_MEMBER_TREE_CLEAR_SIZE_OWNER changes only `clear`, from 41 to 51 bytes, and its leaf stays RELOCATION_MATCH.
  Condition 3 is unchanged.

## 2026-11-25 advisor decision (owner delegated), NF409 R-NF409-2: row-end optimize reset as scaffolding
This narrowly extends the p25 clause, which allows a pragma that restores the owner's command-line mode. A row may end with `#pragma optimize("", on)`, marked `Fidelity: scaffolding, not retail`, when all of the following hold:
- It changes only end-of-TU template instances. VC7.1 takes their optimize mode at the end of the TU.
- It never changes the leaf, or anything spelled out in the row text.
- Every COMDAT it changes is EQ at its bound retail address, or tier 1.

The row comment cites the measurement and the flags:
- a comdat_cmp of the row with and without the pragma, showing that only the template chain changes;
- that the row has no CompilerFlags override;
- that the tier-1 definers carry no size pragma.

The narrower reset `#pragma optimize("y", on)` (after the row's own `optimize("y", off)`) is the same device under the same conditions and
the same mark (coordinator, 2026-12-23, asked by account B; 0x0065FBA4 and 0x0066EAB7: with and without it only template instances differ).

Example: 0x00656EAD's pick-any `~vector<CEnginePrimitiveHandle>` becomes EQ at 0x00440C40, while the row's own size-mode `??_G` is unchanged.

Extension (2026-11-26, advisor decision (owner delegated), NF476 r476a): a changed COMDAT with no retail address of its own
(NOADDR) also passes clause 3 when no relocation in the row's object reaches it and its bytes are identical to every other
landed row's copy of it. Measure that by compiling every landed emitter. Example: 0x00902045's reset changes the
`CIntelligentPointer<const CThingPlayerCreature>` `??4` (29 -> 26 bytes) and `SetPointer` (9 -> 5 bytes). With the reset
both are identical to the copies in 0x00688D40, 0x00691D20 and 0x006A9180, `??_G` is identical to the landed row 0x0048A4D0,
and `??0` is EQ at 0x006892A0.

Reading (2026-12-23, Account A, on B's question for 0x007BD2D1; no new exception): "tier 1" in clause 3 is GOTCHAS R10: byte and relocation
identical to the same-named COMDAT of a landed row whose copy comes from the shared header and which carries no size pragma. One such
row is enough. The r476a wording ("every other landed row") is for a NOADDR copy that is not tier 1. For a type with too many landed
emitters to compile (about 1,000 for CDefPointer<const CDefClassBase>), the row comment names the tier-1 rows, says that no relocation in
the row's object reaches the changed copies, and names the landed emitters found with other bytes. A changed copy that code uses must be EQ
at its home. The leaf must stay equal, as before.

## Typed-in retail addresses (baked grades, 2026-11-25)

Never write a retail address as an integer in row code. This covers:
- casting a string VA to a pointer, or passing it as an `int`;
- `self->vtbl = (void*)0x01230BA0;`;
- a global, IAT slot or function address typed as a hex number;
- a catch funclet returning its resume address as a constant.

The bytes match, but the address has no relocation, so the code is not reconstructed. These rows grade apart from genuine:
- `baked_string` is detected by `crawl/purity.py baked_string_addresses` and `crawl/baked_symbols.py`.
- `baked_address` (advisor decision, owner delegated) is detected by `purity.baked_data_addresses`, keyed on `rebuild/oracles/data_vas.tsv`.

What to write instead:
- a string: the literal;
- a vftable store: the class, whose inlined ctor/dtor stores its `??_7`;
- a global or function: its bound symbol.

Audit: `rebuild/candidates/manual/audits/2026-11-25_baked_address/`.

## 2026-11-27 advisor decision (owner delegated), AUTH30: in-class script Main, Alloc, and strong duplicate definitions
Asked by the owner (2026-11-27: "have the advisor decide ruling for the two. and what to do about the 14 duplicate definitions").
Evidence: `rebuild/candidates/manual/pending/2026-11-27_nf479_handback/` and the AUTH30 hand-back (pair 0x00D05A60 / 0x00D06130,
CAssassin2/3::Main in CQ_BanditCampBossBattleScript).

**R1, in-class `Main`.** Granted as retail text, through the shared header only. Ego_d places both Main bodies in
`q_banditcampbossbattle.hpp` (lines 997 and 1053), and FableWin marks Main, Alloc, the ctor, GetParentScript and Init inline while
register_scripts.cpp's own functions are not (the control). So the body goes in the class, in `engine/CQ_BanditCampBossBattleScript.h`,
behind an add-only opt-in, marked `// Inferred:` with that evidence. A row-local `inline` keyword is declined. Before landing:
- grade the neighbour 0x00D04AE0 on the same route without `/d2inlS15`, as the control;
- drop `inline_depth(2)` and the counted-pointer specialisations from the draft, then regrade.

**R2, `Alloc` and the ctor.** Use the nf88 form: Alloc and the ctor go in the same opt-in, and a helper takes Alloc's address. That needs
the landed Alloc rows 0x00D05910 and 0x00D05FE0 ported onto the header (check their locks; GOTCHAS nf135 / nf140). Fallback, only if an
Alloc row is held or its port DIFFERs: the constructing helper, recorded here. If Main matches only under the constructing helper, the
pair waits for object mode (owner, 2026-11-24).

**The 46-byte movie `??_G`.** Accepted as debt with a `// Pick-any:` note: it is identical to the copies already landed in 0x00EA2720 and
0x00E50FD0 (2026-11-24 entry above). 0x00D06130's pick-any "2/4 EQ" is not covered by this and still blocks until explained.

**Inline leaf rows, tree-wide.** Apply the FableWin inline-flag test to each landed row whose leaf is an inline member (22 found by the
2026-11-27 scan). A flagged row moves to the header route in a `fix:` batch. An unflagged row is regraded without `inline`; a DIFFER
backs the row out.

**R3, strong duplicate definitions.** A row object that defines, strongly, a function another landed row owns is an LNK2005 waiting for
object mode. The p29 scan found 14 such definitions in 10 rows; a 2026-11-27 source scan finds 1,301 candidates in 1,046 rows (a regex
approximation, not a count).
1. **Recount** by binding-table target address, from the objects, against a pre-p29 baseline, so the p29 share is known.
2. **Non-same-TU copies** (rule 7 of the Codex brief never covered them): the two CCharString members in 0x005ACEDA, IsHeroCriminal in
   0x007B3120, `~CScriptThing` in 0x00E50910. Replace each with the header declaration and regrade; if the leaf changes, the row reopens.
3. **Same-class siblings** (the other 10): check the copy equals retail at the owner's address, then regrade with the declaration only.
   Unchanged: a `fix:` batch (the test needs its own definition of the callee to link). Changed: an Option S unit with the owner, else
   booked as debt.
4. **Codex:** the pass 30 brief takes a rule 7 amendment now (`pending/2026-11-27_codex_pass30/RULE7_AMENDMENT.md`).

**Codex pass 30 claimed approvals (2026-11-28, advisor decision, owner delegated).** A claimed owner approval in a hand-back is
checked, not trusted: each row is graded, and portability findings that reproduce at HEAD (inherited header asserts, `_stricmp`)
do not block. Landed: 0x004014A0 (scaffolding comment), 0x005D9B90, 0x005933C8, the 3 particle units. Held: 0x00CBFB7D (DIFFER).

## 2026-12-08 owner ruling: a row-head size pragma before a header block that resets optimize, re-issued after it
Owner (2026-12-08), asked whether 0x0048E0A2 CSubtitleRenderer::DrawBox may land with its row-head `#pragma optimize("s", on)` before
engine/CEnginePrimitive2DSprite.h (whose FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_OWNER_SPEED_PASS26 block ends with `optimize("", on)`)
and the same pragma re-issued right after that include: "Accept as written". This narrows the 2026-11-20 clause ("must not carry a
row-head optimize pragma before its include of the header"): such a pragma is allowed when the row re-issues its full row-head pragma set
directly after the header, so nothing the reset cancels is lost. Say so on a `// Pragma (owner ruling 2026-12-08 ...)` line in the source.
The three conditions of the 2026-11-20 rule still hold (only the scaffolded COMDAT changes; the owner row's own pragmas; the reset comment).
First use: 0x0048E0A2 (batches/2026-12-08_landing_acctB_b12ab8).

## 2026-12-08 advisor decisions (owner delegated: "for any open questions, ask fable advisor")
**Compile-order scaffolding (PhaseOne / necklace helpers).** These are address-taking `Fidelity: scaffolding` helpers that make a one-row TU compile
a quest callee before Main, so the callee takes c2's heuristic path as retail's did (B12A run 16 traces on 0x00DDD430).
- **The rule.** The 2026-11-24 owner text ("not fixed with row devices") and R2's last sentence (a Main that matches only under the helper waits
  for object mode) already cover them.
- **New rows:** no new uses.
- **The three landed rows** (0x00D07E50, 0x00D0C410, 0x00D09010) are debt at HEAD under the 2026-11-20 pattern, not backed out.
  - Each carries a `// Debt (compile-order scaffolding ...)` line in place of its `byte-required` note (0x00D07E50 changed 2026-12-08,
    regraded RELOCATION_MATCH).
  - Object mode must strip these helpers and regrade: they perturb compile order inside a grouped register_scripts TU.
  - Backing the rows out is the owner's choice.
  - R2's Alloc-address helper (nf88 form) is not covered by this debt.

**0x00A7A0A0 CNavQuadTree::SetUpRegions: no second CNavRegion ctor text.**
- Retail ORs the region id at the three SetUpRegions expansions, while its out-of-line ctor 0x00A78680 and LoadFromFile's expansion XOR.
- A row-local `|` ctor would give one address two bodies: a strong duplicate of landed 0x00A78680 that differs from it (R3, pick-any rule).
- FableWin's `|` ctor is a later source.
- The row stays BLOCKED, as "needs evidence" (not an owner ruling, not object mode).
- The next probe is the call site: what feeds the ctor's two arguments at the three sites, against LoadFromFile's site, spelled with the landed
  `^` text.

**B12A run-18 questions (0x00E19560 R1 port), same delegation.**
1. **Self-address helper.** A helper that takes the leaf's own address is allowed. It is the nf86 / nf387 form: the self is defined in the class
   body, and an anonymous-namespace helper marked `Fidelity: scaffolding, not retail` takes its address, with the `?A0x` check. It may name
   only the leaf. The compile-order ban covers helpers that name a different function.
2. **Shared `CCountedPointer<Movie>` dtor declaration.** It does not count as a dropped device. A declaration-only specialisation forces the
   call wherever it lives, and R1's clause is about that effect. Trace the R1 form without it:
   - mixed or budget path: HELD for object mode;
   - heuristic path: a flag question.

## 2026-12-09 owner ruling: interior rows count through their parent (grade `interior_of_parent`)
Asked whether the rows that sit inside landed functions could be landed, the owner said "yes" to this treatment:
- **Which rows.** A manifest row whose address lies strictly inside a landed parent's extent is not a function start. These are jump
  targets, fallthrough points, catch blocks and SEH filter / `__finally` blocks. The parent's source matches the parent's full retail
  length, so it already reproduces these bytes.
- **How they are recorded.** Such a row gets a line in `rebuild/manifest/interior_rows.tsv` (address, parent, kind, manifest label).
  `tools/landed_metrics.py` counts it as landed through the parent, and as genuine while the parent is. It adds 0 bytes of its own.
  It keeps its manifest row and its BOUNDS_FIX `skip` line, and it leaves UNMATCHED_ROWS / UNMATCHED_NOW.
- **No stand-in sources.** An interior row never gets a source of its own: a fake function returning the address, or a member that
  re-emits the parent's bytes. The two earlier stand-ins, 0x009F5DE9 and 0x00A446F4 (6-byte catch tails), were retired into this grade.
- **New interior rows.** Add a line only with evidence that the row is reached from inside the parent and from nowhere else: a
  capstone sweep of the parent, plus a `.rdata` scan for catch / SEH handlers. Evidence per row is in
  `pending/2026-12-04_interior_rows/README.md`.
- **If a parent is unlanded or re-graded** non-genuine, its interior rows stop counting automatically.

## 2026-12-15 advisor decisions (owner delegated: "a byte matching clean portable c++ recreation", names "as accurate and consistent as possible")
Full text and evidence: `rebuild/candidates/manual/pending/2026-12-15_advisor_work/RULINGS.md`. Adopted:
- **The 2026-11-24 debt rule covers respells and header ports of landed rows too**, not only new rows: its reason (the linker can
  already pick that copy) does not depend on the row being new. Condition 1 is proven with `comdat_cmp` IDENTICAL against the home
  emitter's HEAD object, never by length. PK_DEBT moves into the shared gate; a link-order gate keeps the home object ahead of debt
  emitters.
- **STLport spellings stand over Dinkumware PDB helper names** (`std::transform` over Ego_r `std::_Transform` / FableWin
  `std::_Transform1`): retail links STLport 4.6.2. The Dinkumware PDB name counts as an identity witness, not a competing spelling.
- **Never-recorded spellings are added to `reloc_bindings.tsv`** as table-only batches (A: non-conflicting lines plus the lines
  removed earlier but still bound; B: per-TU `_$E` / static data / vftable stand-ins / `?A0x`). The status drop is a measurement
  correction, not a regression (owner choice accepted: agree_pdb loses about 605 and gains about 598). One-name-two-address
  PDB-style lines (batch C) get a callee-identity verdict before any table edit. The lander records every pair, funclet slices
  included, and refuses an external non-placeholder name at a second target.
- **Gate exceptions live in the shared gate with a machine-checked proof**, not in per-kit `land_check.sh` forks.
- **Unreferenced pick-any copies that differ only by the TU's optimisation mode**: booked debt plus the link-order gate, not a new
  per-type scaffolding header (owner choice accepted; existing scaffolding stays).
- **Best-guess names** (owner, this message: "If anything has no known pdb or rtti names, you can name them based on what they do and
  how similar rows are named. Put a note that there wasn't sufficient naming evidence for those."): the name reads the behaviour from
  the bytes, follows proven sibling style, names the class before its members, is one name everywhere, has no placeholder shape, and
  carries a `rebuild/oracles/descriptive_names.tsv` line saying no PDB / RTTI name was found. Any later source replaces it. First use:
  `PKCCustomDrivers` for the class at vftable 0x012B2AB0.

## 2026-12-15 PLAN3 owner decisions (owner, answered in session; plan: `rebuild/candidates/manual/naming/plan3/PLAN3.md` section 8)
- **A `friend` with no PDB support is allowed with proof** (owner: "Allow, with proof"): only where the PDB proves the member's
  access letter and the retail call from the non-member is shown, with a code comment saying so. PDBs carry no friend records, so
  this is the only route for such calls (n08 F1: CGroundNavigatorExternalInterface -> CThing::PeekWorldMap; about 8 n06 leftovers).
- **A respell that moves an existing LNK2005 is accepted when mapped** (owner: "Accept if mapped"): the link census compared under
  the rename map has the same count and the right owner; the owner port that removes the clash is queued (n08 F2, 0x0063A5F0 ->
  0x0063A7E0).
- **`rtti_identified` (1,556 addresses) is in scope** (owner: "Include them"): PLAN3 families E1-E3.
- **The tracker classes a `??_7` vftable name by its class name** (owner: "Change the tracker"), PDB / RTTI / descriptive /
  stand-in, not as a compiler name (GOTCHAS 586). Expect agree_std to drop and the vftable families to grow (0x012B4E08 is the
  first case).
- **rtti_conflict and RTTI deleting destructors** (coordinator, the shared-header rule as written): an Option S thin row of the
  vptr-storing unit that emits the destructor as a COMDAT equal to retail, else the subclass in a shared header; never a row-local
  subclass (n13 held for this).
- **Respells go in place on models rows already carry**; never a new local model; header ports stay their own queue
  (`rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv`).
- **0x00A7A0A0 / 0x00A78680 hold lifted** (owner: "Lift hold, land r25"): kit r25 lands SetUpRegions with the CNavRegion constructor in the pick-any form on one header text; RULINGS line 295 no longer applies.
- **Unreferenced non-identical pick-any copies of an inline virtual destructor** (advisor ruling on 0x00EF7AB0
  `~CIsThingConscious`, owner-delegated): VC7.1 emits an out-of-line `??1` copy in every unit that destroys the object by value
  (a temporary or a named local), even when every use is inlined; only `new`-only units emit none (measured probe, kit o05). When
  every relocation to such a copy is listed and each referrer is either the copy's own `.debug$F` record or an unreferenced
  pick-any COMDAT of the same object (for 0x00EF7AB0: 34 emitters with `.debug$F` only, 9 whose own pick-any `??_G` calls the
  copy), the copy cannot be removed without changing the graded leaf, and it is not comdat_cmp IDENTICAL to the home, then the
  home may still take the pick-any form as an interim fix. Every such copy AND every such referrer is booked as a T3
  `pick-any debt (copy)` line and gated by `shared_gates.py linkorder` (the home object ahead of every emitter in catalog order);
  LEAFEQ on the home's retail bytes; comdat_cmp on the copies the link keeps (for 0x00EF7AB0, the home object's `??_G` against
  its HEAD self and the graded `??_G` row); the relocation listing cross-checked with the shared COFF reader; and a README note
  that an address-ordered link would take both the `??_G` and the `??1` from an emitter. The 2026-11-24 debt rule's condition 1
  is replaced, for this case only, by this referrer proof.
- **A respell that gives a self the name its callers already bind** (advisor rulings, S2_CST-2 / S2_CST-6 / o08): every landed
  object that defines or binds the new self is compiled and linked with the kit (OWNER_DEFINERS until the shared gate's 6b does it),
  and every pick-any copy is compared with comdat_cmp. A strong definition elsewhere drops the row. A DIFFERENT copy is booked as
  `pick-any debt (copy)` under `shared_gates.py linkorder` only if it is unreferenced and the home links first. A referenced DIFFERENT
  copy, or one whose emitter links first, is fixed at once: first by an Option S thin row of the caller's unit when both PDBs put the
  two functions in one object (o08: GetEvent<CEventShotStruck> 0x008AC7A0 into EntityGetShotStrikePos 0x0089DF70), else by a shared
  header body opt-in both rows use; a mirrored local model is the last resort, with a saved token diff and a T3 port line.
- **A caller copy identical to a NODUPLICATES home** (advisor ruling, S2_SUBDEF-4): a pick-any caller copy that comdat_cmp
  finds identical (bytes and relocation names) to a home whose COMDAT is NODUPLICATES may land, unlike a strong definer
  elsewhere (which drops the row, K07), only when the home's selection fix is the very next kit of that agent, not a T3 line. That
  kit gives the home pick-any selection with r16's address-taking helper form and proves it by regrade match, comdat_cmp identical
  to the witness copies, and 7b showing the symbol leaves the LNK2005 set. First case: GetSubDef<CMazeBattleDef> 0x008C3510 and
  GetSubDef<CTavernGameCoinBaseDef> 0x008F00F0.
  **Applies to header-inline member specializations too** (coordinator ruling, 2026-12-17, PLAN5 agent A, CPersistTraits<> unit, after a
  Fable review): explicit member specializations and members of an explicit class specialization whose retail copies are pick-any in many
  objects take this route (a new off-by-default header opt-in plus the address-taking scaffolding helper of 0x008C3510), never an invented
  noinline forwarder / forceinline overload set, and never a strong home with a looser 6b. Strong landed definers of the same names go to the
  header inline in the same kit (LEAFEQ unchanged), and any name they also define strongly (bool) joins the kit; S2_SELFIX-5 still holds.
- **Anonymous-namespace leaves in gates** (advisor ruling, S2_SUBDEF-2): the `?A0x` hash follows the tree root path, so LEAFEQ and
  any exact-name gate step compare `?A0x` leaves with the 8 hex digits normalised (objeq_rename's `N()`), while still requiring the
  `?A0x` token on both sides. Committed text carrying such a leaf (LEAFEQ names, EXPECTED_MOVES, reloc_bindings, stand-in table
  lines) holds the normalised form, never a tree-specific hash; a kit with such leaves is gated from two different root paths.
  (2026-12-25, A) In reloc_bindings and stand-in table lines "normalised" means the eight digits of retail (Fable.exe's RTTI, else the
  PDBs), not a name without digits: naming_status.py merges full hashes at one address and counts `?A0x@` beside one as a second
  spelling. LEAFEQ and EXPECTED_MOVES keep the form without the digits.
- **A home's COMDAT selection fix and DIFFERENT caller copies** (advisor ruling, S2_SELFIX-5): a kit that changes a home's COMDAT
  selection (NODUPLICATES -> pick-any) may not land while any landed pick-any caller copy of that symbol is comdat_cmp DIFFERENT from the
  home. Changing the selection turns that copy's loud LNK2005 into a silent link-order pick. Such a kit takes only homes whose every
  caller copy is IDENTICAL, absent, or strong (which stays a loud LNK2005, booked as a caller port), and proves it with its copy
  census. The one booked exception is S2_SELFIX's 7 pairs (91e8ee42be), which are T3 caller ports marked "silent since 91e8ee42be, fix at
  once" and are not `pick-any debt (copy)`. Until the shared gate's 6b compares copies on a selection change (tools02g), the kit's own copy
  census is the proof.
- **Referenced pick-any DIFFERENT copies that predate PLAN3** (advisor ruling, N2 round 7: 76 copies over 21 already pick-any
  GetDef / GetSubDef homes; N1's full-link census has 8,456 such symbols): they are open copy defects. They are not `pick-any debt (copy)`,
  which needs an unreferenced copy, and not fix-at-once, which is for a regression a landing caused. They are booked by file, the census
  table plus one T3 line per home, struck when the home's last pair goes IDENTICAL, and fixed inside their cause families, ranked by
  link effect:
  1. a copy that calls different functions, which may bind the wrong overload: a naming error, triaged first;
  2. caller-first pairs, where the caller precedes its home in catalog order (the order `shared_gates.py linkorder` reads; VC7.1 keeps
     the first copy it reads, measured in CENSUS_LINK/ORDER_TEST.txt), so the link keeps the wrong body;
  3. home-first pairs, where the home's copy is kept.
  Within a rank, a family that one existing opt-in fixes comes first (S2_SIZE1 pattern). An agent's cross-range claim covers only its
  family's symbols.
- **Identity at an address: retail does not fold, and one address takes exactly one name** (advisor rulings, N1 round 2, K04-K06 and the
  one-name-several-addresses family). N1 measured that identical bodies sit at separate retail addresses with their own call sites (all
  176 identical two-home symbols). The one exception is vendor alias labels on one library body: msvcrt.lib's chkstk defines both
  `__alloca_probe` and `__chkstk` at 0x00BFEA30, and the compiler picks the name, so the caller is not respelt. The name is decided per
  address, in this order:
  1. a census copy of each candidate defined from a shared header (never a row-local stand-in) compared with the home leaf on bytes and
     relocation targets: exactly one match gives the name;
  2. if the bodies tie, field offsets against the Ego_r layouts;
  3. if they still tie, retail TU order against Ego_r proc order.
  An order-only case (byte-identical, offsets cannot separate) needs FableWin's proc order to agree and a unique-bodied proven neighbour on
  each side of the run. A destructor is never the target of `Release` in an unwind funclet. Before calling a binder's name wrong, read the
  losing name's FableWin body. If it forwards to the winner, retail inlined it, so the binder is right and the fix is an inline forwarder
  in the shared header. A wrong self is checked with its TU's whole run of selves, and every binder of the old spelling moves in the same kit.
- **A forwarder with its own retail body is a row** (advisor ruling, N1 round 3, 0x009FC150 / 0x00A696B0; it replaces the inline-forwarder
  route for that case). Where the losing name of an identity pair forwards to the winner in FableWin and retail also has an out-of-line body
  for it (e.g. a 5-byte `jmp` at the PDB's position), that body is a row under that name. When both PDBs put the forwarder and its caller in
  one object, the caller becomes an Option S thin row of that unit, defining the forwarder out of line before itself. Three checks first:
  1. FableWin lists the forwarder only in that object, among the unit's own functions, not in the trailing header-inline block.
  2. Every binder of the losing spelling is in that object (object census).
  3. The unit regrades, with the caller's LEAFEQ unchanged.
  A forwarder that FableWin emits as a header inline instead takes its body in the shared header, with any kept retail thunk as its
  pick-any home. Retail keeps such unreferenced bodies (the six `~CLevelScriptBase<T>` thunks), so an image scan for unlisted 5-byte jumps to
  landed targets is part of each forwarder check.
- **Forwarder placement and the unlisted jmp bodies** (advisor ruling, 2026-12-15, on N1_FWD_SCAN `pending/2026-12-15_plan3/N1_FWD_SCAN`).
  A binder that calls a forwarder retail inlined is fixed in the shared header (proved by LEAFEQ, the N1_TOOLS1 path) and needs no placement
  of the forwarder's own body. Check first, per class, whether the destructor is implicit (a bare `jmp` is the implicit shape; a user-written
  one keeps its vtable store) and probe what the unit compiles; placement matters only if a row's object starts emitting an out-of-line
  `??1X` copy with no home. Placing a byte-identical forwarder body (e.g. the 35 `jmp 0x0099A300` bodies) at an address needs all three:
  FableWin's proc order matches the retail run; a unique-bodied proven row on each side; the VC7.1 unit compile emits the copies in that
  order. That compile is the second witness where Ego_r has no proc; mark such names one-PDB. Otherwise hold: no label, no row.
  Where sibling rows already inline the forwarder's body through their own models and bind correctly, the odd row's model is fixed
  (0x00995DF0 takes the N1_IDB shape; for that kit 0x00993B10 and its strong binder stay untouched, advisor N1 round 4, replacing the unit-shape ruling. This does not bind N1_DIS: there 0x00993B10, ~CDataStream user-written as proc 2 of lib_data_stream.obj in both PDBs, becomes a thin row of the 0x00993B50 unit so the unit's ??_G copies equal their homes, advisor N1 round 6).
  The N1_IDD unit shape applies only when the body must be emitted out of line.
  The unlisted aligned 5-byte jmp bodies (JMP_BODIES.tsv, ~1,060, an unverified estimate with false positives) are coverage, not PLAN3 naming: booked in ROADMAP, used meanwhile as evidence
  (a jmp between X's ctor and its `??_G` says `~X` is an inline forwarder); the 3 referenced ones are checked against their binders now.
- **A retail-shaped homeless copy is booked, never placed by guess** (advisor ruling, N1 round 4, amending "Forwarder placement": its
  "placement matters only if a row's object starts emitting an out-of-line `??1X` copy with no home"). Where both PDBs mark a destructor
  compiler-generated and the shared header's out-of-line declaration makes binders bind `??1X` at the wrong address (the base's), the
  binders are ported to the implicit destructor even though their objects then emit a homeless pick-any `??1X` copy, provided: a per-row
  opt-in (only kit rows differ at 4b); every emitted copy is the retail 5-byte jmp, pick-any and IDENTICAL across emitters; no
  self_symbols line, label or row for it; one no-home line per symbol (CENSUS_LINK NOHOME_NAMING_ITEMS style) naming the JMP_BODIES
  candidate address as unproven. A placement still needs the three witnesses. A pilot of a run proved by a unit compile may use any landed
  row whose object emits the run's copies in retail order; call it the witness when it need not be retail's emitter. Anchors are proved by
  vftable reference (the ctor's vftable store; the `??_G` in its slot), not by body uniqueness. A compiler-generated ctor defined
  user-written NODUPLICATES is a wrong-shape home and takes S2_SUBDEF-4's selection fix next to the pilot.
- **A thin-row parent is ported first, in its own object-unchanged kit** (advisor, N1_TCP-2). Gate step 6b counts a parent's HEAD copies as
  debt only when the parent is not a kit row, so a kit that re-parents rows onto a unit and also changes the parent stops on the parent's
  existing pick-any copies. The procedure (not a looser 6b): port the parent onto the shared header in a kit whose objeq passes with no map
  lines (N1_TCP0), then land the re-parenting kit directly behind it (N1_TCP).
- **S2_SUBDEF-4 amendment: an identical-copy kit may land alone when a port blocks the home fix** (advisor ruling, 2026-12-15, S2_FC9).
  Where a NODUPLICATES home's selection fix cannot follow because another caller's DIFFERENT copy needs a row port (0x005CC10E, blocked by
  0x00705D40 CTCCarryable::SetAsCarriedBy), a kit that makes further caller copies IDENTICAL may land alone, provided 6b reads only HEAD
  debt, LNK2005 does not rise, and the kit adds a T3 line for the port with the selection fix directly behind it. (27 landed TUs already
  emitted the identical copy against that home.) Each S kit is otherwise still the next kit after its partner.
- **N1_TOOLS3: what the shared gate now stops on** (advisor rulings (b) and correction 2, coordinator ruling on debt copies; applied
  2026-12-16). Step 5 counts `NEQ_AMBIG` like `NEQ`. An owner's NEQ copy is HEAD debt only when `debt_changed.py` finds it comdat_cmp
  IDENTICAL to HEAD's own copy; a changed copy counts as gained. A gained pick-any copy with no table home stops when the graded leaf
  reaches it (leafref, or reach through stored `??_7` slots and `??_E` aliases) unless a reloc_bindings line or an `addr:` booking that
  grades EQ clears it; an unreached copy clears with an IDENTICAL `emitter:` or EQ `addr:` booking, and is otherwise only listed. A
  booked shape that differs always stops. Bookings live only in `rebuild/oracles/nohome_copies.tsv`, added through a kit's
  `NOHOME_BOOK.tsv` (step 3n, shape `addr:<hex>` or `emitter:<hex>`; no README or T3-text bookings). Step 3d stops when a symbol the
  kit removes is still defined or referenced by a landed object outside the kit (a reference-only object is never cleared); its stop
  is reported at the end of step 5 with step 5's reasons. Keep `$S/orphan_cache` between landings.
- **N1_DIS route under the applied gate** (advisor ruling, 2026-12-16, N1 round 6 handback; supersedes the 2026-12-15 rulings that the 35 B
  0x00995DC0 copy and the 9 B 0x00996EA0 / 0x00996ED0 copies are not renamed). The nohome table holds one shape per symbol and is not
  widened: 0x00995DC0's 35 B body is CDataInputStream()'s under `??0CDataStream@@QAE@XZ`, a misname, not a second shape. Port 0x00995DC0
  alone (not the nf378 family 0x00995DF0 / 0x00997240, which do not block). One probe decides where it lands: if it gates alone against
  HEAD it is its own kit directly ahead of N1_DIS (the N1_TCP0 pattern), otherwise it folds into N1_DIS. 0x00996EA0 and 0x00996ED0 become
  thin rows of the 0x00993B50 unit (both PDBs place them in lib_data_stream.obj). 0x00996ED0's name follows the landed precedent for a
  `??_E` (Ego_r + FableWin) / `??_G` (Ego_d) split, noting both spellings; it is not a plain one-PDB name. The letters-only follow-on is
  piloted on one row; if 6b stops, the fix is declaration-only (reference the unit's strong home), never a looser 6b, and it removes the
  stale `??0CDataStream@@QAE@XZ emitter:` booking. One build round; on failure, a T3 line and on to groups O/F/W/T.
  **Amendment (advisor, 2026-12-16, N1 round 7 probe):** the nf378 rows do block. Standalone on the shared header 0x00995DC0 compiles
  to 29 B with CDataInputStream() out of line (retail 44 B, inlined; only same-TU inlining, proc 87 after proc 3, reproduces it), so it
  folds into N1_DIS; its `??_7` slot 0 then reaches `??_GCCompressedMemoryDataInputStream`, which grades EQ to 0x00997240 (73 B) only
  with the dtor body (proc 88, 0x00995DF0) in the unit. N1_DIS therefore carries 8 thin rows of the 0x00993B50 unit: 0x00993AF0,
  0x00993B10, 0x00993B20, 0x00996EA0, 0x00996ED0, 0x00995DC0, 0x00995DF0, 0x00997240 (the last three respelt to the PDB
  CCompressedMemoryDataInputStream names). This supersedes "0x00995DF0 fixes its own model like its 13 siblings" for these rows.
  Before the build round: list every landed row still naming a `CCompressedMemoryDataInputStream_Retail` symbol and whether 0x0129A758
  ends with two spellings (cheap binders join; otherwise a T3 + EXPECTED_MOVES line, never silently worse than HEAD); run step 3d on
  the full removed set (a further row joins only if both PDBs put it in lib_data_stream.obj and every leaf stays EQ in proc order, else
  stop and book it); step 4b shows only kit rows differ (guarded, declaration-only header opt-in). nf378 lines are struck after landing.
- **A pick-any copy of a user-written constructor's strong home is removed, not matched** (advisor ruling, 2026-12-16, N2 round 13,
  0x00AF08D0 `??0CEnginePrimitiveParticleGroup`). Where another row defines a user-written ctor `inline __declspec(noinline)` and so
  emits a pick-any copy of the home's PDB name, the copying row goes declaration-only (LEAFEQ, 4b only kit rows) in the same kit as the
  home respell and its binders; the home stays strong. Never make the home pick-any with a never-called scaffolding helper (MakeOne
  style). Conditions: both PDBs list the ctor in one object only (if header-inline in either, stop and bring it back); every landed
  definer of the PDB name goes declaration-only in the kit; the copy's comdat_cmp against the home is recorded; the copier's test still
  links. S2_SUBDEF-4's pick-any route stays for template homes; the compiler-generated wrong-shape-home rule does not apply here.
  **Amendment (advisor, 2026-12-16, S2_PGC):** declaration-only applies only where the PDBs' object order puts the ctor among the
  unit's own functions. A ctor that sits in an object's header-inline block (Ego_r: the trailing template / inline procs; FableWin
  Debug: interleaved at first use) is retail's pick-any copy emitted by that unit; it is fixed by unit membership (an Option S thin row
  of the emitting unit, home pick-any through the inline definition), never by making the inline copier declaration-only. Header-inline
  needs two witnesses: the unit's VC7.1 object emits the ctor in Ego_r's slot, and the retail addresses of the neighbouring procs run in
  order around the row. S2_PGC (0x00AF08D0) was stopped mid-gate on this and is held for that route; 0x00AF0880 is the same case.
  **Amendment (advisor, 2026-12-16, S2_PGC2):** the accepted header-inline witnesses are both PDBs' object order plus the retail
  address order with template COMDAT neighbours on both sides. The unit object's emission slot is read only when the parent TU emits
  those neighbours (a one-row parent TU cannot show it). S2_PGC2 (ceae79097e) landed on that basis; S2_PGC is superseded and never
  re-queued. 0x00AF0880 follows on the same route, and its kit shows the parent object emits the 2D ctor before the 3D one.
- **Efficiency budget (owner-approved review, advisor ruling, 2026-12-16).** Each row or unit gets one ruling and one build round; if
  it does not close, it gets a T3 line plus a FINDINGS note with the measured evidence and the agent moves on (not retroactive to
  N1_DIS). Batchable respells go in one `respell_batch` kit per family up to PLAN3 section 4's sizes; thin-row, unit, table-only and S
  kits stay single. Every kit report and handback states tracker moves per kit. Rulings go only to a live agent: a message to an agent
  that has handed back resumes it (rounds 13 and 14 both took S2_PGC2).
- **S1 sweep scope (advisor ruling, 2026-12-16, N3 S1_01 pilot).** B7 data_other lines (plain data symbols, not vftable names) belong
  to the sweep agent: the respell stays reference-only (the binder declares the datum, never defines it; a template static member that
  gains its COMDAT or a dynamic initializer is `_$E` work: LEFT plus T3), and every binder of the old spelling moves or the table line
  keeps a re-pointed witness. A sweep line that sits on a row which also binds a vftable is the sweep's only if the row's rename map
  holds no `??_7` / `??_R` / `??_G` / `??_E` symbol and the owner's vtgate2 verdict is unchanged; otherwise the row is held whole as
  LEFT `vft_coupled` for N1 (a class rename such as 0x00414F30 CConsoleCommandBase_Retail is held without a build). No VT_ACCEPT in a
  sweep kit without a ruling. Pilot rate = passed / attempted in-scope lines by kind and route; scoped-out lines are counted apart by
  owner. If under about half of a range kit's lines are in the sweep's scope, the sweep comes back before more work starts.
- **Route-first for the S2 ranges (advisor ruling, 2026-12-16, after N2 round 14).** Range order left most lines unopened. A no-build
  triage of S2_08..S2_46 (1,129 open lines: 465 out of scope, 295 header_test_first, 369 respell_existing_model) sends N2 across all
  ranges one kind at a time (letters_virtual, signature, respell_onto_registered, alias, classmove, other; std_key_letters last unless
  STLport), in kits up to PLAN3 section 4's sizes. Header rounds only when that pool runs dry, after a ruling. Handbacks count passed,
  failed and unopened separately.
- **E1 before F / W / T and STLport (advisor ruling, 2026-12-16, E1 measurement).** 304 of 563 E1 deleting destructors with a landed
  emitter grade NOHOME_EQ at their RTTI address (PLAN3 addendum amendment; `plan3/out/E1_EMITTER_GRADES.tsv`). E1 thin rows go first,
  as one hand-made kit of about 40 on K02's route, parents unchanged; a generator only after that kit lands. D4 waits for the pilot.
- **Scaffolding that emits an implicit member (advisor ruling, 2026-12-16, N1_K6P).** A never-called instantiation may make a row's
  TU emit an implicit (compiler-generated) member only while no landed object emits it, only to fix a wrong-shape home, never to
  change a home's selection. It carries `// Fidelity: scaffolding, not retail:` and a T3 exit naming the unit whose port retires it.
- **Same-object inlined member settled by unit membership (advisor ruling, 2026-12-16, S1 EnterCrowdState).** When a row defines an
  out-of-line member strongly because retail inlined that member into the row (so the body must be in its TU), and the member's home
  is another landed row in the same object (both PDBs), the fix is an Option S unit of home + row, not an in-place respell (which gives
  the home a second strong definer) and not a table rewitness. One definition survives under the PDB spelling; direction follows the
  N1_TCP0 thin-row parent rule; LEAFEQ on both leaves; the old table line is deleted. Same footing as the header-inline ctor rule: later
  rows of this shape need no ruling. Fallback when the unit does not close in one round: respell the pure binders, rewitness the old
  line to the in-TU definer, one T3 line for the unit.
- **A row made thin carries its includers (advisor ruling, 2026-12-16, after N1_E1C).** Before a kit makes a row an Option S thin row,
  or renames, deletes or replaces its source, grep every landed source and test for an `#include` of that file, case-insensitively.
  Each includer is carried into the kit as an owner and regraded (it must stay EQ), or the row is dropped from the kit. Includes name
  their target in exact case. E1 screens (`screen.py`) drop a row with a landed includer that the kit does not carry.
- **Reached pick-any copy that differs from its retail home only by optimisation mode (advisor interim ruling, 2026-12-16,
  N1_E1FIX).** Example: ctor unit 0x009000BC (/Os) emits `??_G?$CIntelligentPointer<...>` through slot 0 of the vftable its ctor
  stores, as 28 B ending `pop ecx`. The retail home 0x004A9710 is the 30 B /O2 body from another object. No N1_TOOLS3 booking
  clears it (an addr booking grades NEQ; an emitter booking clears only unreached copies; a changed copy is not HEAD debt).
  Until a shape is ruled on with N4's counts: thin rows whose parent source is unchanged go ahead. An edited unit that gains or
  changes such a reached copy gets no booking and no flag tuning, only one T3 line naming the shape, and the agent moves on. The
  candidate rule to measure is K6O's rule extended to reached copies: a landed emitter on the same shared header grades EQ at the
  home, the copies have the same relocation list, and the unit shows a visible optimisation cause.
- **Improvement-only vtgate2 change, amending the S1 sweep scope (advisor ruling, 2026-12-16, S1_LV2 Clone rows).** A sweep row
  that emits a vftable may take a VT_ACCEPT when its verdict differs from HEAD's by removals only. Conditions:
  - each removed line is a BAD line for a slot whose symbol the kit respells; no line is added, no OK turns BAD, and the remaining
    BAD lines are identical to HEAD's;
  - the new slot name is the cited PDB spelling and equals the gate's "want";
  - the rename map holds no `??_7` / `??_R` / `??_G` / `??_E` symbol;
  - other emitters of the vftable that still reference the old spelling are carried as owners under the same conditions (step 3d
    decides), or the row stays LEFT;
  - no reached copy changes, and NEQ is 0;
  - `VT_ACCEPT.tsv` plus `logs/vt_<addr>.expected`, with the before and after lines in the README.
  Precedent: N4_FIX1 0x00AC56F0. Any other verdict change is still vft_coupled (N1).
- **Pre-existing outside copies of a new self (advisor ruling, 2026-12-16, N4_TOOLS3 patch 02; amends S2_CST-2 for these).** When a
  kit gives a self a name that landed objects outside the kit already emit as an unreferenced pick-any copy, and that object's copy is
  IDENTICAL to its own copy at HEAD (the kit did not change it), a DIFFERENT copy is listed, not stopped. This applies only to copies that
  the definer census alone finds; copies that 6b already reads (census callers, reloc_bindings rows at the address, uncached name matches,
  kit rows) keep S2_CST-2 (amended 2026-12-16). That is the 6b analogue of HEAD
  debt; the copy goes on the N4_AUDIT2 census table plus a T3 line if the table lacks it. Still stops: a strong definer; a DIFFERENT copy
  in a kit object; a DIFFERENT copy referenced from code in its object; an outside copy the kit changed against HEAD. Example: N1_E1B's
  six `??_GCCreatureAction_*` copies in 0x00923BE0 / 0x0094B6D0 / 0x00968100 / 0x0096D500 / 0x008BBF90 / 0x008BD040.
- **Parents-first for a parent with debt copies (advisor ruling, 2026-12-16, N1_E1P0).** A parent that carries pick-any copies with a
  strong home elsewhere loses their HEAD-debt standing when it becomes a kit row, so its thin rows read them as new copies. Such a parent
  lands first in its own kit, with temporary `addr:` bookings for the reached copies it changes. Its README names the follow-on kit as
  the exit. The follow-on kit then lands the thin rows and lists the bookings as strikes for the coordinator. Debt-free parents may land
  with their thin rows in one kit.

- **PLAN4 rulings R1 to R9 (advisor rulings, 2026-12-16; PLAN4 section 6.4).**
  - R1, static initializer / atexit pairs in batches: allowed. The stand-in thunk row (`GlobalMethodTailThunk_<addr>`) becomes an
    Option S thin row that `#include`s the initializer's file, never a text copy of the TU. The pair's LNK2005 on the static is read
    under the existing static-pair rule and "accept if mapped"; no new acceptance. A no-build screen of the emitted `_$E2` thunks and
    a 5-pair gate come before the first batch.
  - R1b, datum witnesses for thin thunk rows: `reloc_bindings.tsv` keeps one witness per (symbol, target), so a thin thunk row's
    `_$E2` shows no bound datum and stays open without a `datum_witnesses.tsv` line. Kits carry such lines and the gate measures each
    (kit row; thin row including the initializer's file; recomputed row_sha1; the row's own object's `_$E2` relocation to the symbol
    at datum_target; the table name there after TABLE_CHANGES; add-only, with a sha1 refresh allowed for a row the kit changes). The
    lines apply before step 8 and through the same landing hook as T3_ADD. No pair kit lands in the 2-move form.
  - R2: a datum type change the initializer TU needs goes inside the pair kit only when that TU has no other includers or copies;
    otherwise parents-first in its own kit. One round.
  - R3, rtti_conflict vftables: a `??_7` may sit in a kit's rename map under the existing improvement-only VT_ACCEPT, only where the
    PDB type-record scope agrees with the RTTI class. Disagreements stay on the rtti_conflict routes.
  - R4, D4 deleting destructors: an address is named only when it sits in the destructor slot of exactly one RTTI class;
    multi-owner addresses go to an identity list. Vector deleting bodies are told apart by shape, not by slot symbol (a `??_E` weak
    alias can sit in a slot), and stay out.
  - R5, verbatim TU copies: a resync is proven by text equality with the owner at the tip plus the copy row's regrade unchanged.
    Gate enforcement is deferred; the hand grep for "owner TU (from the landed row" stays.
  - R6: the short note "no PDB / RTTI name found; insufficient naming evidence" is enough for existing descriptive lines; it is
    appended after the basis, never in place of it.
  - R7 (STLport C5 canonical spelling) waits on agent B's no-build variant list.
  - R8, settled by agent A's check (N1_FWD1): when a binder's callee relocation reaches an address the table binds to another
    symbol, check both addresses' PDB names before blaming the table. Here retail 0x009EA530 / 0x009EA540 are identical stubs and the
    binder's callee spelling was the HEAD debt (CConsole::ProcessBindKeyInput, not ProcessInput).
  - B2-R1, a compiler-generated destructor whose bytes a ctor unit emits but whose `??_G` neighbour comes out framed: before any kit,
    one probe of the unit's pragma state at the point the compiler-generated functions are emitted (close an `optimize("y",off)` left
    open after the ctor). Pass: the unit is home for both and they thin-row. Fail: one T3 line. Never book the framed copy.
  - R10, static datum identity from initializer procs: a `dynamic initializer for 'X'` (or atexit) proc in both PDBs at the same
    object and ordinal, with a pinned place in retail's initializer order, is two-PDB evidence for X. A placement that used the row's
    own current name is a consistency check, not proof. No anonymous-namespace hash is asserted from a PDB (retail's RTTI hashes
    differ from the PDBs' TPI hashes). The mechanism that closes such records is a measured tools change, counted apart in the
    tracker.
  - R11, PDB-hint placement: a name present in both PDB name sets proves the spelling exists, not which retail address holds it.
    Placement needs two sources: both PDBs' object order (name-blind: the bracket ordinal gives the proc, then it is compared with the
    hint), or one PDB's order plus an independent check (a vftable slot of the hint's RTTI class, or a caller match through an
    agree_pdb caller's proc in the other PDB). A size or `ret N` fit is a filter, not a source.
  - R6b, descriptive lines whose basis cites a PDB name that misses the name sets for a mechanical reason (wchar re-mangling,
    per-TU `?A0x` initializer hashes, PDB locals): no insufficient-evidence note (it would be false) and no retirement by table edit;
    they keep their basis until a tracker-normalization tools change closes them.
  - C5-R1, STL self-row ports: port onto the unmodified shared `stlport/*` header; a probe TU decides the bytes. Widen a row-local
    model only where the header port is measured NEQ and the widened model EQ. No `stlport/*` edit inside a pilot (park with a T3
    line). A pilot threshold counts rows attempted; parked rows are reported apart.
  - C7-H1, header claims for PDB-hint rows: a guarded add-only declaration, exactly the PDB's spelling and access, in a small
    header kit; each header drops out on its own (T3 line) if an includer changes or a row is NEQ. A new virtual is never an
    add-only claim (vftable unit kit). A binder model whose size contradicts the hint's class goes to the identity list first.
  - 6B-R1: step 6b does not excuse a thin row whose parent is changed in the same kit; land the parent first. (A future rule may
    excuse it only where the kit's staged parent object emits the same symbol and the parent's own verdict is HEAD debt.)
  - C6-R1: an STL pilot's first pass uses the unmodified shared stlport header even when the header is claimed; a header edit is a
    coordinator question with its includer count.
  - F1-H1 (amends C7-H1): a guarded opt-in declaring a virtual override of an EXISTING base slot is allowed in a header kit when
    the PDB and retail vftable show no new slot, the vftable-emitting row is an owner in the kit, vtgate2 is unchanged or improves,
    and 4b covers transitive includers. A header that puts a virtual on a different class than the PDB is a naming finding (T3
    unit / identity), not an add-only claim.
  - R11b: a sole RTTI vftable slot owner (address only in that slot of that class's hierarchy, every base different there, the
    slot's meaning anchored by an agree_pdb row outside the unit, no contradiction in the proof table) plus a name in both PDB
    sets is two-source placement.
  - R11c: an R11b slot meaning may be anchored by a derived or sibling agree_pdb override when the slot exists in the nearest
    common base's own vftable, the base is at offset 0 with col_offset 0, every agree_pdb body at that slot agrees on method and
    signature, and the anchor was not placed by R11b. Access letter may differ (both virtual). Each R11b kit carries a proof TSV.
  - R11d: a slot anchor's name must be virtual in both PDBs. Every slot address a proof uses must be a function start. A TPI
    introducing slot (same N in Ego_r and FableWin) anchors a slot's meaning only in a chain whose zero shift an independent
    agree_pdb witness at slot >= N shows; editor-build shifted chains (CTC) get no TPI anchor.
  - R7d / R7e: STLport spellings rest on the vendor header retail compiled (the PDBs hold no STLport names). A header departure
    from the vendor release is fixed per member, never in one combined kit, and only after no other pointer-header release is
    shown to spell the header's forms together (else it is a version question: park unless bytes pin the release).
  - R9: gates of different lanes may overlap. One gate at a time per lane; no census during a landing or a tools replay.

## 2026-12-18 advisor decision (owner delegated): a no-home copy reached only through a booked debt copy
Case: kit a11_db1f00 (0x00DB1F00 CNOVI_AffairWoman::Main, RELOCATION_MATCH) emits a 7-byte pick-any `??1CPredicateBase@NScript@@UAE@XZ`
(`mov [ecx],0x012C2FF4; ret`). Retail has no out-of-line body (byte search of Fable.exe: 0 hits; no address in self_symbols or the PDB map),
so neither `addr:` nor a binding applies. The leaf does not relocate to it; step 5 read it as reached only because reach walked on from the
row's PK_DEBT copy `??_GCIsThingConscious` (0x00CDDB10, object-identical to landed 0x00E799F0's, 2026-11-24 debt rule).
- **Rule.** Such a copy may land when: (a) every path from the leaf to it passes through this row's PK_DEBT copies that are object-identical
  to a landed emitter's (`PK_DEBT_used.txt`); (b) retail has no body for it (two sources: a byte search and no table / PDB address);
  (c) it carries a `nohome_copies.tsv` `emitter:<row>` booking that comdat_cmp finds IDENTICAL to that landed emitter's copy, checked per
  row (for `??1CPredicateBase`: 0x00E799F0 and 0x00DB3FA0 both IDENTICAL); (d) a T3 `pick-any debt (copy)` line ties it to the debt copy
  it hangs from, so it is paid with that debt.
- **Gate.** Step 5 re-runs pk_all with the row's PK_DEBT copies as `--reach-stop`; a no-home copy reached before and unreached after grades
  `debt-only`. It clears only by an `emitter:` booking graded IDENTICAL; unbooked it stops (it is never merely listed). A copy the leaf (or a
  non-debt copy) reaches still needs a binding or an `addr:` booking: a booking by name never clears a really reached copy.
- **Scope.** First uses: a11_db1f00; 0x00CFBDF0 shows the same shape. Object mode removes the debt copy and with it the reach.

## 2026-12-18 owner decisions: strong local copies (link-blocker chunk, D2 / D3)
Measured on the full link probe (`docs/journal/2026-12/2026-12-18_full_link_probe.md`) and P1's prove-only runs at a512bf659f.
1. **Declaration edit approved.** A row that defines its own strong copy of another row's function (or of a helper several rows define)
   may delete that copy and use the shared declaration (header or one extern), when all hold:
   (a) the row's own leaf is byte- and relocation-identical before and after (leafeq / objeq);
   (b) a link without `/FORCE:MULTIPLE` of the row against the home is clean (gate step 6b strongdef and reloc_identity pass);
   (c) the home is the retail address the copy row's census reference calls, or the copy is comdat_cmp IDENTICAL to the home;
   (d) the row is not an Option S parent or `emitter:` booking whose copy another row relies on.
   Owner guidance for classifying: same class -> one shared function; different classes, identical -> a shared function; different
   classes, differing -> each class's own version: find its own retail address and name, never collapse it.
2. **`inline` on a copy** is allowed only where the home is not strong (a strong self plus a pick-any copy is LNK2005).
3. **Home change** (the body moves to the class header as an opt-in and the home becomes an Option S thin row, as for 0x004FB310):
   pilot on 20 homes first, then the owner decides on the rest (about 430 homes).
4. **Pick-any copy against a strong home** (owner, 2026-12-18, "do it"): a row whose copy is an in-class / pick-any COMDAT (selection 2)
   that clashes with a strong home (non-COMDAT or COMDAT NODUPLICATES) may also become a declaration, under the same (a)-(d) and the
   decl tool's checks (rest of the object equal, row+home link without /FORCE, home defines the symbol). Scoped to exactly that case:
   a pick-any copy against a pick-any home stays as it is, and an edit inside a shared `#define` is refused (rewrite only the class's
   own use, as the homes 0x00CA96F0 / 0x00CA9700 do with DECLARE_IUNKNOWN). The retail-faithful alternative (the home back to an
   in-class body) remains the rule 3 route.
5. **Confirmed for the link-first round** (owner, 2026-12-18: "As long as it doesn't affect the code bearing clean portable c++ that
   byte matches retail, it should be good"). Rules 1 and 4 apply to the link-breaking queue (`naming/link_first/`). The condition is
   absolute: the edited row stays plain portable C++ (no `__asm` / `naked` / `_emit`, no new `volatile`), and its graded leaf stays
   byte- and relocation-identical to retail (rule 1 (a)). A row that would lose its match keeps its copy and goes back as a hold.

## 2026-12-18 owner decision: proven new virtuals on a shared header (header-port tool, "Allow proven virtuals")
Amends C7-H1 ("a new virtual is never an add-only claim") and extends F1-H1 to a slot the class introduces. A row whose self is a
virtual the class's shared header does not declare (no base declares it either, so the class introduces the slot) may be ported by a
guarded opt-in that declares that virtual on the header, when all hold:
  (a) the retail vftable of that class (RTTI COL) has the row's address at slot N, and N is the slot the declaration produces: the
      header's virtuals, the bases' slot counts and the new declaration's position give exactly N (no other slot shifts);
  (b) the name is virtual in a PDB name set with the same class, signature and access (one PDB set counts as proven, 2026-11-30);
      where both PDBs carry a TPI introducing slot, it agrees with N (R11d);
  (c) every vftable-emitting row of the class and of each derived class whose header includes it is in the kit or measured
      unchanged: vtgate2 unchanged or improved, gate 4b covers the transitive includers, and no derived class's slots move;
  (d) the opt-in is guarded like F1-H1 (off by default; only the kit's rows and includers measured with it on turn it on), and the
      kit carries a proof TSV (row, class, slot N, vftable address, PDB set, introducing-slot evidence).
A virtual whose slot (a) cannot place exactly, or that would move another slot, stays refused ("edit kind not yet ruled").

## 2026-12-18 coordinator ruling: a scoped rename around a shared-header include (kit P2_AIS_1)
A row that still keeps its own local model of a class the header chain also defines may include the header under a scoped
rename of the header's spelling, `#define C3DVector C3DVectorHdr` ... `#include "engine/..."` ... `#undef C3DVector`, the landed
form of 0x0069E980 / 0x004A6AB0 / 0x004AE8A0 / 0x008427E0 (`#define CWorld CWorldPdb`), when all hold: the row is object-equal (a
leaked `...Hdr` spelling would change a mangled name and fail it), the `#undef` follows the include block, and the kit adds no new
row-local class. It is a bridge, not an end state: the row's local model is still header-port work, and a later kit that retypes the
row onto the header removes the rename.

## 2026-12-18 coordinator ruling: GetSubDef<T> binders that need the template body form (PLAN6 unit 003, P2)
A binder row may take the GETSUBDEF_BODY form (the noinline template body VC7.1 needs to see that the out slot does not escape,
the 0x005D9A10 form) when its only gained NEQ copy is `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` against the size-mode
home 0x00485033. First choice: one scoped size-body opt-in for that Release (the NF357 `_SIZE_BODY` form), so body-form rows emit
the home's 24-byte copy and gain nothing; land it only if it clears every GetSubDef body-form binder it touches. Fallback, only if
that opt-in does not clear them: the 2026-11-24 debt rule, because landed rows already emit the identical 27-byte copy (P4B_R13A
OUTSIDE_COPIES): a T3 emitter line plus a `// Pick-any:` note per row. Rows whose binders disagree on T (0x0042B0A2) stay out.
Amendment (coordinator, 2026-12-18, P2_GSD_2): the scoped size-body opt-in covers the pair a body-form row gains, `Release` and
`~CDefPointer` of the same T, under one macro (the CHeroCombatDef pair form in engine/CDefPointer.h). It extends per T, including
`CDefPointer<const T>`: one scoped add-only opt-in per T, landed only when (1) every copy it touches goes from NEQ to EQ against that
T's own size-mode homes, (2) the header census shows no includer outside the kit changes, and (3) it carries the T's PDB spelling.
A T whose copies the opt-in does not make EQ falls back to the debt rule above; never one opt-in spanning several T.

## 2026-12-18 owner decision: the 20-home pilot continues parents first
Owner answer "Parents first": a home becomes a thin row (Option S include of the parent compiland) only after a declaration kit has
cleared that parent's existing strong duplicate copies. The order is fixed: decl kit for the parent's duplicates, land it, then the
thin-row kit. The gate is unchanged; a vtgate2 verdict a thin row only inherits from its parent is accepted when the kit cites the
parent's measured verdict (log line) as its proof.

## 2026-12-18 owner decision: header ports, tool first, then hand ports
Owner answer "Keep as first pass": the acceptance loop for the header-port tool (pipeline5/hport) is closed. Every header-port unit
runs hport first; what it ports and proves goes in the kit, and the producer hand-ports what it leaves, under the same gates.

## 2026-12-18 coordinator rulings for P3 (kits P3_CSC_1, P3_CLK_1, P3_C3D_1, P3_CTS_1)
- Scoped rename addendum: inside a row that includes a header under the scoped rename and keeps its own global models, writing
  those models as `::Name` so they do not resolve to the header's namespaced classes is allowed, under the same object-equal test.
- 0x00557850 NUISystem::CKeyRedefiner::OnLeftClicked (parked plan5 D6, proven in both PDBs, vtable 0x0124ADBC slot 146) is
  released to P3 (queue/P3 handoff line). CODEX's group:CClickable_Retail stays with CODEX.
- 0x00C3D970 CCoda3DSource constructor: option A. It becomes an Option S thin row of 0x00C3DFD0 in CODEX's lane; P3 hands the
  proven body, descriptive line and evidence to the CODEX handoff. No new gate rule for ??_G alias copies.
  Since kit C_CODACTOR_1 (2026-12-27) the row is a thin row of CCodaContext::Create3DSource 0x00C3DB80, not of 0x00C3DFD0.
- Tool limits (respell_batch two-callee-pair leafeq cap, kit/lmap.py leaf-name $L key): lift the cap to any number of callee pairs
  that gate 7d proves, and key $L maps by the full mangled symbol. Delivered as a tested tools patch the coordinator commits.

## 2026-12-18 coordinator ruling: an unreached pick-any copy a header port gains, identical to a landed emitter's (P3, 0x00549A00)
A header port that makes a row emit a pick-any COMDAT copy HEAD's object lacks (here ??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ,
NEQ against its 5-byte retail home 0x00429B72) takes the 2026-11-24 debt rule, not a hold, when all hold: (1) nothing in the row's object
reaches the copy except its own .debug$F / associative sections (no relocation from the leaf or any other code section); (2) a landed row
outside the kit, or a row of the same kit that was already landed, already emits the identical copy (comdat_cmp IDENTICAL); (3) the kit carries
a PK_DEBT / T3 emitter line and a `// Pick-any:` note in the row. respell_batch may accept such a gained copy behind an explicit flag that checks
(1) and (2) and writes the PK_DEBT line; any other gained NEQ copy still reverts the row.

## 2026-12-18 coordinator ruling: multiple-inheritance vftables vtgate2 cannot check (P3_CTS_2, NUISystem::CTextSlider)
vtgate2 reports a vftable of a class with several bases (`??_7X@@6B<Base>@...@@`) as "BAD unhandled vftable form: check by hand". A kit may
rename such `??_7` symbols and take VT_ACCEPT for that verdict, outside the improvement-only rule, when it carries a proof anyone can rerun:
(1) a script in the kit (stdlib only, read-only) that writes `logs/vt_mi_slots.tsv`: one line per slot of every renamed vftable comparing
the retail slot target with the catalog address of the new object's slot relocation symbol, with only EQ and NO_ROW lines (no NEQ); (2)
`logs/vt_mi_col.tsv`: for each retail vftable, the RTTI Complete Object Locator at vftable-4 and the base at that offset, which must be the
subobject the `@@6B<Base>@` part spells (for the primary chain, its root, as the PDB spells it); (3) each `??_7` spelling in a PDB name set;
(4) the README gives HEAD's and the new vtgate2 lines, of the same kind (a row that at HEAD emitted no `??_7` may gain the siblings' line).
The coordinator reruns the script against the main clone before queueing. NO_ROW slots stay open work; a NEQ slot refuses the kit.

## 2026-12-18 coordinator rulings: header-port lookup and unedited includers (P3_HR2_1)
- A binder port names a class through its one shared definition: engine/<Class>.h and the namespaced forms first, else the single
  rebuild/include header that defines exactly that class in exactly that namespace. A row-local declaration of a class that a shared
  header defines is refused; a class defined in two headers goes LEFT (shared_header_ambiguous) until one definition is chosen.
- An address that is in a kit only as an unedited header includer (OWNERS.tsv; in none of FILES, EXPECTED_MOVES, DECISIONS,
  TABLE_CHANGES, SELF_SYMBOLS, OPTION_S), of a kit whose header change is a guarded opt-in that the includer does not define, and that
  land_check step 4b measures equal to HEAD, is not a reservation hit (RESERVED_INCLUDER_OK, listed in the README). A row of another
  unlanded pending or gated kit stays a hit.

## 2026-12-19 owner decision: compiler-generated destructors land in their implicit form, outside the rule 3 pilot (CX1_DEFDTOR_1)
Owner (2026-12-19, asked about 11 def destructors that a strong-to-pick-any change would land): "do it whichever way you believe retail
did it", then "make sure you are reasonably certain". A destructor the original compiler generated is a pick-any COMDAT in retail, so a
row that reproduces it as the implicit destructor (the class declares no destructor; an emission harness, as for the landed siblings
0x00458111 CSpecialAbilitiesDivineWrathDef and 0x004554C6, makes VC7.1 emit the COMDAT) is the retail form, not a rule 3 home change,
and takes no pilot slot. All four of these must hold, each cited in the row and kit:
1. **PDB flag:** the class's type record in Ego_r.pdb or FableWin.pdb lists the destructor with the compiler-generated attribute (CV
   field attribute bit 8, compgenx). `plan4_lane/p4a/vft1/pdb/msf.py <pdb> <out.tpi>` then `meth.py <out.tpi> '^<Class>$'` prints it
   (llvm-pdbutil refuses these PDBs). A user-declared destructor (compgen=0) never qualifies.
2. **Retail bytes:** the retail function stores no vftable of its own class (a user-declared `~T(){}` stores the vptr first; GOTCHAS
   lines from agentFAM10, Q28, F2 and wf7). A base-class vptr store reached through an inlined base destructor is allowed.
3. **Match:** the implicit form is RELOCATION_MATCH, and the gate's step 5, strongdef and link steps are clean.
4. **Name:** the destructor's PDB spelling (and the class from the RTTI vftable whose slot 0 is the deleting destructor that calls it).
Measured for the 11 (2026-12-19): both PDBs flag ~CCameraManagerDef, ~CSoundDef and the nine ~CSpecialAbilities*Def compgen=1
(~CThingBaseDef too; ~CDefClassBase is compgen=0, and its retail body 0x00430300 is the one that stores a vptr); no retail body stores
its own vftable. Scope: destructors only. Other home changes (an in-class body moved to a header, a home made thin) stay rule 3, and
the ~233 held vftable-slot ??_G rows keep their own hold.

**Extended to copy constructors (owner, 2026-12-22).** Asked whether copy constructors may land in compiler-generated form under the same
conditions, the owner answered: "if retail did it that way, then we can allow copy constructors to land in compiler generated form". So the
four conditions above hold for a copy constructor too, per row: (1) the PDB type record lists the constructor `(const T&)` as
compiler-generated; (2) the retail bytes are a memberwise copy, and a vftable store is allowed only as the compiler's own (a polymorphic
class's implicit copy constructor stores its vptr, so the store alone does not disqualify it, unlike a destructor); (3) and (4) as above.
A user-declared copy constructor never qualifies, and copy assignment is not covered. Read the flag with
`link_first/coordinator/tpi_flags.py '<class regex>' <pdb>`. Measured 2026-12-22, compiler-generated in Ego_r.pdb and FableWin.pdb:
0x00592D97 CFadeInFadeOutBase (its default constructor and destructor are user-declared), 0x009F69B0 CInputEventPackage, 0x00F28BA0
CHeroSoulsWaveDef, 0x006EFF60 CDefendingCombatantInfo::CProng.

**Five reverb rows by name, with the sound library's debug records as proof (owner, 2026-12-22, asked and answered in account B's session).**
Asked "Should these five reverb functions land in compiler-generated form, with the library's debug version as proof?", the owner answered:
"Allow all five". The five are 0x00C69870 (destructor) and 0x00C69880, 0x00C698D0, 0x00C6A280, 0x00C75530 (default constructors). For them the
type records of the GameCODA debug library (`CODAApiDbg.lib`, `FloatReverbEngine.obj`) take the place of the PDB flag in condition 1 and of the
PDB spelling in condition 4, because no PDB has these classes; the row and the kit cite the record. Conditions 2 (retail bytes: only what the
compiler's own form stores) and 3 (match) stay. The answer covers these five rows only: any other default constructor, and any other row
that would use this library as its proof, needs a new question to the owner.

**Four libpk item destructors by name (owner, 2026-12-23).** Asked "Do you want to allow the compiler-generated form for all four functions, 0x00C202F0, 0x00C1FEA0, 0x00C1FEF0 and
0x00C1F540, or only for 0x00C202F0?", the owner answered: "you can allow the compiler generated. from what you said that is most likely how retail did it". The four are ~CNamedItem,
~CHashedItem, ~CKeyedItem and ~CSingleItemTable. libpk has no PDB and no debug library, so the proof is the exe: none of the four stores its own class table, only those of the base and of
the member (0x012B3420, 0x012B3444). For 0x00C202F0 this settles the form: it calls the string destructor before those stores, and a written-out body stores its own table first (80 bytes, retail 74).
For the other three it only fits. In addition one source without declared destructors gives the four functions and the deleting destructors that call them. Conditions: each function matches retail in
the gate, the landed copies are compared with the home, and a function that does not match stays written out. The answer covers these four addresses only.

**Nine more libpk item destructors by name (owner, 2026-12-23).** Asked "may the nine cleanup functions (destructors) be left to the compiler, like the four you already allowed?", the
owner answered: "if the nine did it that way in retail then we do it that way for our code". The nine: 0x00C1FF20, 0x00C1FF90, 0x00C20000, 0x00C1F550, 0x00C1F5A0, 0x00C1F5F0,
0x00C200D0, 0x00C20150, 0x00C201D0. The condition is met, read from Fable.exe: each stores only the base class's table 0x012B3420 and never its own; the written-out form keeps its own
store and gives 73 bytes instead of 67, and 95 instead of 83. The conditions of the four hold for them too. This is a decision by name: another destructor needs the same proof and a question to the owner.

**Six sound mixer functions by name (owner, 2026-12-25, asked and answered in account A's session).** Asked "Do you confirm that the six sound mixer functions 0x00C3EFA0, 0x00C3F030, 0x00C3F660,
0x00C3F680, 0x00C3F7B0 and 0x00C3F7F0 may be left to the compiler to write?", the owner answered: "Confirm all six". They are the default constructors (0x00C3EFA0, 0x00C3F660, 0x00C3F7B0) and the
destructors (0x00C3F030, 0x00C3F680, 0x00C3F7F0) of CSalMixerLimiter, CSalMixerLimiterMMX and CSalMixerLimiterSSE2. For the destructors the exe is the proof: none stores its own class table, two are a
bare jump (5 bytes; the written-out form has 11), the base class's has 92 bytes (written out 98; both compiled by account A). For the constructors the bytes are the same in both forms; the proof is the type
records of the GameCODA debug library (`CODAApiDbg.lib`), as for the five reverb rows: attribute 0x103 with the compiler's bit, where CSalMixer's written ones have 0x3 (read by account C, account A has no
copy of the library). The row and the kit cite the record; conditions 2 and 3 of the reverb rows stay. The answer covers these six addresses only.

**~pair without a PDB record, 0x00A3F470 (open, no permission; 2026-12-24).** The four conditions above do not cover it: the class has no record in any PDB. The owner's words of 2026-12-24 in account B's session, "No decision
needed", were an answer to what B had told them about the need of a decision, not a permission (the owner said so the same night). So the row keeps its present name, and no kit gives it, or another ~pair without a PDB record,
the compiler-generated name. Nothing waits for it. Whoever finds a caller or a holding class that proves both element types hands the proof to account A; only then A puts one question to the owner, with that proof.

**Used `??_G` copies (tools, 2026-12-24).** A class table names the weak `??_E`, and the linker follows it to the `??_G` copy: such a copy is USED. `used_copies_scan.py` and `used_copies_refs.py` count it since today, and step 5 of the gate looks its home up through Fable.exe's class table (`pk_all.py --class-tables`). Lists made before today (`USED_COPIES.tsv`, `CURE_TABLE.tsv`, `link_order_first.tsv` column name_used) leave it out: no `??_G` or `??_E` copy is "unused" on their word. New values in the scan's output: home `-` with result `not looked up` (a used copy whose home nobody knows: find it, do not skip it), behaviour `class table`.

## 2026-12-19 night owner decision: rule 3 home changes approved at scale (pilot closed at 19 homes)
**Status (2026-12-20, CONFIRMED for two shapes):** verification at ee6c74d765 (lane_tools/link_first/coordinator/resume2/r3v_evidence/): 17 rule 3 homes, 51 copies all comdat_cmp IDENTICAL, 0 LNK2005 on home symbols in a link without /FORCE:MULTIPLE, helpers removed by /OPT:REF. CONFIRMED at scale: (a) inline + address-of scaffolding helper in the row (10 homes) and (b) the body in a guarded header opt-in + helper (4 homes). The in-class / registration-unit form with no helper (homes 1 and 19) and the Option S thin form (home 4) are allowed too, but each producer's first three kits of those forms go to main for a look before queueing. The shape list in point 1 below was written before this check and named the forms loosely; this paragraph replaces it. ship.sh stops a home-change kit unless step 6b reads every new-self definer as an identical pick-any copy and the README lists the homes. gthin stays on its five-home mini-pilot. Earlier text: **Status: PENDING coordinator verification** (owner, after this was written: "Just be sure before you apply the rule"). No home-change kit outside the granted pilot slots gates until main sends "RULE 3 CONFIRMED". Before confirming, main must:
(i) land the 9 granted pilot homes (2, 7, 12-18) as ordinary kits and check each one's shape;
(ii) re-grade every pilot home and every copy and caller row at HEAD after the census;
(iii) classify each landed home's shape from its stage diff; homes 5-6 are explicit instantiations and are not evidence;
(iv) link home, copy and caller objects without /FORCE:MULTIPLE (zero LNK2005, callers bound to the home).
**Scope limit, binding even after confirmation:** a home change may retire only copies that comdat_cmp reads IDENTICAL to the home (selection, bytes, relocation names), as every pilot copy was. A copy that differs from the retail target is the owner's "different classes, differing -> each class's own version" case: find its own address and name, never collapse it into the home.
**Unused copies (owner, 2026-12-23).** Asked "Do you want to allow B's opinion list kit to land with those three unused copies left in `0x00684610`?", with the limit "copies that nothing uses, that the
kit doesn't change, and that do the same thing", the owner answered "Allow unused copies". So a rule 3 home change may leave a differing copy in a landed object when all of this holds: (a) nothing in that
object refers to it, by the gate's own reading (step 6b lists it as a pre-existing outside copy); (b) it stands there at HEAD under exactly the home's new name and the kit leaves it unchanged; if the row includes a
header the kit edits, the whole object is compared before and after; (c) it runs the same body as the home, shown per copy; (d) the home comes first in link order; (e) removing it was tried and breaks the row. The kit lists
the copies in DIFFCOPY_OK.txt, main reads them and ships with SHIP_UNUSED_OK=1. A differing copy that code uses is not covered: it needs its own question.
(B_REFPAIRS_1, landed 2026-12-23 as 6f23dbd018, left eleven differing copies that code does use beside homes that became pick-any. Main accepted them without asking the owner, who has been told. They go into the check of the differing copies.)
Owner: "What if we consider it a 19 pilot instead of 20 and try it now", then "If you believe the 9 are enough to prove it, then approve".
Evidence: 10 of the 19 pilot homes landed (1 0x004AB000, 3 0x00660848, 4 0x00658301, 5 0x00F06370, 6 0x00D9D8F0, 8 0x0056A860,
9 0x0056A880, 10 0x00639B70, 11 0x0048DA30, 19 0x004AA8B0), every one through the full gate. No later fix or revert touched any of them.
Slot 20 is dropped. Homes 2, 7 and 12-18 land as ordinary kits.
1. **Approved shapes**, now allowed without a pilot slot:
   - the inline + address-of scaffolding pick-any home (r16 / ET_1 form, homes 8-11 and 19);
   - the Option S thin home (home 4);
   - the PeekTC / selection-fix home forms (homes 1 and 3).
   Rule 3 in the 2026-12-18 section ("pilot on 20 homes first") is closed.
2. **Not yet approved: gthin**, a ??_G / vector deleting destructor home made thin (CX1's ~233 vftable-slot ??_G rows and the dtor survey).
   No pilot home had that shape. It gets a mini-pilot of 5 homes in CX1d's lane, then main rules on the rest.
   **Ruling of main (2026-12-23, written down here for the first time; account B's notes have it since 2026-12-22 14:51 UTC):** a hand-built thin row of a scalar deleting destructor (??_G) is allowed without a
   question when all of this is shown in the kit's README: (1) the class name comes from two PDBs or is a landed descriptive one; (2) the row's address stands in the destructor slot of that class's table
   and nowhere else in Fable.exe; (3) the function calls that class's destructor or has it expanded; (4) the row only includes a landed or kit row whose object stores the class table, and that
   object emits the function with retail's bytes. The full gate and Option S (parent first) stay as they are. The mass conversion of the family (`--gthin`, about 230 rows) stays held.
3. **Guardrails, unchanged by scale:**
   - every home change passes the full gate on its own (leaf byte- and relocation-identical, 6b strongdef and reloc_identity clean, row
     link without LNK2005), and stays plain portable C++ (no __asm / naked / _emit, no new volatile);
   - every kit lists its home changes in README (address, class, form, copies retired);
   - a shape that fails the gate on two homes in a row stops for that family and goes to main with the residue;
   - explicit template instantiations from a shared header stay outside rule 3, as before.

## 2026-12-19 night advisor ruling R4b: a differing pick-any caller copy against a pick-any home becomes a declaration (extends rule 4)
Case (LF6, LF2_CPTRCTOR_1 / LF6_CPTRCTOR_2): a caller emits its own pick-any copy of a header-inline function (CCountedPointer ctor)
whose bytes differ from the home (65 against 62 bytes). Retail calls the function out of line. Rule 4's "pick-any against pick-any stays as
it is" was written for identical copies, which are harmless. A differing copy of the same spelling is a link breaker (the linker may keep
either body). The caller may switch the copy off with a guarded opt-in before its header include (e.g. FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR),
so the header declares instead of defines, in the same kit as the home. This is a declaration edit, not a rule 3 home change.
Conditions, per caller (all must hold, else the row stays held):
1. The caller's retail call target, from its census reference, is the home's address. This separates the case from "different classes, differing
   -> each class's own version".
2. The caller's leaf is byte- and relocation-identical before and after (leafeq).
3. The object diff, HEAD against new: exactly that one COMDAT leaves, exactly that spelling becomes undefined, and every other section is equal.
   The opt-in is class-wide, so this check guards the other instantiations.
4. Gate step 6b afterwards shows every remaining definer of the spelling IDENTICAL to the home, and the row link shows 0 LNK2005.
5. The README lists each caller edit (caller, spelling, home, copy size against retail size) and gives the cause of the size difference in one line.
Tools: a private respell_batch copy may accept a no-pair caller edit, only for rows in an explicit kit list (caller, symbol, home); its patch goes
back to main. land_check.sh stays unmodified. The home is never made a strong specialization only to satisfy --decl. Pilot: LF6's six rows
(0x0065E1DB, 0x0065E29D, 0x0041956C, 0x0065E198, 0x0065E2E0, 0x0056C880); scale after the pilot lands.

## 2026-12-20 rulings during the link-first resume (coordinator and advisor)
- **Alignment debt, ruling A (coordinator, LF4_DELDATA_1).** leafeq.py --retail-addr (R1c) cannot accept HEAD align 1 -> new align 16
  (every address is a multiple of 1). A row that only carries an inherited `#pragma optimize("s")` keeps it, with an Inline-budget line
  "kept from HEAD (alignment debt, R1c cannot prove 1->16)", and the kit README lists it as alignment debt. Follow-up (a gate change, advisor
  review first): accept 1 -> 16 only with evidence of the row's own alignment (retail start 16-aligned and >=1 byte of 0xCC padding before it).
  Trailing 0xCC after the function proves only the next function's alignment.
- **R4b amendment (coordinator, LF6_CPCALL_1).** Condition 3 reads "only the copy, plus pick-any COMDATs that nothing but the copy referenced,
  leave". Each departed helper is listed (caller, symbol, size), must be selection 2, and gate 6b must still show every remaining definer of the
  helper spellings IDENTICAL to their homes. A strong helper, or one referenced elsewhere in the object, stops the kit.
- **R4b via (advisor, LF6_STRIKE_1).** Condition 1 may be met through one intermediate copy. The caller's census names the home H1. The
  caller's copy of H1 is comdat_cmp IDENTICAL to H1, relocation names included. H1's own census pair for the target spelling names the home H2.
  The copy of H2 may then become a declaration under R4b conditions 2-5. One hop only. The same rule covers copies reached only through another
  copy (0x008DB030 pilot, low priority).
- **Identical-copy edits (advisor, LF6_ISALIVE_1).** A caller opt-in that makes its pick-any copies identical to the home (leaf unchanged) is an
  ordinary edit. The proof is the unmodified gate's step 6b reading IDENTICAL against the landed home object; reloc-masked equality or a byte
  check against Fable.exe is supporting evidence only.
- **Fitted text pilot (advisor, CX1_CPTR_2, 0x0067FC10).** A speed-form CCountedPointer<T>::Reset whose ReleaseData home is size-form
  (0x0044F3B2): an explicit instantiation emits a differing 53-byte ReleaseData copy that the leaf does not use. Accepting that copy is
  rejected, because a link-first kit must not add a differing definer of a proven spelling. Allowed as a one-row pilot: a guarded, default-off
  opt-in that writes the release inline in Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_OWN_RELEASE). The comment and README say the text is
  fitted and that retail most likely wrote the plain call. No other includer's object may change. Before a second use, the count of Resets with
  this shape goes to main. A same-TU form with ReleaseData in size mode and Reset at speed is tried first; if both grade EQ it replaces the
  fitted text.
- **Contested PKCTRList<CEvent> destructor (advisor, CX1_PKLIST_2).** Two addresses claim `??1?$PKCTRList@UCEvent@@@@UAE@XZ`.
  - **0x00C15150 has the evidence.** The abstract vftable 0x012B2848 holds it: slot 4 is 0x00C15270, which calls it; slot 11 is the landed GetFirst 0x00C15220; and the ctor 0x00C15180 stores the table.
  - **0x00C2CD90 is the weaker claim.** It landed 2026-12-08 under that spelling on the evidence of one unwind funclet (0x012139E3, in the CEventScript ctor 0x00C2CBD0). Its body is byte-identical to ~CTypedListBase.
  - **Ruling (a): hold the CEvent instance until the libpk hierarchy pass.** No made-up derived-list name goes on 0x00C2CD90.
  - **0x00C2CD90 is contested.** It joins the libpk hold family as the 41st destructor, gets a NAME_FIXES line leaving the spelling, and never counts as agree_pdb.
  - **Check before the hierarchy pass.** Report which vftable 0x00C15150 and 0x00C2CD90 each store, and which ctor stores the same table. Look the spelling up in the PDB name sets and the symbol map.
    - If 0x00C2CD90 stores a distinct table that has a ctor, the derived class is proven from evidence. The CEvent kit then lands with 0x00C2CD90, its funclet and the CEventScript ctor respelt in the same kit.
  - **Sweep.** Every landed `??1?$PKCTRList@` row whose name rests only on a funclet (PKLIST_1/3/4/5 and the trimmed PKLIST_2) gets the same hold and contested mark, unless a vftable slot backs it.
- **gthin pilot result (advisor, CX1_GTHIN_1).** The five-home pilot failed on homes the route was never built for: their grow selves are stand-ins and their ctor models declare no `virtual ~C()`.
  - Four fail leafeq. Each home's ??_G calls ??1CParentDefClassBase where retail calls ~C, because the HEAD ctor rows model their vectors as local structs with no destructor.
  - 0045728b gains a differing copy of ??0CDefString.
  - **The five stay held**, with that reason on their hold lines.
  - **No new route for an amended form, and no excuse for a differing home-debt copy.** A second object may not gain a differing copy of a proven spelling (the CPTR_2 ruling).
  - **Before any ruling on the 230 slot-??_G holds:** count how many meet both preconditions of the unmodified `--gthin` route (the census self is already ??_G, and the home object equals HEAD except for its ??_G COMDAT). If enough do, re-pilot five of those. If few do, the family stays held, and the count is the reason.
  - **The real finding is an ordinary model-port kit.** Four landed ctor rows model their vectors as destructor-less local structs. Fixing that goes through the normal gate, with a shared header first where one is missing (004570d3).
  - A reached no-home ??_G copy is not solved by a thin row outside this ruling.
- **Unreached no-home header copies (coordinator, LF5_HITEV_1).** When a header inline body emits a pick-any COMDAT that has no retail address and that the gate lists as no-home and unreached, the kit leaves it alone. It is not a rule 3 home. If a later row reaches that copy (it shows as booked or graded), it becomes a home question for main.
- **Implicit-destructor harness homes (coordinator).** The owner's 2026-12-19 DEFDTOR harness form may serve as a rule 3 home's helper. A destructor's address cannot be taken, so its README names the harness as a scaffolding helper that references only the home. The first such kits are reviewed by main: LF6_SPLINE_1, 0x00B22EE0, kit 1 of 3; CX1_PPBASE_1, form (b), a header opt-in inline virtual dtor plus the harness. PPBASE_1 also needs:
  - retail evidence that the dtor was inline (the ??1 uncalled, the vptr store expanded in each ??_G);
  - every copy comdat_cmp IDENTICAL, selection aside;
  - the 4b line "kit rows only".
- **Stand-in families with many definers (coordinator, LF7 Compare_00411570).** Scale family by family. Each kit takes every definer and every declarer in its family, with an X_caller respell line per declarer, so no declarer is left unresolved.
  - A row that does not grade stays on the stand-in.
  - Only the kit that moves the stand-in's last definer writes "link items cleared". Earlier kits read "renamed / definers reduced".
  - Rows with local CBasicString / CCharString models take fable_string.h, not a new local model.
- **CSpawnedFuncBase ctor home (coordinator, LF7, 0x00CDD450 / 0x00CE1110 / 0x00CE1200).** One 3-row kit:
  - the ctor body goes in a new guarded, off-by-default opt-in on the shared CSpawnedFuncBase header, not row text, so every copy compiles from one text (as with CHUNKSAVE_1's shared model);
  - the two homes respell their callee to the PDB spelling ??0CSuspendableProcessMicrothread@@IAE@_NJM@Z;
  - 0x00A44740 is listed as still unresolved;
  - kit 1 of 3 of the no-helper shape for LF7, reviewed by main before queueing.
- **CCharString compare layering, Compare family C (advisor, LF7).** Five rows (0x008D19A0 0x008D1FD0 0x008D2BB0 0x008D2D90 0x008D2F80) grade DIFFER by a two-load swap. The cause is the header's two-layer CCharString::operator== -> CBasicString<char>::operator==; one flat layer grades. A new fitted EQ_FLAT opt-in for five rows is not allowed yet.
  - (1) The clean rows ship now as "definers reduced". The stand-in stays.
  - (2) Read CCharString's operator== overloads in the PDB type records. If CCharString declares no operator==(const CCharString&) of its own, the header's wrapper layer is the invented part, and the fix goes there (a header correction through the normal includer gate), not into a fitted opt-in.
  - (3) On one failing row, first try spellings that are not fitted: CBasicString<char> operands, the const char* overload, !(a != b). Say what differs in source between the bodied clean row 0x008D29C0 and the five.
  - (4) No opt-ins per family. Send one table over all 34 definers: grades nested / needs flat / neither.
  - (5) Only if (2) and (3) both fail may EQ_FLAT come, on the CPTR_2 terms: one row, off by default, marked fitted in header and README, and the count to main before a second use.
- **Compare family C follow-up (coordinator, LF7).**
  - Check (2) found that retail's nested layer is real. FableWin.pdb has ??8CCharString@@QBE_NABV0@@Z at 0x018D4500 calling the CBasicString operator==; Ego_r inlines it.
  - Check (3) failed: the alternative spellings tried still DIFFER.
  - So item (5) applies: EQ_FLAT is allowed as a one-row fitted pilot, after one non-fitted try on 0x008D19A0. That try is the out-of-line originator test, used only if retail's bytes show the out-of-line call.
  - Count table over the 34 definers:
    - 12 grade nested (COMPARE_1/2/3 take them, 34 -> 22 definers);
    - 5 need flat;
    - 17 neither: family A uses an inline operator< over Compare; family D's script rows DIFFER; B and E rows need hand ports.
  - Family A: a guarded opt-in that makes CBasicString<char>::operator< an inline body may be proposed, with retail evidence (the out-of-line COMDAT 0x00429950 versus the inlined sites). That is ordinary inline-function behaviour, not fitted text.
- **CScriptThing dtor text (coordinator, LF7 ctor kit).** The CSpawnedFuncBase ctor kit grows to 4 rows.
  - 0x004AB170's row-text `inline ~CScriptThing() {}` moves into a guarded, off-by-default header opt-in, so every ??_GCScriptThing / ~CScriptThing copy compiles from one text.
  - 0x004AB170's object stays objeq.
  - If a 5th row or another new opt-in is needed, the kit is held rather than grown.
- **Compare family A held (coordinator, LF7).** With the approved LESS_VIA_COMPARE opt-in, the 7 _Rb_tree rows grade RELOCATION_MATCH. But their `#pragma optimize("s")` TUs emit /Os pick-any copies of proven spellings that differ from the homes:
  - Compare: 37 bytes against the home's 40;
  - ??M?$CBasicString@D@@QBE_NABV0@@Z;
  - ??MCCharString;
  - less<CCharString>;
  - _M_create_node.
  Compare's copy is reached from the leaf, so this is R4b's differing-copy case and stops the family. The opt-in patch is not landed for them. HEAD avoided it only through made-up local names.
- **Size-optimised TUs, the end-of-TU restore (advisor, LF8, 0x00CBF9DE).**
  - **The problem.** In a `#pragma optimize("s")` TU, implicit template COMDATs compile at the TU's final optimize state. They then differ from their /O2 homes (Compare, ??8 PBD, operator<).
  - **One-row pilot.** On 0x00CBF9DE only, a final `#pragma optimize("", on)` is allowed as commented scaffolding. Conditions:
    - leafeq PASS, and the leaf's section alignment is unchanged from HEAD;
    - every copy with a retail home reads comdat_cmp IDENTICAL;
    - pk_all shows 0 NEQ gained;
    - the README lists every COMDAT whose optimize state changed.
  - **Compare family A does not follow.** Its leaves may be template instances moved by the restore. Test one row and report its leaf grade before any proposal.
- **Booking a leaf-reached no-home ??_G (advisor, LF7_CTORHOME_1).** Allowed on the CX1_PPBASE_1 precedent, but a NOHOME_EQ grade alone is not enough, because it masks relocations.
  - Each booked ??_G copy must name the same destructor as the row at its address binds.
  - If a name differs, the kit stops. If both names match, it is not the gthin shape.
- **A differing definer of a new self (coordinator, LF6_CPCALL_2).** The kit may land when the differing copy is pre-existing, unreferenced, outside the kit's include closure, and its bytes run the same body.
  - Example: 0x00636E90's copy differs only in naming the deleter by a made-up spelling of the same retail address.
  - The README names it, and a follow-up kit makes it identical (LF6_CPPLAYER_1).
  - Main's ship check stops any kit whose 6b reads "N define the self: M identical" with M < N until main has read the copy.
- **Mis-named ??_G rows with an RTTI slot (coordinator, LF8, the CEventBase rows).** Eleven landed rows hold the self ??_GCEventBase@@UAEPAXI@Z, but each is slot 0 of its own NEntityEvents::CEvent* derived vftable (rebuild/manifest/rtti-vtables-full.tsv). Only 0x0057A502 is CEventBase's own ??_G.
  - **Never widen a self to more addresses.** Doing so breaks one address, one name.
  - **Each row takes its own derived class's ??_G spelling**, from the RTTI type descriptor, on the shared headers. The existing scaffolding that constructs the class stays (the form at HEAD, renamed), so this is not the gthin shape.
  - **Tracker:** the tracker reads such rows as agree_std, which is wrong. They move to agree_pdb only where a PDB set has the derived spelling, else to agree_descriptive with an RTTI basis.
- **inline_depth construction scaffold (coordinator, LF7_CTORHOME_1, kit 1 of 3 of the unit / no-helper form).** A `#pragma inline_depth(0)` ... `#pragma inline_depth()` pair around a home's construction scaffold, which keeps the scaffold from inlining the home's ctor, counts as scaffolding on the terms of the address-of helper.
  - It wraps the scaffold only, never the leaf.
  - It carries a row comment.
  - The row stays LEAFEQ / OBJEQ.
  - Main is told before each further kit uses it.
- **Header-only kits (coordinator, CX1e).** An edit to a header that already has includers lands only through the gate, as a header-only kit (4b "N includers, 0 differ"), never as a bare coordinator commit. A brand-new header with no includers may be committed alone (engine/CBaseList.h, ef067316bb).
- **Differing pre-existing definer extension (coordinator, LF8_EVTGDEL_1).** The CPCALL_2 rule also covers this case: the differing copy was the only definer of the spelling at HEAD, it is unreferenced, and it sits outside the kit's include closure. The kit then adds the correct body beside it, so the link gets no worse, even though the copy's code differs. Example: 0x008643A0's ??_G calls an out-of-line ~D that retail inlines.
  - The README names the copy.
  - The follow-up that moves its row onto the shared model is listed.
  - Main reads it before shipping (SHIP_DIFFCOPY_OK).
- **Dropped stand-in definition without a respell pair (advisor, LF11_GSTMGR_1 pilot).** A row edit that only removes a strong stand-in
  definition (here ??0CGameScriptThing@@AAE@AAVCWorld@@@Z in 0x008D4740), because another row of the same kit takes that symbol as its real self,
  may pass respell_batch through an explicit `DROPDEF.tsv` (row, dropped symbol, new home), as a one-kit pilot. Conditions:
  - The new home is in the same kit.
  - 6b shows exactly one strong definer of the dropped symbol afterwards.
  - The vtable is not exempted from comparison; it passes vtgate2 / vtcmp against its home.
  - leafeq passes, and rest_equal holds except for the dropped definition and the pick-any copies that only the stand-in referenced.
  - The tool patch comes back to the coordinator.
  - The row counts toward the inline-dtor+harness first-3 review.
- **Port that reaches a made-up ??_G home (advisor, LF11_MMSCALL_1).** If a port makes a ??_G copy match a retail slot whose landed row
  still carries a made-up free-function name (0x007223B0 ?CTCHeroMorph_scalar_deleting_destructor@@...), hold the port. Its predecessor is a
  separate kit that respells that slot to the derived ??_G / ??1 names under the mis-named-??_G ruling. Never book against the made-up name.
- **Anonymous-namespace filter types (advisor, LF10_GETEVENT_1; corrected the same day).** The 2026-11-20 rule stands: per-TU `?A0x<hash>`
  parts are one spelling, compared with the hash stripped. A filter type's class key comes from its PDB mangled letter (U = struct,
  V = class), per type; a mismatch is a real misspelling. The six GetEvent rows (008d48f0 / 49b0 / 4a90 / 4b50 / 4c10 / 4e30; callers 0x008D1130 / 1330 / 1440 / 17B0)
  do not land with caller retypes: a home and its caller get different per-unit hashes, so they would define different symbols in a real
  link. They wait for the body-visible form and their own proposal.
- **Body-visible member template (advisor, LF12_GETEVENT_2 one-kit pilot).** Where a caller's leaf matches retail only with the callee body
  visible (escape analysis changes the frame), the body may live in one shared guarded `.inl` that the homes and the caller all include, so
  the caller's pick-any copies are the homes' own text. Conditions:
  - The `.inl` is inert without its opt-in (`#ifdef`, never `#error`) and is committed alone by main as a brand-new header.
  - The kit adds no new class model.
  - Every COMDAT the objects gain or change is identical to its home or has no home; 6b shows 0 clashes.
  - Any CEventBase vtable / ??_G copy is vtcmp-identical to the home.
  - The rows already share flags and pragma state at HEAD (no row-device pragma to force it).
  - 4b: 0 includers differ outside the kit, `__LINE__` asserts are pinned.
  - Names carry their PDB set.
  - It counts as first of its form for the first-3 review.
- **GSTMGR_1 four-row form (advisor, record only).** The DROPDEF pilot may cover four rows (adding 0x008D4720). Prefer porting
  0x008CFF60's real body onto engine/CGameScriptThing.h, so one unit emits the ctor, ??_G and ??1, over a scaffold in the include-only row.
  vtgate2 must read OK on the new object (HEAD reading BAD is not a pass), and any NEQ_AMBIG copy gained stops it.- **Event ctor units emit the derived deleting destructors (advisor, LF12_EVTCTOR_1).** 0x00811EC0 / 0x00811EF0 take ??_GCEventKilledCreature /
  ??_GCEventPerformedSpecialAbility (mis-named-??_G ruling); their ctor rows 0x00811190 / 0x008111F0 move onto the shared headers. Same
  form as EVTGDEL / EVTBASE. Conditions:
  - The GetType slot selves equal the new declarations' spelling, or are retyped in the kit.
  - No row still binds the global ??_GCEventBase@@UAEPAXI@Z once its last two definers leave.
  - The MakeOne scaffold sits in an anonymous namespace (no strong ?MakeOne@@YAPAXXZ).
  - The new header opt-in is mutually exclusive with PASS31 by #if order.
  - Differing copies outside the kit fall under the differing-definer rule.
  - Event-header kits are built one at a time.
- **Last definers of a made-up global spelling (advisor, LF12_EVTCTOR_1 / LF12_EVTGDEL_2).** When a kit would remove the last retail
  addresses of a made-up global spelling (here ??_GCEventBase@@UAEPAXI@Z) while landed rows outside it still define it through their own
  vtables, those rows go first, in a precursor kit of the same form (mis-named-??_G ruling, EVTBASE form). The dependent kit stays held
  until then, and gate step 3d is never waived in advance. Conditions:
  - Size the precursor once, from the census cache and link_probe2: every definer and binder of the spelling and its ??_7 / ??1 companions.
  - New class headers only where no definition exists under any filename. Members come from the PDB layouts, and main commits them alone.
  - No row binds a CEventBase_Derived_<addr> spelling afterwards.
  - A row whose retail ??_G is not the trivial shape gets its own kit or is held, with no fitting.
  - Scope of "every definer and binder" (advisor, LF13 on EVTGDEL_2): it means every row tied to the retail address whose last home leaves
    (here 0x0124F2C4), not every user of the same spelling at another address. Rows binding the spelling elsewhere (eight FireCDispatcher
    rows at 0x01231710) become a named follow-up. The binder count uses current-sha census entries only, after FINAL_OK.
- **CCodaSource unit (advisor, CX1g CODASRC_1).** Order: CX1_CODASRCHDR_1 (header-only), then CX1_CODASRC_1.
  - The vtable's slot-0 ??_G 0x00C3CFC0 joins CODASRC_1 after a probe shows the header's ??_GCCodaSource equals retail (48 bytes, call to
    0x00C3CF40, CodaFree relocation). If it differs, CODASRC_1 is held whole. The class is abstract, so the row shares a unit that already
    emits the vtable (the include-row form). This is a one-row grant, not a reopening of gthin.
  - Slots whose retype needs a port family (SetLPFilter / SetEQFilter / Release) may stay LEFT (b) with NAME_FIXES lines. The cap counts net
    unresolved names, not slots: three slots named, no fourth. Release swaps an already-unresolved spelling (proven by the link_probe2 line).
    Reinterpret-cast ports onto row-local classes are fitted text and are refused.
    Header inline text comes from the SDK's shipped headers where they have it. A form chosen because it fits goes to main first.
    Rename-only slots are retyped in the kit, and vtgate2 checks all nine slots, pure ones included.
  - The SDK's pick-any slot bodies (Is3D / IsCreated) become inline under a default-off opt-in, with every copy identical in 6b. This is a
    new home form and counts as first of its form.
  - The 68-row CAudioObject -> CCodaSource family port is not started by default. Only the slice that closes the two LEFT spellings comes
    next; the rest is a follow-up ranked against the open list.
  - Amendment (advisor, LF13): no new `.inl` is needed for GetEvent. The landed opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY in
    engine/CTCEntityEvents.h (NF67) already holds the shared body, used by six rows, so it is a landed form and needs no first-of-form review.
    LF12_GETEVENT_2 is one kit of three rows (homes 0x008D47A0 / 0x008D4840 and caller 0x008D0FB0; the homes never ship alone). It adds three
    default-off opt-ins:
    - GETEVENT_BODY_TYPED: the README cites the PDB sets showing the filters instantiated on E*, and each instantiation is compiled under one
      branch in every unit.
    - HitBase.h CANONICAL_BASE, exclusive with PASS26 by #if order.
    - EventFilters.h FRAME_FILTERS_INLINE, valid only if no landed object defines those operator() out of line (symbol map and census cache).
    4b shows 0 includers differ, including the four GETEVENT_BODY users in B's band.
- **Inline-dtor header opt-in + DEFDTOR harness home: confirmed (coordinator, after kit 3 of 3).** PPBASE_1, CODAQ_1 and CODASRC_1 each
  passed with the five review items (retail evidence the destructor is inline, 6b all identical, comdat_cmp of every copy, 4b kit rows only,
  Homes line). Later kits of this form still carry the five items in their README but no longer need main's first-3 review.
- **Option S include rows for an abstract class's in-class slot bodies (first of its form, CX1_CODASRC_1).** Slot bodies and the ??_G
  of an abstract class may be include rows of the unit that emits its vtable. The rows have no code of their own, take that unit's flags
  through CATALOG_EDITS, and every copy is identical in 6b. The next two kits of this form get main's review.
- **CCodaSource::Release slice (advisor, CX1g scope note).** Built leaf-first, one callee per kit, each gated at a HEAD that holds the one
  before:
  1. DecRefCount (0x00C3C5F0)
  2. SetNotPlaying (0x00C436C0)
  3. ReleaseVoice (0x00C4D070)
  4. the Release port (0x00C44170), which closes the LEFT slot
  For 0x00C3C5F0, the method name DecRefCount is best evidence (five call sites match the SDK's; one source, descriptive line saying the
  body differs). The class scope is decided by three checks: the SDK Debug CodeView layouts, the retail increment counterpart's `this`,
  and the landed buffer header's +0xC. No cast views; if the checks disagree, it comes back to main. Binders are recounted from
  current-sha census entries after FINAL_OK. Net unresolved names never rise, and LEFT (b) is only for a binder that needs a full
  CAudioObject port. The data aliases 0x0143BB5C / 0x0143BB70 stay out, and no kit adds a spelling for them.
- **Differing-definer rule, referenced copies (advisor, LF14_FIRESPAWN_1).** Pre-existing outside copies that are referenced from their own
  unit's .rdata (each unit's vtable copy names its own pick-any COMDAT) may stay when: they were the only definers of the spelling at HEAD;
  the kit adds the correct home; main reads OUTSIDE_COPIES and a COMDAT_CMP first; the README names every copy; and the kit that makes them
  identical is next in the producer's order. The linker keeps one pick-any copy either way, so the link is no worse.
- **Data relocation with a changed addend (R-B2-1, tool landed 2026-12-20).** A kit may carry DATA_ADDEND.tsv (`old<TAB>new` data spellings).
  Gate step 7d then lets leafeq accept a DIR32 / DIR32NB data relocation whose spelling and addend change together, when:
  - each spelling resolves to one retail address in reloc_bindings (HEAD plus the kit's tree);
  - retail(old) + addend(old) == retail(new) + addend(new);
  - every other byte is equal;
  - the row's step-4 grade is unchanged against HEAD.
  The README cites the new symbol's PDB evidence. Data relocations only: a code target never qualifies.
- **AllocateVoice split and CSalContext slot 2 (advisor, CX1h CODAVOICE_1).** AllocateVoice 0x00C4D240 leaves CODAVOICE_1 for its own kit
  CX1_CODAALLOC_1. The made-up name is not taken before the full search: retail vftable 0x012B5B80 has a slot (2, 0x00C3E330, `jmp 0x00C4D440`)
  that SDK 2.10 lacks.
  - CODAVOICE_1 adds no virtual to CSalContext in engine/CSalPlatform.h; every slot arrives in one edit in CODAALLOC_1, so the header never
    carries a partial vtable. Its README says which kit carries the 0x00C43EC0 retype and DATA_ADDEND.tsv. The LEFT lines for ?GetFree /
    ?PushActive / ?PopFree@CNodePool name CODAALLOC_1 as the kit that retires them, and the net-unresolved cap is re-checked with 2 retired.
  - CODAALLOC_1 first checks: RTTI at 0x012B5B80 (whose table, full slot count); all three PDB name sets for 0x00C3E330, 0x00C4D440,
    0x00C4D4B0; the SDK debug build and any other SDK version on disk for a virtual between ReleaseBufferStream and Release. One address, one
    name: 0x00C4D440 is named on evidence first, slot 2 from it and its `ret N`. Slot 1 (ReleaseBufferStream, SDK order + `ret 4`) and slot 2
    take descriptive_names lines. Slots 1-2 at 0x00C3E320 / 0x00C3E330 sit outside the 0x00C4Dxxx unit (likely in-class inline virtuals):
    expect pick-any homes under rule 3 and say so in the README. Order: after CODAVOICE_1; it holds up CODASNP / CODAREL only if they bind
    0x00C4D240 or a slot.
  - CODALIST_1's `static_cast<CListenerState*>(m_listenerPool.GetFree())` in 0x00C3DDE0 is accepted (landed 0x00C3DA60 precedent; not a
    reinterpret port), provided the CListenerState -> CCodaObject base is already evidenced in the header (SDK text or PDB); if the kit adds it,
    the README cites the SDK text.
  - Slice order: CODAREF, CODALISTHDR, CODALIST, CODAVOICE, CODAALLOC, CODASNP, CODAREL.
- **CSalContext slot 2 name (advisor, CX1i CODAALLOC_1 evidence).** Slot 2 of 0x012B5B80 (0x00C3E330, pure forward to AllocateHw2DVoice,
  called only from the fork branch of CCodaSource::AllocateVoice 0x00C43B30 for remote streaming buffers) takes the made-up name
  `?AllocateHw2DStreamVoice@CSalContext@@UAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z` (SDK Allocate<Kind>Voice style; Hw2D = forward target,
  Stream = the IsStreaming test). Before building, the producer finishes the made-up-name search (retail strings near the fork branch, the FSE
  manifest, any GameCODA SDK header text) and counts the definers / binders of the wrong vtable spellings ??_7CAudioPlatform@@6B@ and
  ??_7CTeleportState_00c3e520@@6B@ (rows outside the kit -> last-definer rule, precursor first). 0x00C4D440 / 0x00C4D4B0 = AllocateHw2DVoice /
  AllocateHw3DVoice and slot 1 = ReleaseBufferStream (SDK name + byte identity, descriptive lines basis sdk). Access letters copy the SDK's
  mangled names (Release is M); slot 2 is U (called from outside the class). Slot 2's descriptive line states the call-site condition, no Win32
  override and the tail-jump; format 0x40 is named from the SDK enum. Table identity rests on constructor vtable stores via VT_ACCEPT (no RTTI).
  0x00C3E320 / 0x00C3E330 are pick-any homes; 6b must read every copy identical. 0x00C43B30 joins only if the net-unresolved cap needs it,
  else a LEFT line names its kit.
- **CSalContext / CSalPlatform vtable precursor (advisor, CX1i check 2).** The wrong ??_7CAudioPlatform@@6B@ / ??_7CTeleportState_00c3e520@@6B@
  spellings have three outside definers (0x00C4D000, 0x00C3E2A0, 0x00C3E520), so CX1_CODASALVT_1 goes first and carries the full-vtable
  header edit (superseding "every slot arrives in one edit in CODAALLOC_1"); CODAALLOC_1 then carries AllocateVoice + the two Hw binders.
  Slice order: CODALIST, CODAVOICE, CODASALVT, CODAALLOC, CODASNP, CODAREL. The slot 2 name stands (check 1 found nothing).
  Before SALVT_1 builds: (1) list the HEAD spelling at every one of the 16 slot addresses (the ported ctors emit both tables); each is
  respelled in the kit or a LEFT line under the net-unresolved cap; (2) slot 2's body references AllocateHw2DVoice: report the counts for
  moving 0x00C4D440's self-respell (with its callers) into SALVT_1 versus a LEFT line naming CODAALLOC_1, and main picks; (3) count callers of
  every member spelled on CAudioPlatform / CTeleportState_00c3e520; each is in the kit or another precursor goes first. Inline slot bodies
  (0x00C3E320, 0x00C3E330, 0x00C3E340..70) are rule-3 pick-any homes and kit rows, 6b identical. Slot 0 prefers the landed inline-dtor form
  and drops the CLandscapeBackgroundPatch label; LEFT only within the cap. Main reads the README before shipping (Option S slot-body form).
  The CListenerState -> CCodaEnvironment rename is a NAME_FIXES / follow-up item, not widened into CODALIST_1.
- **CODASALVT_1 scope (advisor, CX1i counts) and the list ctor/dtor precursor.** Slot 2 takes (b): a LEFT line under the exact SDK-mangled
  ?AllocateHw2DVoice@CSalContext@@QAEH... naming CODAALLOC_1. SALVT_1 (about 19 rows: ctor/dtor 0x00C4D000 / 0x00C3E2A0 / 0x00C3E520,
  ??_G 0x00C3E380 / 0x00C3F360 as Option S include rows of the unit that emits each table in the same retail run (the dtor units), the six
  inline slot homes, both Release rows, CSalPlatform's four Create*Voice, 0x00C3F380 + funclet 0x012151C0) is approved, with two blocking checks:
  every row whose relocation targets 0x012B5B80 / 0x012B5BC0 under any spelling joins (one table, one name); and the COMDAT selection of both
  dtors, slots 1 and 4-7 and both ??_G is read from the SDK objects (pick-any = rule-3 header home, else a strong row; the README cites it).
  Access letters M (Release@CSalContext) / U (Release@CSalPlatform) are copied from SDK symbols. A fork port that fails is reported to main
  before it goes LEFT. Net count is recounted at the HEAD holding CODAVOICE_1. 0x00C4D520 / 0x00C4D5F0 (SDK AllocateSw2D/Sw3DVoice, the last
  rows spelled on CAudioPlatform) go into CODAALLOC_1 or a CODAALLOC_2, not an open follow-up. Main reads the README before shipping.
  CX1_CODALISTCD_1 (advisor, option (i)) goes before SALVT_1: 0x00C3C8A0 / 0x00C3CAA0 become
  ??0 / ??1CCodaObjectList, with ??_G 0x00C3CB00 as an include row if 6b reads identical; the CSalContext ctor/dtor and their funclets are
  retyped as binders only (selves stay for SALVT_1); binders that need an unidentified GameCODA class model go LEFT with no new name.
  Slice order: CODALIST, CODAVOICE, CODALISTCD, CODASALVT, CODAALLOC, CODASNP, CODAREL.
  CODALISTCD_1 blocking checks: every row that references 0x0143BC00 by address (any binder outside the kit keeps 0x01224B80 / 0x0122AE10
  LEFT and no global name lands; a CODA_Buffers name rests on the SDK alone and takes a descriptive line); every row that references the list
  vtable 0x012B586C joins (one table, one name); the source of the name CCodaObjectBase (HEAD header or SDK text, else a made-up class name with
  the full search and the note). The retyped CSalContext ctor/dtor may keep their row-local CAudioPlatform model for one kit: main reads the
  diff before SHIP_LOCALMODEL_OK and the README names SALVT_1 as the kit that retires it.
- **PDB-set names placed by neighbour order (advisor, LF15_RTREEDTOR_1).** A template-instance name present in a PDB name set (FableWin, Ego_r,
  Ego_d carved) is one-PDB proven even when the retail address is chosen by neighbour order between byte-identical bodies: it takes no
  descriptive_names line. The placement doubt lives on the twin's descriptive line (~_Rb_tree), whose basis names both addresses and the order
  evidence. Existing lines of the old form (204 in descriptive_names.tsv, counted against FableWin + Ego_r + Ego_d carved without @std@@; B's
  map rows are agree_descriptive) are removed through the tracker tools after B's batch has landed, never by hand.
- **A self respell ships with every exact-spelling binder (advisor, CX1i CODALIST_1 step-8 stop).** Gate step 8 refuses an address that
  keeps its old spelling because a LEFT binder still references it (two names on one address; an EXPECTED_MOVES line with no status move
  reads MISSING). So a kit that respells a self carries every binder of that self's exact HEAD spelling, as a full row or a binder-only
  retype. LEFT is only for binders on a different spelling that is already unresolved at HEAD. Before gating, the producer lists the binders
  of every respelled self's exact HEAD spelling (curbind.py) and shows each is a kit row. RESIDUAL_OK lines written by the producer are read
  by main at ship; any address still carrying two spellings is listed in the README with the kit that retires it.
  Applied to the CODA slice (amends "one callee per kit"): CX1_CODALIST_1 absorbs CODAVOICE_1 (0x00C4D070, 0x00C3EB00, its hdr.patch and
  LEFT lines; the name CODAVOICE_1 retires) and drops 0x00C3C930 Release + its binder 0x00C4D1F0; CX1_CODALISTCD_1 takes 0x00C3C930 and the
  0x00C4D1F0 retype, and 0x00C3D7D0 (binds ??0CNodePool@@QAE@XZ, the exact old self of 0x00C3C8A0) becomes a binder-only retype there, not
  LEFT. Order: CODALIST, CODALISTCD, CODASALVT, CODAALLOC, CODASNP, CODAREL.
- **Neighbour order against a landed caller's ~_Rb_tree binding (advisor, LF15 note on 0x004AE200).** When neighbour order and a landed
  caller's binding disagree on which byte-identical body is ~map and which ~_Rb_tree, the pair is held, not decided by lean. The producer
  checks (i) both neighbour witnesses (the twin follows the tree ctor, the container dtor follows the container ctor); (ii) which kit landed the
  caller's spelling and on what basis (no PDB set holds a ~_Rb_tree name, so it is never proven); (iii) a probe compiling the caller against the
  STLport header without a declaration-only opt-in, reading which dtor symbol the object references. Order stands when both witnesses hold and
  the probe does not contradict them; the caller is then retyped in the same kit (exact-spelling-binder rule) with a NAME_FIXES line. If the
  probe sides with the caller, it comes back to main. Where order and binding agree (0x007ADB50), the pair builds with its caller.
- **Differing-definer rule, pre-existing copy in a kit row (advisor, LF14_SPAWNCOPY_1).** A copy that already differed from an existing home at
  HEAD, emitted by a row inside the kit, may stay when: comdat_cmp of that COMDAT, HEAD object against kit object, reads IDENTICAL (the kit
  leaves it byte-unchanged); the kit carries a hand comdat_cmp table (home vs copy DIFFERENT pre-existing; HEAD copy vs kit copy IDENTICAL);
  the README and FINDINGS name the copy, what it calls and whether the spelling has a home; and the fix kit is the producer's next kit (up to 6
  attempts, the row's grade kept; on failure, evidence to main, FINDINGS_LOG, coord_followups). The kept-definer input is preferred over a
  callee-line swap; main reads the table and the row diff at ship. Case: 0x00DE6C20's ??_G?$CSpawnedFunc1<CQ_RansomVictimScript,CScriptThing>
  (30 bytes, calls an out-of-line ~CSpawnedFunc1 because its inline_depth(0) scaffolding covers the ctor specialization) vs home 0x00DE8340.
- **Tree-dtor twin placed by the tree's own member run (advisor, LF15 RTREEDTOR_5 proposal).** Where the container dtor follows its container
  ctor but the ~_Rb_tree twin does not follow the tree ctor, the twin may still be placed when a positive witness holds: at least one adjacent
  neighbour is a non-stand-in name (not a stand-in or descriptive guess) of the same _Rb_tree instantiation as the callee (_M_copy, _M_insert,
  insert_unique, equal_range...), listed by address and tracker status; and the PDB sets plus the census show no other container over the same
  tree arguments (a ~multimap / ~set over that tree, or a class whose only member is the map, would inline the same body; a hit goes to main).
  "Elimination" (same body, ~map side decided, no PDB ~_Rb_tree name) is not a basis by itself; such pairs stay held (0x004AD690 pair). The
  basis token is the same as kits 1-4; the note names both addresses, the neighbour addresses and the same-body fact. A landed real-STLport
  caller that binds the twin's ~_Rb_tree spelling (0x00CBFB7D -> 0x007ADB50) is a strong second witness; count it as a cleared link item.
  Main reads the README of the first two kits of this form. Applies to account B's pairs too.
- **split_unknown is not a member-run witness (coordinator, LF15 question; applies the member-run rule as written).** A neighbour whose tracker
  status is split_unknown is neither a non-stand-in nor a proven name, so it does not witness a tree-dtor twin. 0x00792880 / 0x00797C20 stay held
  unless another adjacent neighbour qualifies.
- **Tree-dtor pairs over a stand-in _M_erase callee (advisor, LF16 request).** Where both classic witnesses hold (the twin follows the tree ctor,
  the container dtor follows the PDB-named container ctor), the container ctor fixes the tree arguments, so the stand-in callee is ported as
  STLport _M_erase<that tree> in the same kit as the pair (supersedes "leave the stand-in callees out" for such pairs; option (b) collapses into
  this under the exact-binder rule). Blocking before build: every caller of the callee by address (xrefs, any spelling) with the container it
  operates on (a caller whose member type a PDB layout proves to be a different tree returns the pair to main; the body alone cannot tell
  same-size trivial trees apart); and an ownership check against CX1_owned.txt, reserved.py and B's list. The callee's name is one-pdb if
  its spelling is in a PDB set, else a descriptive line naming the pair and both witnesses. Only binders on different, already-unresolved
  spellings go LEFT; net unresolved never rises. Pilot LF16_RTREECALLEE_1 (0x0079EEC0 set<CThing*>, 0x00566110 map<enum,float>, 6 rows); main
  reads its README. Pairs whose witness is the member run (not both classic witnesses) wait until the RTREEDTOR_5/_6 READMEs are reviewed and
  the pilot has landed. A pair whose callee key type was held as unproven (0x00630D90) needs the PDB spelling that fixes it before it builds.
- **CODASNP_1 scope (advisor, CX1j request).** CX1_CODASNP_1 takes option (a): SetNotPlaying 0x00C436C0, FlushQueue 0x00C437C0, ReleaseQueue
  0x00C43810, the SetBuffer port 0x00C43E20 (it binds 0x00C436C0's exact HEAD spelling and SetNotPlaying is private, so the caller must be a
  CCodaSource member), its callee 0x00C43D30, and the 0x00C43EC0 retype with DATA_ADDEND. Blocking before build: close the exact-binder set
  (binders of 0x00C43E20's exact HEAD spelling, and theirs); any row beyond these goes to main first. 0x00C43D30 takes one name, the SDK symbol,
  with SDK diff counts for it and SetBuffer and descriptive lines basis sdk. No casts; CODAREF_1's LEFT (b) lines on 0x00C43E20
  (?Release@ / ?AddRef@CSoundBuffer) retire, else back to main. A CCodaSource.h opt-in reached by an include row goes in a header-only precursor.
- **DATA_ADDEND evidence amendment (advisor).** For GameCODA data, where no PDB set names anything, the new data spelling's evidence may be the
  SDK symbol plus the landed binding of the containing object (?CODA@@3VCCodaContext@@A at 0x0143BB58); main reads LEAFEQ_DATA_ADDEND.txt at ship.
- **Sibling-class PDB proc in the retail run (coordinator, LF17 scope note; LF17_GETTARGETPOS_1).** A two-address byte-identical collision may
  split when two PDB sets name the member on two related classes and each retail address sits inside the agree_pdb run of one class in that
  class's Ego_r object proc order; the README lists both proc orders, the neighbour addresses with statuses, and the binders (exact-binder rule).
  A copy without its own name evidence keeps its spelling.
- **Home linkage follows where retail put the body (advisor, LF17_RFTRAITS_1).** Before choosing strong vs pick-any for a home, read the Ego_r
  line records' source file for the proc: a .cpp body is strong; a header body is pick-any, and the producer probes header forms that are not
  in-class inline (out-of-class template-member definition first; 6 attempts) before falling back. A strong home over a header body lands only
  as a recorded divergence (forms tried in README, FINDINGS, coord_followups). Check the family first: if the member is user-declared
  (compgen=0) for other T of the same template, it belongs to the primary template and the kit follows the family's form. A binding line
  moves only when a relocation witnesses the new address, else it is deleted; references to the old spelling are listed by symbol, not only
  by address. "0 callers" does not prove retail inlined a body (an expanded strong same-unit function looks the same without /OPT:REF):
  without a header line record the inline-home form is marked scaffolding.
- **CODAALLOC_1 merges into CODASALVT_1 (coordinator, CX1j gate-4 stop).** Slot 2's body calls the exact SDK ?AllocateHw2DVoice@CSalContext,
  whose address 0x00C4D440 still carries another label, so strict leaf (reloc_identity RELOC_NAME) refuses it. Rather than relabel an address
  ahead of its self respell, the five allocators (0x00C4D240, 0x00C4D440, 0x00C4D4B0, 0x00C4D520, 0x00C4D5F0) join CX1_CODASALVT_1 (23 rows);
  the slot-2 LEFT line and the CODAALLOC_1 name retire. The exact-binder closure is rerun over every respelled self at the gate HEAD. Order:
  CODASALVT (with ALLOC), CODASNP, CODAREL.
- **DATA_ADDEND rows in the build step (coordinator, CX1j CODASALVT_1).** respell_batch has no DATA_ADDEND support, only gate step 7d does. A
  row whose data relocations change spelling and addend together (0x00C4D440 / 0x00C4D4B0: made-up globals -> g_SalCaps +4 / +0x1C / +0x88) is
  staged as a replace owner with hand self / table lines, so gate step 7d (leafeq --data-addend) proves it; no private respell_batch copy.
  The kit carries DATA_ADDEND.tsv in its output.
- **plan5 RESERVED "CODEX C10_unknown_unverified" rows (coordinator, LF17 RTREECALLEE_2).** A row held only by that stale catalog bucket, and
  in no active list (cx1_list.tsv, CX1_owned.txt, any in-flight file but the producer's own), is released to link_first like the
  plan5/assign/parked rows; the README cites this line and the reserved.py hit.
- **Template-instance twins split by their element run (advisor, LF18 PTRAITS_1).** A byte-identical CPersistTraits<T> (or similar) twin may
  take another instance's spelling when two PDB sets name that instance and the twin sits in that element type's run. Since equal layouts make
  the bytes prove nothing, the producer first: runs label_trust.py on both addresses and lists every byte-identical retail body (a third body,
  or no run of its own for the kept twin, goes to main); gives the statuses of the run neighbours and walks the caller chain to a member Ego_r
  types with that element; finds or generates the element header (gen_class_headers.py, sizeof, mangling test; main commits it alone). Linkage
  follows the line-record source file, within the landed family's form (family-wide divergence logged). No descriptive line for a PDB name. Each
  further family of the form gets its own note. Parallel adjacency to another tree's members is not a witness. File statics needing internal
  linkage (@ilog@4) hold with the anonymous-namespace six unless a landed file-static precedent is shown.
- **B batch 3 rulings (advisor).** (1) The positive-witness rule covers tree clear() pairs: an order taken from one bound pair whose bodies
  sit in different units is not a witness; member-run-decided pairs land with the neighbours in the basis, others hold. (2) Landed tree-dtor
  kits placed by elimination are not reverted; their ~_Rb_tree basis is reworded, and a same-tree-container hit gets a fix kit. (3) CX1_owned
  addresses inside B's band that CX1 has not in flight (0x00B95F60, 0x0098C2F0) may be carried by B. (4) Kits that edit widely included headers
  land last as one batch, followed by one census refresh; A-side kits stay ahead of B's.

## 2026-12-20 advisor ruling: an EH funclet row is graded on its parent's own $L block (CX1_CODASALVT_1, 0x012151C0)
- Case: a TU that also emits an inline EH-framed function, here the SDK's inline ~CSalContext beside ~CSalPlatform 0x00C3F380. Then two `$L` blocks reproduce the funclet's masked 8 bytes. `funclet_extractor` took the first in section order (~CSalContext's) and step 4 read ??1CCodaObjectBase where retail jumps to ~CSalContext.
- Ruling: fix the tool (option a). Do not change the source away from the SDK's inline destructor (option b).
- Rule (verify_and_land.funclet_extractor, `parent` argument):
  - When several blocks match, the row's block is the one whose `.text$x` section is associated with the parent's own function.
  - The parent comes from its address, through the `// Leaf:` line of the parent source that the row #includes (`funclet_parent_leaf`), not from the row's own label.
  - If no block's owner equals the leaf, a block whose owner starts with the leaf counts (a head-only Leaf line).
  - If no owner matches, the first block is kept only when every match has the same in-slice relocation symbols. Otherwise the row fails with FUNCLET_AMBIGUOUS.
  - A single match, or a parent source with no Leaf line (about 422 of the 1,366 funclet rows), keeps the old first-match behaviour.
  - funclet_pairs, the census drv.py and pk_all/audit_run.py pass the same parent, so gate, audit and census pick the same block.
- Never a tie-break that consults the binding table: it would stop step 4 from ever failing on these rows.
- Proof: all 944 funclet rows whose parent has a Leaf line were compiled at 1fe1e5c776 and their old and new picks compared.
  - 888 are unchanged.
  - 56 change. All 56 now sit at exactly the "funclet block offset" their own source states; the old pick did for 19.
  - 0 are ambiguous.
  - The byte grade is unchanged (all RELOCATION_MATCH). Only the slice's relocation pairs change, so the census re-reads those 56 rows.

## 2026-12-20 coordinator tool fix: HEAD grade for the R-B2-1 / R1c grade guard (CX1_CODASNP_1)
- Steps 7d's data-addend (R-B2-1) and alignment (R1c) accepts need the row's step-4 grade to equal HEAD's.
- HEAD's grade was read only from rebuild/oracles/reloc_audit.tsv, last regenerated 2026-12-09. A row landed since then has no line there, so the guard stopped with "HEAD none" (0x00C436C0, 0x00C43E20).
- Fallback: the census cache entry for HEAD's exact source file, `cache/<addr>.<sha1 of HEAD's file>.tsv`, first-line grade.
- Changed 2026-12-22: the order is reversed. The census entry of HEAD's exact source is read first, `reloc_audit.tsv` second (function `headgrade`, used by R-B2-1 and R1c). An old audit line had measured another function of the object (0x004E74F8).
- If HEAD has no file at that path, or the census has not read that exact source, the guard still stops.
- The guard is unchanged otherwise: no fresh compile, no table lookup.

## 2026-12-20 advisor rulings (ratifications and B_OPTFACEVEC_1)
- Ratified:
  - the 7d grade-guard fallback (1f27558ec3), which stops in the safe direction when the census has no reading;
  - LF18_KEYPRESSED_1, a same-class sibling PDB proc: two PDB sets, matching order and sizes, and the FableWin push 1 / push 2 constant.
- B_OPTFACEVEC_1, a debt copy that changes but stays NEQ while the same row's other copies improve:
  - No new gate rule. "A changed debt copy counts as gained" stands.
  - The kit is held while B ports the CUniqueVertex family.
  - Only if the port does not converge: an explicit kit line allows that one copy. The line names owner 0x00ACDB80, the symbol, home 0x00AD7E80, and the HEAD and kit copy sizes. Conditions:
    - the copy is NEQ at HEAD and after (never EQ to NEQ);
    - the 6b opt-in is the only source change behind it;
    - the owner's NEQ count and LNK2005 do not rise;
    - a follow-up line names the port, with the fix kit next (S2_SUBDEF-4 form).
  - The step-5 reader for that line is built only when B reports the port failed.

## 2026-12-21 owner decision: generated link-only stand-in names for addresses with no name evidence (RP1 tier B)
- Owner, verbatim: "Allow generated names". This answers RP1's report (rebuild/candidates/manual/naming/link_first/research/pilot/REPORT.md, section 4, option iii).
- Scope:
  - Addresses in link-first groups 1-3 with no name evidence anywhere (RP1 recipe R9, about 2,159): no PDB set, symbol map, RTTI, string or SDK name.
  - The R8b / R8c rows where callers agree on one made-up spelling of the same form (89).
  - Each one breaks the link today only because several rows share one stand-in spelling.
- Form: `<stem>_<addr>`.
  - The stem says what the function does, in the class / module style of its family. With an evidenced class: `CTCHeroMorph_ReleaseBankIndex_007223d0`-style. With no evidenced class: a module or behaviour stem such as `BankLoader_ReleaseEntry_00c17910`. (These are illustrations of the form, not names to use.)
  - If no class is evidenced, the stem names no class. It uses the module (the retail source run / neighbours' landed class, stated as such) or the behaviour alone.
  - Constructor / destructor / operator selves (`??1T` and kin) can't take a name without renaming their class. The class rename follows the same stem rule, and must be a 1:1 rename of the HEAD struct with an identical body (no new local model).
  - Each row source carries the owner's note that there was insufficient naming evidence, as well as the descriptive line.
- Before the first kit:
  - a probe of about 30 rows across every symbol shape must show the rename leaves the object identical (0x007E2A60 shows codegen can depend on a typedef name);
  - R9 rows whose body calls a callee with a proven template name go to agents, not the generator.
  - Stems come from one reviewed table, FAMILY_STEMS.tsv (one line per stand-in family or shape). Main reviews it before any kit, and it lives in the repo.
  - A stem may name a class only when the class is evidenced (vftable owner, RTTI, a ctor/dtor table store, a typed caller member). Propagated catalog labels are not evidence for a class.
  - No VirtualNN_<addr> / Unproven / bare-address placeholders.
- Never over a proven name: tier A / C names (PDB, map, RTTI, SDK) always win, and a generated name never replaces a name with any evidence.
- One address = one name: the same generated name everywhere for that address. A rename-only edit must not change bytes, and the gates check every kit as usual.
- Visibility:
  - Each generated name gets a descriptive_names.tsv line with basis `generated:link-only`.
  - The tracker counts it apart from proven and from hand descriptive names, as its own status, so the real-name work stays visible.
  - Later evidence replaces it like any other descriptive name.

## 2026-12-21 owner decision: the symbol map outranks the old catalog labels
- Owner, verbatim: "Yes, we want to use our symbol map since that is newer than the old catalog".
- The symbol map is $S/codex_review/symbol_map/out_7eefa5473e (PDB-derived; never committed). Its generator is lane_tools/symbol_map/.
- Where the symbol map and a catalog label (build_candidates.ps1 / manifest) disagree, the map wins.
  - Catalog labels are propagated across byte-identical bodies and are often wrong (RP1); they are never evidence by themselves.
- Names:
  - A map name of tier P1-P3 is accepted as a source by itself (RP1 recipe R4: backtest 704 right / 28 wrong). This answers RP1's "needs a new ruling".
  - If the exact spelling is also in a PDB name set, it is one-PDB proven as before. Otherwise it gets a descriptive_names.tsv line with basis `symbol-map:<tier>`.
  - It goes before any generated name.
- Limits:
  - An address with a byte-identical twin body is never named from the map alone. The map cannot split twins (17 of R4's 28 misses); the element-run / caller-member rules decide those.
  - Dinkumware-flavoured map names (`_List_val`, `_Buynode` and the like, from FableWin / Ego_d) are never used for retail's STLport code.
  - CAND-tier map names (RP1 R6) are evidence for an agent to weigh, never applied by a tool.
- Classes: a map name's class counts as class evidence for a generated stem, under the same twin limit.

## 2026-12-21 amendment (advisor): generated names and template-member bodies
- Found at the GEN_PILOT_1 review. Row 0x0040D850 (`?Release@CIVCP@@`) describes itself as `CIVCountedPointer<T>::Release`, and the PDB sets hold 30 `Release@?$CIVCountedPointer` instances. "No name evidence at this address" is not "no name evidence" when the body is a known template member and only the instance type is unknown.
- Before a generated name, each row's body is checked against template members:
  - mask-compare it against every donor function (many-to-many hits kept);
  - for STLport shapes, compare it against the landed agree_std rows (the donors use Dinkumware).
- If the body matches one template member X<T>::m:
  - if a caller, binder, typed member or element run fixes T, the row is agent work (element-run rule), never generated;
  - if nothing can fix T, a generated name is still allowed. Its stem is the real member name (`Release`, `clear`, ...), the row note says "instance of X<T>::m, T not determinable", and the descriptive basis is `generated:link-only:template=X::m` so these rows can be found later.
- FAMILY_STEMS is keyed on spelling plus masked-body hash; the generator refuses a row whose body hash is not in the reviewed table (RP1: 95 body shapes under `Release@CIVCP` alone).
- The class-rename path stays off until it has run on real rows.

## 2026-12-21 advisor rulings: GEN2 template-member classes (Q1-Q4) and TU-flag copies
- Q1, rows matching both CDefPointer<T> and CIVCountedPointer<T> (Release / destructor; Adopt rows on Reset):
  - First, scan raw retail .text for E8/E9 rel32 references to each address, bucketed by call vs jmp and by whether the source is an unwind funclet.
  - Referenced only from unwind funclets: the member is the destructor, and the funclet's parent may fix T. If it does, the row is agent work.
  - Truly unreferenced or mixed: a generated name is allowed. The stem is class-less: Destructor where funclet-only, else Release, or Reset for the Adopt rows.
  - The note and basis list every matching key (both templates, both members) and mark which keys are proven and which are descriptive-only. GEN2 reconciles its "descriptive-only" reading of CIVCountedPointer with the 30 PDB CIVCountedPointer<T>::Release instances.
  - Before any kit, confirm `generated_ok` in naming_status.py accepts a multi-key `template=A::m|B::m` basis.
- Q2, neighbour-run evidence:
  - Rows sandwiched between two neighbours of the same instance go to agents. They must show both neighbours come from the same compiland. A name landed this way is descriptive one-source (layout predictor), never proven.
  - Rows with a neighbour on one side only, or with neighbours of different instances, become iii generated rows with the neighbour named in the note. The B batch 3 ruling stands: parallel adjacency is not a witness.
- Q3, scalar / vector deleting destructors (??_G / ??_E bodies shared by many classes): held, no generated stem. A deleting destructor is reached from a vtable slot whose RTTI gives the class, so emit vtable xref -> RTTI class per row and route the rows to the AP_GD_1 recipe.
- Q4, stems for special members:
  - Take the spelling already used by landed rows and descriptive_names.tsv for constructor, destructor and increment stand-ins; do not invent a second convention.
  - Otherwise the stem is the member's own name.
  - No stem may start with an underscore (`_M_clear_<addr>` is reserved at global scope): drop the leading `_M_`/`_`.
- Before kitting tree-clear rows, check each against CX1_owned.txt, the other in-flight lists and B's RTREECLEAR claims.
- TU-flag copies (LF21, CDefPointer vector family): a referenced pick-any copy that differs from its home only because its TU uses other flags (/Oy- frame pointers, 37 vs 35 bytes) still fails 6b. No new gate rule (same as B_OPTFACEVEC_1): the final link would depend on object order. A partial kit that leaves those callers untouched may ship if it passes 6b and clears the collision; otherwise the family is held.

## 2026-12-21 clarification (GEN3): a callee can fix T
- Applies the template-member amendment. If a candidate's callee carries the concrete instance with evidence stated in a landed row source, that callee fixes T. Examples: a named _Rb_tree<..>::_M_erase, _List_base<T>::clear, or __destroy_aux<T*>. The evidence counts even if the callee's tracker status is still split_unknown.
  - Such rows are agent work, never generated names. Generating them would write "T not determinable" into a source whose callee names T.
  - Pairs sharing one callee (the map::clear / _Rb_tree::clear pattern) are named by hand, as in B_RTREECLEAR_5.
- Rows whose only shape hits conflict on their callees are held until an agent checks one of them. An example is Destroy@Pair: pair<..>::~pair with differing ~CWideString / ~CCharString / ~CBaseIntelligentPointer callees.
- A stem-table line may be withdrawn (stem -> AGENT / HELD) without approval. Adding or changing a stem still needs main's approval.

## 2026-12-21 advisor rulings (LF21): ~list / ~_List_base twins, vector::_M_clear access
- ~list<T> and ~_List_base<T> compile to identical bytes (clear call, then free). For an unreferenced body of that shape whose T is fixed by its callee:
  - a lone row takes ~_List_base<T>;
  - a byte-twin pair over one callee in ONE unit: the lower address takes ~_List_base<T>, the higher ~list<T> (corrected 2026-12-23; it said the
    reverse, after R-B1-4). VC7.1 writes a callee before its caller into the object, whatever the flags: the same holds for ~_Rb_tree (lower) and
    ~map / ~set, for _Rb_tree::clear (lower) and map::clear / set::clear, and for erase. Measured on a trial unit with /O2, /Os, /Ob0, /Ob1 and /GX, and
    in the landed table: 18 of 18 near ~_List_base / ~list pairs lie so. Two addresses in different units say nothing by their order: there the
    unit decides (a unit that only destroys a map emits only _Rb_tree::clear). R-B1-4 is withdrawn; its 21 landed pairs, all descriptive, are
    corrected in one kit of account B;
  - all are descriptive (one-source:callee-list), and the note says the two members are byte-identical.
  - Before each row, check the spelling is not already defined at another address for the same T. If it is, the row takes the other member.
  - If a landed same-T pair whose order a caller fixed contradicts this order, flip it and report.
- vector<T>::_M_clear is protected in STLport (stlport/fable_containers.h), so its self is the IAE spelling. Decide access from the header, never from binder counts. Respell binders spelt QAE (row-local) in the same kit where their leaf is unchanged, so no made-up binder keeps the row split_fixable.
- A NAME_FIXES access respell (public QAE -> private AAE for an STLport _M_erase self) goes into the kit that needs it, covering the self and every binder, with rename equality.
- A row is never held because its family is held for another reason. Build one row as a probe and hold only what 6b stops.
- A set<K>::clear name found by elimination among a callee's clear bodies says in its note that a wrapper member inlining the clear has the same bytes.
- Amendment, the same day (LF21 order check): the ~list / ~_List_base pair order is flipped. The lower address takes ~_List_base<T> and the higher ~list<T>.
  - Evidence: CLevelLoader's scalar deleting destructor 0x006C2E90 destroys member +0x14, which Ego_r.pdb types as ObjectList, list<CCountedPointer<CLevelLoader::CObject> >. So the higher twin 0x006C2D20 is ~list, and the lower 0x006C2CE0 is ~_List_base.
  - The landed 0x00742290 comment orders 0x00743250 / 0x00743B10 the same way.
  - Every apparently lone row turned out to have a byte twin over its callee (twin scan with call displacements masked), so lone rows are re-checked for a twin first.

## 2026-12-21 advisor ruling (LF21): R4b declarations need a census binding from the leaf
- The R4b check stays as it is, with no exception and no flag. Its census-binding condition is the only retail evidence that the declaration points at the right home.
- Where a differing pick-any copy is referenced only from another pick-any COMDAT in the caller's unit, not from the leaf:
  - Find the holder: dump the caller object's relocations to see which COMDAT carries the reference.
  - If the leaf calls the holder and the census binds that call to the holder's home, declare the holder instead. The unit then emits neither copy, and the stock rule passes.
  - The leaf must be unchanged, and every other COMDAT in the object must be unchanged apart from the dropped ones. LEAFEQ alone misses a sibling that used to inline the member.
  - If the holder's home has not landed yet, hold and retry after it lands.
  - If the holder differs from its home because of TU flags, hold under the TU-flag ruling (35870614a5).
  - A new shared-header declaration-only opt-in needs the same evidence; it is not a way round the check.
- Amendment (coordinator, 2026-12-23, asked by ED2): if declaring the holder changes the row's own function or another COMDAT, the member may be declared on a chain read in Fable.exe: call in the own function -> the holder's landed row -> the same
  offset in the holder's home and in the copy -> the member's landed home. The holder's copy is IDENTICAL to its home apart from that reference, or behaves the same; the object loses only the differing copy. One table line per row in the README; a tool may accept it only by proving the line itself.
- Second amendment (same day): when nothing in the object refers to the holder's copy either, and declaring the holder fails, the member may be declared if the holder's landed row names the member's landed home at the same offset in Fable.exe and the object loses exactly that one copy.
  First rows: 005424b0 00550010 00550020 00697c60 008320c0 (CCountedPointer<T>::DeleteData under an unused Reset).
  If holder and copy are the same source text under other flags, the offsets may differ (Reset<CFontBank>: +29 in 0x0041947A, +50 in the copy) when each body names the member exactly once and the instructions round it do the same; both are printed in the README.
- Held rows stay claimed (LF1.txt or a held list that owned.py reads), so GEN batches never generate a name for a row whose T is fixed.
- A sandwich whose T contradicts itself is no evidence: the T already has that member at another address. Those rows go back to GEN as Q/iii, with the contradiction in the note.

## 2026-12-21 owner decisions: vendor rows, B's band, CX1's claims (after the FZ1 feasibility review)
- Vendor rows (GameCODA / libpk, DirectShow, vorbis and the like). Owner, verbatim: "You can generate, but double check that there isnt a name available in the sdk."
  - Before a generated name, search the vendor SDK / source tree for that function: headers, sources, .def / .map / .lib exports, debug strings.
  - Any SDK name found wins, as a one-source descriptive name (or proven if a PDB set agrees).
  - Otherwise a generated <stem>_<addr> name under the generated-names rules, and the note says the SDK was searched.
- Account B's band while B is paused. Owner: "Take it while paused". A's agents may work rows in B's band (B_LIST.tsv) except rows in a B kit that is shipped but not landed, or in B's own in-flight state. Each release is logged in the coordination log so B skips those rows when it resumes.
- CX1's claims. Owner: release them. $S/p7_inflight/CX1_owned.txt (952 addresses; last CX1 kit 12-20 22:50) is released. CX1's saved state stays in the repo; a restarted CX1 takes a fresh claim list.
- Plan (FZ1 feasibility, $S/fz1/FEASIBILITY.md):
  - Run the full link probe once, after GEN_B03 lands and a FINAL_OK refresh, at a pinned sha. Until then the tracker is the proxy.
  - No new caller-respell tool: the existing respell_batch / brebind path gets one counted dry run.
  - Three agents: GEN (B03, then vendor and B-band stand-ins), STLport family ports (groups 1 and 2 together), and PDB-named self-side rows.

## 2026-12-21 owner decisions after the FZ2 automation review (speed first)
- Template-instance generator rows (FZ2 tinst.py) may carry their binder's row-local template or class model, marked for cleanup (owner: "Allow, mark for cleanup").
  - This includes models of a class that has a shared header. That is an exception to the shared-header rule, so:
    - every such row lists the class in its kit's LOCAL_MODEL_CLEANUP.tsv (address, class, header) and in its README;
    - the line goes into rebuild/candidates/manual/naming/LOCAL_MODEL_CLEANUP.tsv at landing;
    - ship.sh accepts the model only with SHIP_HDRMODEL_OK=1 and that file present.
  - Bytes and link must still pass the full gate. The cleanup (porting the model onto the shared header) is later work, never skipped.
- Self-only generated rename for collision rows (FZ2's 403; owner: "Allow, link-fix only"):
  - A collision row whose self is a shared catalog label may take a generated <stem>_<addr> self while its callers keep their spelling. The caller spelling then has one target and the generated alias table maps it (group 4).
  - The row note says "callers resolve through the alias table". The tracker may still count it open until the callers are respelt.
  - Allowed only where the caller spelling has exactly one target after the rename (checked against the binder table). Never where evidence fixes the real name.
- Weak hints (owner: "Yes to both"):
  - An unproven hint (PDB object-order neighbour, an unproven callee name, a layout guess) no longer blocks a created name. The hint goes in the note.
  - Where the fix direction is undecidable by rule (FZ1's "unify to self"), an agent takes the cheaper edit with a generated or best-guess descriptive name, and notes the other candidate.
  - A proven name (two sources, or one PDB set) still always wins.

## 2026-12-21 advisor ruling: deleting destructors with no RTTI class (amends Q3)
Under the owner's standing instruction, the advisor answered this one. The AP_GD_1 route (vtable xref -> RTTI locator -> class) reached 0 of the 450 held deleting-destructor rows. 192 have no reference found by gtable.py. 258 sit only in RTTI-less vtables: 245 vendor (GameCODA / libpk is built without RTTI) and 13 game. The Q3 hold is released as follows:
1. Rows with no reference found by gtable.py take a generated link-only name. The stem follows the body shape: `ScalarDeletingDestructor` for the ??_G shape, `VectorDeletingDestructor` for the ??_E shape. The name is `<stem>_<addr>` with basis `generated:link-only:dtor-shape`. Note: "deleting destructor; no reference found by gtable.py; class not determinable".
2. A row held only in RTTI-less vtables takes the same treatment, judged per vtable, only if (a) no landed row or census symbol gives that vtable's class a name (a ctor or dtor that stores the vtable, or a `??_7` spelling) and (b) the SDK has no class name for it (owner rule for vendor rows). If either check finds a name, the class can be determined and the row goes to agents. Each note cites the holding vtable address.
3. A new spelling must not keep a propagated real class token. If dropping it needs the class-rename path (off), the row stays held.
4. Rename-only: the object is bit-identical apart from the symbol.
5. Each stand-in family stays inside one kit, so the last-definer move is predicted in-kit. No family drops to zero definers while a landed row still references its spelling.
Check before building: raw-scan the image for about 10 of the game rows in pool 1 (the address as a dword and as a rel32 target). Any hit stops the pool split.

## 2026-12-21 owner decision: rows with a third caller spelling (AUTO1 question Q1, tier C, 92 rows)
- Owner, verbatim: "Do whichever of the 92 can be done automatically, then do the remaining work by hand".
- Automatic part (82 rows, link-fix only). The row takes the caller spelling X whose copy is byte-identical to retail. Another caller keeps its made-up spelling, and the generated alias table maps it (group 4).
  - Allowed only where, after the change, that leftover spelling has exactly one target and is nobody's self, and is in no PDB name set.
  - X must not be an invented name. The README lists each leftover caller (address, spelling), the row note says "other callers resolve through the alias table", and the tracker keeps the row open.
- By hand, after the automatic part:
  - the 10 rows whose X is itself an invented class name: 0081a650, 0086f090, 009922f0, 00a95a10, 00bbd7b0, 00c10730, 00c10760, 00c10770, 00c22790, 00c2abd0. They need a real name first. No tool lands them;
    research result (GEN5, reviewed): 0081a650, 00a95a10, 00bbd7b0 and 0086f090 have proven element types (Ego_r layouts plus PDB-named callers). 009922f0 takes `CASoundManager::CRegisteredBank`
    as a one-source descriptive name (Anniversary 360 publics; the TLC record layout agrees). The five 00c1/00c2 rows are libpk vendor code, so the 2026-11-04 vendor ruling covers them, not Q2:
    a class name that is already landed on the same table (or in the landed caller), listed in descriptive_names.tsv;
  - the leftover callers of the 82 rows, respelt to the row's name, and any row a gate stops.

## 2026-12-21 rule: class-table slots are name evidence
- A generated link-only name is not allowed for an address in an RTTI vftable when a PDB lists a method of that class and landed rows of the same class family fix which method the slot holds. The row takes that PDB name.
- An anonymous-namespace class counts like any other: match by class name, because the `?A0x` hash differs between builds.
- Found at the GEN_B05 review: 18 of its 24 rows had such a name (CCreatureAction_Kraken* / SummonerCharge* in FableWin.pdb). No other generated row, landed or queued, did.
- `link_first/coordinator/slot_name_check.py KIT_DIR` checks it from the retail exe ($FABLE_EXE). ship.sh runs it on every kit with generated names, and force does not skip it. Generator lanes run it before their gate.

## 2026-12-21 owner decision: the full landing gate runs once per kit
- Owner, asked "Run the full check once per kit, at landing, instead of twice?": "Yes, once per kit". No check is dropped: a kit still lands only after `land_check.sh` prints GATES_PASS.
- Builder (account A lanes): build as before (every row compiles and matches, copies compared), then run the pre-check on a clean tree and keep its log:
  `LAND_PRE=1 bash <kit>/land_check.sh $OUT > <kit>/logs/precheck.log 2>&1`, which ends with `KIT_<kit>_PRECHECK_PASS`. It takes about a minute (steps 0 to 3 and the tracker). Reset the tree afterwards.
  Do not run the full gate, and do not use a gate slot. The source-file check for helper rows (line records), slot_name_check and the pick-any variant screen stay the builder's work.
- Coordinator: reviews the kit, then `ship.sh`, which marks it ONE_GATE. The landing runs the full gate, and land_followon also stops when step 6b finds a definer of a new self that is not identical, unless the coordinator put DIFFCOPY_OK.txt in the kit.
- `landq4.sh` sets a refused kit aside ($S/landq.aside, reason included) and goes on. Two refusals in a row, a failed commit or an incomplete restore still stop the queue.
- Account B builds on its own machine and keeps its own full gate.
- Extended 2026-12-30 to account C. Owner, in account A's session, asked whether C's kits may come without C's own full check, with the full check at landing as it is: "Allow one full check".
  - Before the hand-over C runs the pre-check (`LAND_PRE=1`, `logs/precheck.log`), `kit_tests.py` (`logs/kit_tests.log`) and, on the final stage and a clean tree,
    `LAND_BUILDER=1 bash <kit>/land_check.sh $OUT > <kit>/logs/land_check.log 2>&1`: this same script with every step up to 6b, the tracker and the size guard. Its last line is
    `KIT_<kit>_BUILDER_PASS <fingerprint>`; the fingerprint covers path and text of every staged file. After any change of the stage it runs again. Reset the tree afterwards.
    `home_change.py --report` stays C's work too: step 7d is not in this run.
  - Left to the landing alone: the links 7 and 7b, the comparisons with HEAD's objects 7c and 7d, the booking.
  - A's `ship_c.sh` takes such a kit only when that line is the last of the log, the stage and FILES.tsv are the ones it was made from, and the pre-check passed. A kit whose log holds GATES_PASS comes in as before.
  - Nothing lands without GATES_PASS of the full gate at landing. A kit that the landing stops is set aside, and C cures it.
- The pre-check does not run the behaviour tests, so the builder runs `link_first/coordinator/kit_tests.py KIT` first (every row's test, compiled and linked as the gate does) and keeps the output
  as `<kit>/logs/kit_tests.log`; its last line must say `0 not PASS`. (2026-12-22, NE2: a kit passed its pre-check while a test still defined a callee with its old parameters.)
- Since 2026-12-22 the pre-check also runs step 3b (residual binders); that step had refused PB1_TINST_2 at landing.
- Extended 2026-12-22 to class tables without RTTI (script and definition classes): NR6 found landed generated names on PDB methods there. slot_name_check now reports these too (SLOT_NORTTI); 28 landed rows
  plus 00cdcc00 and 0085a680 are booked for repair (GEN5, GEN_VSLOT_2). A class name we made up ourselves is not name evidence: a row in such a table may keep a generated name.

## 2026-12-22 owner decision: class-rename trial (AUTO1 question Q6)
- Owner, asked "Should I start a small trial that renames invented classes to their real names?": "Start the class trial".
- Covered: an invented (or wrongly propagated) class name is replaced by the real one, everywhere it is used, when evidence gives the real name (a PDB symbol or type record; the shipped SDK, which stays descriptive).
- Not covered: giving a stand-in class such as `T` a created name. That is the larger part of AUTO1's 97 rows (29 rows whose self is `??1T@@` and kin), and it needs its own decision.
- A rename is 1:1: same layout, same bases, same bodies. Every touched row's object must equal its landed object apart from the renamed symbols, and must still match retail. Where the real name already has a model, use that one model and delete the invented twin.
- Coordinator ruling (2026-12-22, NE2_CLASS_1), for a class that gains its real virtual functions with its real name: the whole object cannot stay equal, because the stand-in had a dummy vftable. Such a row
  passes when (a) its own function equals the landed one apart from the renamed symbols and still matches retail; (b) every function the new object adds or changes is EQ in pk_all (retail's own bytes at a known
  address; NEQ or NEQ_AMBIG stops the kit, and so does a NOADDR copy that the row's function or vftable reaches; unreached NOADDR pick-any copies, such as inlined STLport helpers, are only listed); (c) every slot of an added or longer vftable goes to the function in retail's slot, and the table has retail's length; (d) the README lists per row
  what was added, changed or removed. All other rows keep the whole-object rule. Report both counts: whole object equal, and own function equal only.
  NE2_CLASS_1: 6 whole objects equal; 4 rows gain or lose parts (??_GCET is EQ at 0x00C08790, ??1CET EQ at 0x00C08780, the one slot of 0x012B1A54 is 0x00C08790).
- An invented name that several unrelated classes share is not renamed as a whole: only the uses that belong to the class whose evidence is cited.
- Trial (NE2, kits NE2_CLASS_1 to 3): `CVtable_012b1a54` -> `LHA::CET` (type record in Ego_r and FableWin); `CReverbPreDelay` -> `CFloatPitch` and `CDspGain` -> `CFloatFilter` (SDK 2.10);
  and four destructors landed as `CTCInventoryItem::OnDie`: 00457b72, 00457e77, 00458504, 004de60a. Research found about 45 classes of this kind (NR NAME_FIXES). Whether to rename them all is decided after the trial.
- What the trial decision holds back (coordinator, 2026-12-22): a kit whose purpose is to replace an invented class by its real one across its rows waits for the owner's decision after the trial, whoever builds it.
  Waiting: GEN_SDK_1 (GameCODA CSalBuffer family and others, 36 selves; the coordinator had cleared it as a 1:1 rename, which went beyond the owner's answer), family 1 of GEN_HAND_2 (`CSoundBankRecord` -> `CASoundManager::CRegisteredBank`,
  30 selves), the CCodaFrameStreamer mailbox (`CMailboxQueue` -> `PKCMailbox<CCodaFrame*>`) and 0x005C2086 (`NInventory::CCategory`). They may be built and pre-checked, not shipped.
  Not held back: single functions from the NR2 and NR3 lists, whose edit the owner approved ("Yes"), even when the proven name puts the function in another class (NE3_CODA_1), and stand-in classes such as `T` or `Slot` that take a proven name.

## 2026-12-22 owner decision: rename all remaining invented classes to their real names (after the class-rename trial)
- Owner, asked "Should the agents rename all the remaining invented classes to their real names, starting with the 93 functions already researched?": "yes".
- Trial result (pre-checks passed, kits read): NE2_CLASS_1 19 files / 5 moves, NE2_CLASS_2 29 / 12, NE2_CLASS_3A 74 / 8. Together 122 files, 25 names, 105 rows compared: 83 whole objects equal, 22 equal in their
  own function. Cost per class: 20 to 30 minutes of an agent's time plus 5 to 15 minutes of building and testing.
- The trial's rules stay in force: evidence for the real name, a 1:1 rename, one shared model, the comparison rule for classes that gain virtual functions, and no blanket rename of a name that unrelated classes share.
- Order:
  1. what was waiting, because it clears link items: GEN_SDK_1 (36), the CRegisteredBank family GEN_HAND_2C (30), GEN_HAND_1C (17), the CCodaFrameStreamer mailbox (7), 0x005C2086 (its companions 0x005C2929 / 0x005C2954 are in
     account B's strong-copy plan; B decides whether it takes 0x005C2086 too), and the four rows of the libpk base PKCFailedAllocationHandler (0x00C21D80, 0x00C21DC0, 0x00C287E0, 0x00C28AE0);
  2. the names that still block linking;
  3. the other classes of the research lists (NR NAME_FIXES, about 45 in all).
- Owner, right after: "if there any un researched, then do the research via the swarm first". Count at census 41: 2,319 invented class names with a row that is not settled (3,655 rows). About 440 have an automatic answer or a
  name to check (RTTI, a `_Methods` / `_Retail` suffix on a PDB class, DirectShow, template functions that are no class). 134 of the others break the link: they are researched first (`link_first/agents/RC/`,
  brief `prompts/2026-12-22_RC_class_research.md`). The rest, about 1,900, only affects names: the coordinator brings the first wave's yield to the owner before it starts.
- Still not covered: a created name for a stand-in class without evidence (`T` and kin), and the 79 PKCTRList rows with a placeholder item type.

## 2026-12-22 owner decision: factory-address helper for 0x00EE91E0 and its companion rows (kit B_SPEECH_1)
- Owner, asked whether the kit may land with its helper (`TrophyFactoryAddress`, which takes the address of another class's factory): "land with helper if that is the correct decision". The coordinator checked and found it correct:
  - FableWin.pdb and Ego_r.pdb (section contributions of the DBI stream) put CV_TrophyDealerScript, CGlobal_DebugCycleThroughSpeechScript and `CScriptInfoManager::RegisterScripts` in one object, `register_scripts.obj`.
  - Retail's only references to the two factories (0x00EE80A0 at 0x00CD998B, 0x00EE9450 at 0x00CD9AE7) are inside RegisterScripts 0x00CD52D0. So the original source file itself takes both addresses in one function, and the helper stands in for it.
- Scope: this function and its eight companions (as for the arena group of MC2_CF_1). The rule against helpers that take a different function's address stands for every other row; a new case goes to the owner with this same evidence
  (`link_first/coordinator/pdb_module.py <pdb> <symbol regex>` prints the object that contributed each symbol).

## 2026-12-22 coordinator: every kit runs the new-self scan before it is handed over
- Step 6b (`kit/strongdef_check.py`) stops a kit whose new self a landed unit already defines strongly, or as a different copy that is used. The pre-check does not test this, so builders run the scan for the kit's new selves before they report the kit ready, and give the result line.
- **A copy takes the optimize setting in force where the inline function is DEFINED** (TH1, compile table for 0x00457776; corrects this section's first version, which called such copies compiler output and booked them
  as debt). VC7.1 compiles an inline function's out-of-line copy under the setting at its definition, and its inline expansion under the caller's setting. A local model or `#include` below `#pragma optimize("s", on)`
  therefore gives a 6-byte `or [eax],-1` copy where retail has the 9-byte `mov [eax],-1`. Fix: move the definition above the pragma (or put the size pragma around the class when the home is size-optimised).
  The unit's own function must stay equal, and every COMDAT of the object is compared before and after. Check this first for every differing copy in a unit with an optimize pragma.

## 2026-12-22 advisor ruling (RC1): twin order of tree destructors from the compiler's own order
Applies where nothing in retail refers to either twin. It amends the LF15 rule "Tree-dtor twin placed by the tree's own member run"; a real witness still outranks it.
- Evidence:
  - Compiler: in all 212 distinct object sets (70 tree types) that hold both twins with equal size, `~_Rb_tree` comes before the container's destructor.
  - Retail: in the 31 landed pairs whose constructors on both sides fix the order, `~_Rb_tree` is always lower. 26 of them have an object of the exact type, and all 26 agree.
- The lower twin takes `~_Rb_tree<...>` and the higher the container's destructor when:
  1. no call, jump or address constant in the image refers to either twin;
  2. both twins come from one object: they are adjacent, or the container's constructor stands directly before the higher twin;
  3. the third-body check of LF15 passes.
- The `~_Rb_tree` twin is descriptive. Its basis names both addresses and the two counts above.
- Families that pass (20): 0047c6a0 004ae490 005286d0 00567980 00569a80 0056d440 005e1f30 006196d0 00696970 00738eb0 00792300 00797840 00869bb0 0098d120 009aa7c0 009aa880 009b40f0 009d3e80 009d8460 00bd8a10 (named by their `_M_erase`).
- Held, because condition 2 fails (4): 006efc30 00824830 00824870 00b97580.
- Amendment 2026-12-23 (coordinator, asked by account B, family 00b97580): condition 2 is also met when a class table brackets the pair. The table is
  stored only in the class's own constructor and destructor, its deleting destructor is reached only from slot 0 of that table, and both twins lie between
  the constructor and the deleting destructor. Conditions 1 and 3 stay, the names stay descriptive, and the README cites the two stores, the slot and the
  range. Checked by A for CEngineScene: table 0x012A3E68, stores at 0x00B94A8C and 0x00B94B5A, deleting destructor 0x00B98A10; no reference to 0x00B97D90
  or 0x00B98040 in the image. The assumption that the linker kept the functions of one object together is stated, not proven. The other three met it the
  same day, with the proof of account B checked by A: 006efc30 (CCombatManager, table 0x01261EB4), 00824830 and 00824870 (CMap, tables 0x01272524 and
  0x0127252C, stored in its two constructors and 0x008224E0; the second deleting destructor is reached through the thunk 0x00827880). None is held now.
- Lists are not covered. 0x0075F6C0 keeps its landed name, and 0x007193A0 / 0x007196B0 are not swapped on order alone.

## 2026-12-22 owner decision: linking and building the game comes first, final naming waits
- Owner, asked whether the about 1,750 unresearched invented classes should wait until the link-blocking names are done: "yes because i want to have the code at a point where linking and building the game is possible, the final naming
  after that can wait". And: "the final naming past the link breaking work is basically just cosmetic so that it is easier to read and edit the code for modders in the future".
- Order of work in every lane: rows that are open in `link_first/LINK_BREAKING_OPEN.part*.tsv` (groups 1 to 3) first. A row that only improves a name is taken only when a link-breaking row needs it in the same kit.
- The naming rules do not change: a proven name is never replaced by a made-up one, and a needed new name is a created one marked descriptive or `generated:link-only`.
- The class research of 2026-12-22 (RC1 to RC3) covered the 134 link-breaking classes. The others are not researched now.
- The tracker's open count is an upper bound: `link-only` self renames (GEN_SO_P1, 53 rows; GEN_SO_2, 16 rows) and Q1 link-fix rows clear a link item and stay open in it. The measure for this goal is a new full-link probe
  (`link_first/probe/README.md`); the last one is of 2026-12-19.


## 2026-12-22 coordinator ruling: a row whose whole object changes on purpose (GEN_HAND_2, GEN_GDEL_1, GEN_GDEL_2)
A rename kit proves an unrenamed row by its whole object (SAMEOBJ.tsv). VIRT.tsv, which compares only the row's own function, stays limited to classes
that gain their real virtual functions. A row that fails SAMEOBJ is never moved to VIRT.tsv to get the build through. Two other kinds of row may change:
- An include-only row of a parent unit: its own function equals HEAD's (bytes and relocations), and its whole object equals the parent unit's new
  object, symbol by symbol, apart from anonymous-namespace hashes.
- An emitter whose pick-any copies are repaired: its own function equals HEAD's, and a list DECLDIFF.tsv (address, symbol, `added` / `removed` / `changed`, reason) names
  every symbol that differs. The build stops on a difference that is not declared and on a declared one that does not occur. Each `added` or
  `changed` copy with a retail address must grade EQ there; one without an address is compared with every landed definer's copy.
Both kinds are listed per row in the kit's README. The full gate runs unchanged.

## 2026-12-22 coordinator: the vftable check belongs to the hand-over
`LAND_PRE=1` does not run step 6 (vtgate2). A kit that gives a row's class its real virtual functions, or moves a row to a shared class header, runs
`coordinator/vtgate2.py` on every row and owner object that defines a `??_7` symbol before it is handed over, and compares an owner's verdict with its HEAD
object's. A slot the kit makes wrong is fixed in the kit. A slot that is wrong only because the landed row there still has a stand-in name goes
into VT_ACCEPT.tsv with that address and the kit that renames it. Case: NE2_CLASS_2, 0x004DE623 (1 slot at HEAD, 31 in the kit, 3 of them BAD).

## Three more checks belong to the hand-over (coordinator, 2026-12-22)

The pre-check (`LAND_PRE=1`) skips gate steps 3d to 7b. On 2026-12-22 five kits were refused there. The builder runs these before a hand-over:
- **Orphaned spellings (step 3d).** `link_first/coordinator/orphscan.py prep KIT`, then `report KIT`: reads the shared orphan cache, ten seconds. A listed row outside the kit
  still defines or uses a name whose last address the kit removes. Harmless only when that row carries the name in its own `// Leaf:` line; else the row joins the kit, or the name stays.
- **Strict leaf (step 4).** Grade every owner row once with `LANDVERIFY_STRICT_LEAF=1`: the `// Leaf:` line must be the symbol the object holds, character by character.
- **A reached copy without a home (step 5).** A pick-any copy the row's leaf calls, or that sits in a class table it stores, needs a landed home of that name or a booking in
  `nohome_copies.tsv`. If retail's address of the copy is a landed row under a stand-in name, that row is renamed in the same kit.
- **A class table without RTTI needs its record (2026-12-22, NE2_HANDLER_1 was refused for it).** libpk, libcoda and the sound engine carry no RTTI, so vtgate2 says "retail vftable not found" for their
  classes. That passes only while the verdict is HEAD's, line for line. A kit that renames such a class changes the line, and the gate stops at step 6. Before the hand-over run
  `link_first/coordinator/nortti.sh KIT write` (or `vtscan.sh KIT OBJDIR` for a quick look at HEAD's name tables): it reads every slot against the retail table and writes VT_ACCEPT.tsv and logs/vt_<address>.expected.
  A record is only for tables whose slots were read and agree; a slot that disagrees is fixed, never recorded.
  This is about tables without RTTI. With RTTI one more record is allowed (GEN_GDEL_2 0x00B3ACD0; account B, 0x006CD890): the slot has the home's name and only the unit's own
  pick-any copy of a base class's `??_G` differs from the home, that copy is IDENTICAL to the one in HEAD's object, it is the only BAD slot line, and a T3 line names it.
  A third case since 2026-12-26, one listed slot at a time: `rebuild/oracles/slot_copy.tsv`, section "a differing copy in a slot of a class table" at the end of this file.

## 2026-12-22 coordinator: EH funclet rows in LEAFEQ.tsv are compared with leafeq --eh (written by account B)
An EH funclet row has no code of its own; its bytes stand in the `.text$x` tied to its parent, which the plain leafeq never read. Since this date step 7d compares such a row with
`leafeq.py --eh` (`coordinator/kit/leafeq_eh.py`): the parent's section, its COMDAT selection, and every section tied to it. One rule for builder and gate, `funclet_row.py`: the
parent has its own LEAFEQ.tsv line as a row of the kit, or it stands in the kit's OPTION_S.tsv (thin row or unit) and the kit moves a function into that unit. Any other funclet row
stays in step 7c; in LEAFEQ.tsv it is a stop. The parent's map lines count for the funclet too; a renamed name that neither gives is a FAIL that names it.
- `HOME_CHANGE.tsv` (address, from, to, rule) only states a change NODUPLICATES to ANY and is measured; it may hold the five reverb rows and the four libpk item destructors of the owner's decisions above and
  0x00C09B70 ~CItemList (GEN_CTR_1, 2026-12-22, coordinator: a rule 3 home in the confirmed form "Inline-dtor header opt-in + DEFDTOR harness home"), nothing else. The next such parent takes a line in `home_change.py` after review.
- `LEAFEQ_SITE.tsv` (address, section, offset, head_name, new_name): one relocation in a funclet of the row's parent whose old name stood for two retail functions; the target is decoded from Fable.exe.
  (Coordinator, 2026-12-22: also in another funclet of the same parent, because all of them share one `.text$x` and each funclet row compares it whole. The proof is the same at that place: opcode, place and target read in the exe. Never in the handler.)
Details: `rebuild/candidates/manual/naming/link_first/agents/B/tools/funclet_eh/README.md`; tests: `naming_batch/test_leafeq_eh.py`.

## 2026-12-23 coordinator: filling the orphan cache after a restart
Gate step 3d (orphan_check.py) compiles every candidate row once when `$S/orphan_cache` is empty: B_REFPAIRS_1 had 28,228 candidates, about 80 minutes. `link_first/coordinator/orphan_warm.py OBJDIR compare`,
then `fill`, takes the names from the objects of a snapshot build (`link_first/probe/build_objs.py`) instead. Run it in the tree the objects were built from. The key is the gate's own, computed with
orphan_check.py's own functions, so a row that differs in the gate's tree is still compiled there. `compare` must show 0 DIFF first (2026-12-23: 4,559 rows, 0).

## 2026-12-23 coordinator: merged gate and builder tools (NE4, GEN6, account B)
- **A typed-in address becomes a name: NUMBER_SYMBOL.tsv** (address, offset, number, symbol; `kit/number_symbol.py`). HEAD's object and Fable.exe hold the number at that place, the new object names a symbol there, and the
  tables give that symbol this one address. Step 7d proves each line, and every line must be used. The row goes from MATCH to RELOCATION_MATCH. A class table (`??_7`) is refused until its own tool is in.
- **A text constant becomes a named variable: TEXT_SITE.tsv** (address, offset, head_text, new_symbol; `kit/text_site.py`; owner, 2026-12-25: "Yes allow with proven"). For a row where HEAD names a
  text (`??_C@`) at a place where Fable.exe holds a named variable (first: 0x008D7C20 +0x4C, `""` that is `CCharString::NullChar`). One line per place, written by the author beside KIT.tsv. The variable needs one
  binding that HEAD has already, that address in Fable.exe at the place, its name in `naming/status/NAMES.tsv` and in a PDB name set; the text has to stay at the function's other places, which all hold one other
  address; the grade is RELOCATION_MATCH before and after; no EH funclet row. The README cites the PDB. One text for another text stays refused, and so does a stand-in name for the variable.
- **`leafeq_eh.py --data-addend`**: DATA_ADDEND.tsv (R-B2-1) for EH funclet rows too; same rule, no new exception.
- **`lmap.py`**: a code label that is only the target of a jump gets a stable key (account B, lmap_goto).
- **`strongdef_check.py`** follows include rows through every step to the unit that is compiled (account B, strongdef_chain).
- **`respell_batch.py`** (account B): a gained header warning in a test is a note, as in the gate; CATALOG_EDITS.tsv flags and OFFSETS.tsv beside the KIT.tsv; a funclet row without a self line; an unused copy under a name the kit takes away
  is skipped under the conditions of `agents/B/tools/respell_retired_copy/README.md`.
Whole gate with these tools: NE3_PLAIN_ADDR_1 (KIT_NE3_PLAIN_ADDR_1_GATES_PASS, 2026-12-23).

## 2026-12-23 owner decision: harmless copies may stay; three editors
Asked "May the harmless copies stay as long as our matched version always links first, and should I start the three editors on the finished fixes?", the owner answered "Yes, start three editors". The question had been explained as: about
6,700 functions have an extra copy that behaves the same in tests and was only compiled differently; "a check confirms that before every build". The coordinator reads the answer as a yes to both parts and has told the owner so.
- **Covered:** a pick-any copy under a landed function's name whose bytes differ from it and whose behaviour is the same: shown per copy, by RS4's list (CAUSES.tsv, COPIES_CAUSES.tsv: behaviour "same") or its emulator run for a new copy. Such a copy may be used
  by the object it stands in. It may stay beside a home that becomes pick-any (RS4 HOME_SAME), which amends S2_SELFIX-5 for these copies, and a kit may bring one if the row's own function and class tables become right by it (RS3 `*_copy.diff`).
- **What counts as shown (2026-12-23 16:10, after a finding of account B).** RS4's word "same" is not enough by itself: RS4/COVERAGE.tsv.gz gives per copy the blocks of code that its runs reached. Of 11,360 "same" copies 8,955 had every block run in both functions; in 2,405 some block never ran
  (745 of these are used and not just the same text under other flags). A copy counts as shown when (a) every block ran (`all_blocks_run` = yes) and, for map, set and tree functions, a control with one mistake at each place finds every one or a directed test runs on ordered trees; or (b) a directed test with such a
  control shows it; or (c) home and copy come from the same source text and differ only by flags or pragmas, and the README says so. All others are "not decided". A home's change to pick-any needs this for every differing copy of the home.
- **Condition:** the landed row's object stands first in the link order for that name, and the first-wins check passes before every link (no function reached by landed code may take a copy that behaves differently).
- **Not covered:** copies that behave differently or were not decided (RS4 HOME_DIFF, 562 undecided). They are cured, or asked about one by one.
- In a kit: DIFFCOPY_OK.txt names each copy (home, row, "same behaviour", where shown); main reads it and ships with the override. Gate steps stay as they are; a gate change goes the usual way, with a test that refuses.
- **Gate and builder read these copies now (account B's tool, 2026-12-23).** `coordinator/kit/harmless_copy.py` holds the conditions; gate step 5 and `respell_batch.py build --harmless DIR` call the same `check()`. A gained copy passes only when the kit has its line in DIFFCOPY_REF.tsv, its proof
  line in DIFFCOPY_OK.txt (fixed form, head of the tool; hash from `harmless_copy.py hash SYMBOL OBJ`) and a README line "Cures tried for 0x<ROW> 0x<HOME>: ...", the row's own function and class tables are right, and the home stands first in `rebuild/oracles/link_order.txt`.
  A copy that nothing in its object refers to may pass the same way, with the same proof (2026-12-23, for 0x006DAEC0, 0x00801570, 0x008015B0; the owner allows unused copies); PK_DEBT.tsv stays the shorter way where a landed row already emits the identical copy.
  A no-home copy that the row reaches only through accepted harmless copies is treated as with PK_DEBT copies: it clears by an `emitter:` booking that comdat_cmp finds IDENTICAL, never without one.
  The gate cannot check two things, so the reviewer does: that the numbers of the proof are true (run the emulator test again on the pair) and that no declaration would have cured the copy.
- **An inline flag for the copies of a row (coordinator, 2026-12-23, asked by account B for 0x0070B240).** First choice: a copy with the same behaviour stays as it is, no flag. If a used copy behaves differently or is undecided, a landed header opt-in together with
  `/d2inlT<N>` may cure it under the owner decision of 2026-11-08 (order of preference 2), although the row's own function needs no flag. Conditions: own function equal; every COMDAT that changes and has a home becomes comdat_cmp IDENTICAL to it (README: before and after);
  none that was identical stops being so; class tables unchanged; smallest N with the tried range; the `// Inline-budget:` line names the sites and says that the flag serves the copies. Each row by itself; the first kit of this form is small and goes to main for a look.

## 2026-12-23 21:41 owner decision: a used copy that differs is fixed, unless retail has it
Asked (in account B's session, for the four used copies of B_LEFTOVER_1 in landed rows outside the kit) whether tested harmless copies that are in use may stay, the owner answered: "If retail has those slightly different copies, they should stay, if not they should be fixed".
- **Used copy, form found in Fable.exe** (its code, call targets masked, stands there as this function): it stays, with the address in the README.
- **Used copy, form not found:** it is fixed in the kit that turns the home pick-any, or the home waits. This holds for copies in landed rows outside the kit too: such a row comes into the kit. `ship.sh` keeps its stop; no exception is added.
- **Unused copies** stay under the owner's earlier decision ("Allow unused copies").
- **Said again by the owner at 21:45 in A's session:** "If retail has those harmless copies you can keep them". So a used copy that retail does not have is never settled, however well it is tested.
- **Copies that nobody can fix yet** (every cure costs the row's own match, or makes a class table wrong): a kit that makes something else right may still land with them, with "Cures tried" and proof as before, but they count as OPEN work, not as accepted. The list is `name_risk/research/used_copies/USED_COPIES.tsv`.
- **Tools:** `coordinator/inretail.py OBJ SYMBOL_PART` (one copy), `coordinator/used_copies_scan.py`, then `used_copies_refs.py` (all pairs of link_order_first.tsv, half a minute each). A copy is "used" when something in its own object refers to it; the column `name_used` of link_order_first.tsv says only that the name is used somewhere. A shape found elsewhere is no proof: the call targets have to be this function's. Fable.exe holds one version per name; copies that retail's linker threw away cannot be seen in it.
- Kits that have landed or stand in the queue are not opened again for this; their used copies go on the editors' lists.

## Wide text is `unsigned short`, mangled `G` (owner, 2026-10-29; repeated here 2026-12-23)
`docs/journal/FINDINGS_LOG.md`, "Owner decision REVERSED": no `/Zc:wchar_t`, no `__wchar_t`. A landed name takes the `G` form of the PDB name (`PB_W` in the PDB is `PBG` here, `_W` is `G`); the PDB's `_W` spelling stays in labels only. Neither a coordinator nor an editor can change this.
Prepared edits that must be read this way: RS3 H_NAMES 0x00404F60 and 0x00405020 (keep `PBG`), RS6 HR 0x00401490 (`?GFStringsAreEqual@@YI_NPBG0@Z`). Two landed rows still have `_W`: 0x00A10390 and 0x00A10310.

## 2026-12-26: a slot of a class table has the name of the function's own row
Found by account C (0x00B215A0, slot 28 of 0x012A0B14). `vtgate2.py` (gate step 6) took a slot name as right when any landed row binds it to the address; the function itself could have another name, and a link would not find it.
Now the name must be the one of the function's own landed row (self_symbols.tsv with the kit's lines, else the full `// Leaf:`), or the slot is BAD: put the function's row into the kit, or give the table's row a line in VT_ACCEPT.tsv that names the later kit.
A deleting destructor that the object brings itself is found by a link, so another name of its row is only printed (`HOME_NAME`; 645 of 2,625 tables with type information have such a row at HEAD). A kit about class tables should cure those rows too.

## 2026-12-23: every change of a row's COMDAT selection is reported
Finding of NE4: ten rows of NE3_ITEM_LISTS_1 went from NODUPLICATES to ANY and the gate said nothing, because `home_change.py` measured only the rows that HOME_CHANGE.tsv names. Step 7d now measures every row and prints `SELECTION_CHANGE`
lines (`land_*/SELECTION.txt`); it reports, it does not stop. Such a change is harmless as long as every other copy is equal, which the new-self check of step 6b has to show.
- **From pick-any to strong (2026-12-26, proposed by account C):** each such row needs a line in the kit file `TO_STRONG.tsv` (address, reason), else step 7d stops. The reason says why the function was not inline in retail, for example its place among the file's written functions in the PDBs;
  a function that the type records flag as compiler-generated stays pick-any. 0x00457F73 had landed as strong by mistake (C_DEFTAB_3F).
- Template functions, members of a class template and deleting destructors (`??_G`, `??_E`) are pick-any by the compiler's own rule: name them in the README, no line in HOME_CHANGE.tsv.
- Every other row (an inline function of a shared header) is listed in the README with the places where Fable.exe has it inline, and goes into HOME_CHANGE.tsv after the coordinator has put it on the MAY list, as before.
- **From strong to pick-any without a line (2026-12-27):** step 7d stops it now (`home_change.py --report`). No line is needed for template functions, members of a class template, deleting destructors, `_$E<n>` and rows from 0x0120F000 on (EH funclets follow their parent).
- To get a row on the MAY list, name the places and run `coordinator/kit/inline_places.py HOME:PLACE,PLACE`. "The place does not call the home" and "the object at the place holds a copy that nothing calls" are no proof: a place that never uses the function looks the same (three rows were accepted by mistake that way on 2026-12-23,
  found by account B). The tool therefore looks for what the home itself refers to. FOUND is the evidence; READ IT means that a person compares the instructions and quotes them in the README; MISSING needs an explanation in the README (for example a base class's table store that the derived constructor overwrites), else the place does not count.
  Without a place the home stays strong and the callers only declare it.
- A destructor or copy constructor that falls under the four conditions of the 2026-12-19 rule (compiler-generated in the PDB type record) needs no inline place. The static `_$E` functions of a source file are named in the README only.
- A copy assignment that the PDB type record flags as compiler-generated is pick-any in retail, so its home may turn pick-any without an inline place. The body stays written out behind an opt-in: the owner's rule on implicit forms names destructors and copy constructors only.
- The same holds for a default constructor (coordinator, 2026-12-23, 0x00B80660): flagged as compiler-generated in the PDB type record, it is pick-any in retail and may go on the MAY list; its body stays written out, for the same reason as a copy assignment's.
  **Exception, older and by the owner (R1, 2026-12-06; found again by account C 2026-12-26):** asked about the default constructors of the tier-1 `Alloc` factories (definition classes, state groups, modes, scripts, things), the owner answered:
  "For the constructors you asked about, do them the way retail does if possible". So for a class with an `Alloc` factory: where Ego_r.pdb and FableWin.pdb both mark the default constructor compiler-generated, the class declares none, the `Alloc` row relies on the implicit one,
  and the constructor's own row is a thin row of it; where they mark it written, it is declared, with the PDB's access; a row whose bytes need the declaration keeps it and says why. Full text: `git show d017618a07:rebuild/candidates/manual/pending/2026-12-06_alloc_factories/README.md`, section "R1 ruled"; docs/HANDOFF.md.
  **Classes without an `Alloc` factory (owner, 2026-12-26, in A's session: "Allow both if retail supports them"):** the same now holds for every class, when retail supports it: Ego_r.pdb AND FableWin.pdb mark the default constructor compiler-generated (the attribute bit 0x100),
  the row's bytes and call targets stay those of Fable.exe with the constructor left out, and nothing in Fable.exe speaks against it (for example a store of a plain member that no compiler-generated constructor makes). A class that only one PDB has, or a record that differs between the two, keeps the written form; ask with the address.
  The switch that leaves the declaration out stands in the shared header. The home still needs its line on the MAY list. Landed rows with a written empty body are not opened for this alone; a kit that touches one of them converts it. (0x00B7A880 and 0x00B7ADD0 landed in this form a few minutes before the answer; it covers them.)
- A caller that matches only when the compiler sees the callee's body, although nothing expands it, shows that both stood in one source file of retail. The first choice is therefore one unit: home and callers in one source, in retail's order, the callers' rows thin (OPTION_S.tsv). The home then stays strong and the callers lose their second definitions.
  Only where the unit is shown not to work (the README names the row that loses its match, with the byte counts) does the coordinator decide on a pick-any home, row by row; every other copy has to be identical.
- The PDBs' object files are evidence too, better than an inline place (account B, 2026-12-23): `ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`, `egod_carved_functions.tsv` name the object that supplied each function. A function written once in a source file comes from the same object in every build.
  If two builds took it from different objects, it stood in both, so it was inline in a header: the home may turn pick-any. The same holds for a member that comes from an object which has nothing to do with its class (CScriptThing::MsgGetThingsKilled from global_console.obj). The same object of its own class in every build speaks against it (LHHttp.obj): then the unit comes first.
  First rows: 0x007F9660 and 0x007F9E70 (tc_targeting_spirit.obj in Ego_r, tc_targeting_player.obj in FableWin and Ego_d); 0x007F9480, private member of the same class beside them, absent from Ego_r where its caller is twice as long; 0x00789238 (tc_trap.obj; the class's other constructors stand in three more unrelated objects).
  `coordinator/kit/obj_homes.py HOME:PLACE,PLACE` (run in the repo root) reads the three lists and gives the verdict. INLINE is enough for the MAY list. OWN OBJECT ONLY is not: a plain function of the same source file is expanded there too, so the home stays strong and the callers that expand it belong into its unit. LOOK needs a reader.
- The place INSIDE the object is evidence as well (coordinator, 2026-12-23, 0x009EEA10): VC7.1 writes a file's ordinary functions in source order, an inline member only when something needs it. If home and place come from the same object ("LOOK" or OWN OBJECT ONLY), read the neighbours in the function lists and in Fable.exe:
  a function that stands behind its first user in FableWin, and among the template instances at the end of the object in Ego_r and in Fable.exe, was inline. Both signs together with a FOUND place are enough for the MAY list; one of them is not. A function that stands with the file's ordinary members stays strong.
- **Source lines come first (coordinator, 2026-12-27).** FableWin.pdb and Ego_r.pdb carry the source file and the lines of every function: `coordinator/srclines.py PDB EXE OBJ_FUNCTIONS.tsv 'object.obj:first-last'` (or a part of the name). Look there before any argument from places:
  a function on a line of a HEADER was inline: enough for the MAY list by itself. A function in a .cpp file, in the order of the lines among the file's other functions, is an ordinary one and is strong. One in a .cpp file that stands out of the order of the lines (behind its first user, among template instances) was written inline or in its class there.
  Use FableWin.pdb; folded functions of Ego_r.exe have the lines of another body. Fable.exe decides where the two differ: a function it holds expanded in ANOTHER source file was in a header there, whatever the debug build says (0x00487520).
  The place in Fable.exe is no sign of the form at all: an optimised VC7.1 object has callees before their callers, and the same order for the ordinary and the inline form (compiled here 2026-12-27). So "among the template instances at the end of the object in Ego_r and in Fable.exe" above does not count any more.
- Link order (2026-12-23): `rebuild/oracles/link_order.txt` is the order of the objects in our link, one row address per line (retail's address order, changed only for retail's start-up order, `link_order_startup.txt`, and where a home has to stand before a copy); the catalog's order means nothing. link.exe keeps the first pick-any copy it meets, so a harmless differing copy may stay only when its home stands earlier in that file.
  `rebuild/oracles/link_order_first.tsv` lists these pairs (home, object with the copy, function). A kit that brings a new pair whose home stands later adds its line there and does not edit link_order.txt; the coordinator orders the file again, and a ring (each wants to be first) refuses the pair. Whoever lands a new row (a function without an object so far) puts it at its address.
  `coordinator/order_link.py HOME:COPY ...` tells whether pairs stand right (exit 1 = wrong, missing row or ring); the coordinator adds `--write`. A thin row has no line: its object is that of the row it includes, so that row counts. When a kit turns a landed row into a thin one, its old line stays behind for a while; the tools do not count it, and the coordinator takes such lines out with `order_link.py --thin --write` (2026-12-27: 1,937 lines). Pairs that no order can satisfy stand in `link_order_rings.tsv`; no new one is added, the copy is cured.

## 2026-12-26 section alignment 16 -> 1 at a multiple of 16 (owner)
- **Owner, 2026-12-26 (in A's session): "accept spacing rule as long as it doesnt cause the code to be different from retail".** The question was whether the landing test
  may accept the 15 listed functions when all three conditions hold.
- leafeq.py R1d (gate step 7d) accepts the change only when size, bytes, relocations and every other section flag are equal, the row's step-4 grade equals HEAD's, and:
  A. no filler byte stands before the function in Fable.exe; B. ten function starts that are no multiple of 16 lie on each side of it before any filler byte;
  C. HEAD's `rebuild/oracles/size_stretch.tsv` lists the row with its symbol, with alignment 1 in FableWin.pdb or Ego_r.pdb and no other value in either.
- The coordinator adds a row to that file with `kit/size_stretch.py table` (needs both PDBs); a kit cannot add its own rows, and a name in neither PDB is not listed.
  A row beyond the 15 needs the same proof and is named in the log. Evidence: `link_first/agents/C/state/align_check_2026-12-26/REPORT.md` (2,501 right, 0 wrong).
- 1 -> 16 was refused until 2026-12-28 (alignment debt, ruling A of 2026-12-20); see the next section.
- **0x00415E50 (owner, 2026-12-28, in A's session, by the three tests below):** condition B in a second form for this address alone. It stands at the beginning of the functions of main_game_component.obj, so there
  is one start of alignment 1 before it and not ten. Its line in the list has a fifth column with its neighbours in the manifest (0x00415E17, 0x00415E67): both of the same object, both no multiple of 16, no
  filler before either. Between the row and the second one stands ~CNetworkServer 0x00415E62, which has no row; it is no multiple of 16 either. Another address needs the same evidence and its own line by the
  coordinator, named in the log and to the owner.

## 2026-12-28 the three tests for decisions (owner)
- **Owner, 2026-12-28 (in A's session), asked about one exception in the landing check: "for decisions like this just remember that it needs to match retail, match retail behavior, and be clean portable c++".**
- So a question of this kind (may one row land although one check does not fit it?) is decided by three tests, all of them: the row matches Fable.exe (bytes, and what Fable.exe shows about its place); it behaves as retail
  does; the source is clean, portable C++. Account A (the coordinator) decides, in its own session, writes the evidence into the log and tells the owner each time. C asks A;
  no other session grants an exception, and the lists size_stretch.tsv, pad_align.tsv and slot_copy.tsv stay A's.
- It is no licence to weaken a check. An exception names one address and its evidence, a check stays as strict for all others, and what fails one of the three tests is not landed. Rules that ask for the owner's word on
  something else (new asm, made-up names, functions without a row, `main`) stay as they are.

## 2026-12-28 section alignment 1 -> 16 where Fable.exe has filler (owner)
- **Owner, 2026-12-28 (in A's session): "Allow with proof".** The question was whether the landing check may accept size-to-speed spacing where Fable.exe shows it, with the conditions below. In C's session the owner
  answered the same question for 0x007FC800 with "allow where retail has evidence" (reported by C).
- leafeq.py R1e (gate step 7d) accepts HEAD alignment 1 -> new alignment 16 only when size, bytes, relocations and every other section flag are equal, the row's step-4 grade equals HEAD's, and in Fable.exe:
  a. the function starts on a multiple of 16;
  b. from the end of the function before it to its start stand 1 to 15 bytes, all 0xCC. **This is the proof:** link.exe 7.10.3077 pads only before a function of alignment 16 (test link of 2026-12-28: 60 functions
     of alignment 1 had no filler, 63 of 64 of alignment 16 had it). A function before it without a row, or from a library, proves nothing, so the row is refused;
  c. from its end to the next multiple of 16 stands at least one byte, all 0xCC. The owner's condition, no proof: it shows the alignment of the next function. A function that ends on a multiple of 16 is refused;
  d. HEAD's `rebuild/oracles/pad_align.tsv` lists the row with its symbol and these places.
- The list has the rows of size-compiled files that Fable.exe has filler for (231; many have alignment 16 already, and for those a line does nothing). A kit cannot change it (the gate stops). When a kit gives a listed row another name, or needs a row that is not listed, ask the
  coordinator in the log; the lines are made with `kit/size_stretch.py padtable`, never by hand. No row passes this rule and the one for 16 -> 1 (measured over all rows).
- An inherited `#pragma optimize("s")` that was kept only for the alignment debt can go now. The rest of the object changes with it: the copies in it are checked as always.

## 2026-12-26 the GameCODA library's records decide the form of a function (owner)
- **Owner, 2026-12-26 (in A's session): "Allow all with proof".** The question was whether the records of the GameCODA library may decide the form of the constructors 0x00C3D970 and 0x00C3CEA0, either for just these two or for all with the same proof;
  "all with the same proof" was put to the owner as functions where the library's records are this clear and our code still matches Fable.exe exactly. In C's session the owner answered the question about the two (reported by C, 21:34 UTC): "They may follow the form if retail did it that way".
- It holds for a function of GameCODA only (a class of `CODAApi.lib` / `CODAApiDbg.lib` 2.10), and only when all of these hold, each cited in the README:
  1. **The record.** Compiler-generated: the type record in `CODAApiDbg.lib` has the attribute bit 0x100 (0x103, 0x107); the class then declares no such function, a default constructor included. Or written in the class body: the record has no such bit,
     both libraries hold the function as a pick-any COMDAT (selection 2), and in the debug library the functions of the same .cpp file stand in the plain code section. A function with selection 1, or in the plain section, was written in a .cpp file: strong.
  2. **The bytes.** The function in `CODAApi.lib` equals Fable.exe over its whole length, relocation fields masked, and each relocation names the function or table that stands at the address in Fable.exe.
  3. **Fable.exe agrees.** It has the function expanded in a function of another class or file, or a table or call holds its address, and nothing in it speaks against the form. "Retail did it that way" is the condition; the library is another version, so say what differs (slots, offsets).
  4. The row's own bytes still equal Fable.exe, and the coordinator has read the proof and put the address on the MAY list (home_change.py) by hand. An address beyond the two is named in the coordination log.
- It decides form and selection only: no names, no library grade, and nothing for libpk, whose code is in neither library. The five reverb rows and the six mixer functions stand on their own answers.

## 2026-12-26 a differing copy in a slot of a class table (owner)
- **Owner, 2026-12-26 (in A's session): "Allow both if retail supports them".** The question was whether the landing tests may accept one data stream copy: `??_GCMemoryDataInputStream@@UAEPAXI@Z` with 36 bytes in slot 0 of the class table 0x0123675C, in the objects of the file of 0x00993B50, while its home 0x00485420 has 30.
- **Retail supports it.** Three constructors of the class (0x00994930, 0x00995EE0, 0x00995F50) store the table and stand in lib_data_stream.obj in both PDBs, so that object held the table and the deleting destructor. In the address range of that object (0x00993AF0 to 0x00997410) Fable.exe expands ~CDataStream 14 times and calls it 0 times;
  outside it there are 91 calls and no expansion. Ego_r.pdb's build: 12 expansions and 0 calls inside, 141 calls and no expansion outside. (Two more stores of its table 0x0129A69C are the constructor 0x00993AF0 and the destructor itself.) The sisters 0x00996EA0 and 0x00996ED0 are the 36-byte form. The linker kept the 30-byte copy of an earlier object, as ours does. That the dropped copy existed is concluded from this; no PDB lists dropped copies.
- **What the gate does.** `harmless_copy.py`, condition b): the object may read GATE2 BAD when the one wrong line in all its tables is a slot that holds this very copy, and HEAD's `rebuild/oracles/slot_copy.tsv` lists table, slot, home, symbol, source file and the hash of the copy. Conditions a), c), d) and e) stay (proof, order, hash, cures tried). Step 6 wants the VT_ACCEPT record of the row as before.
- The coordinator writes that file by hand; a kit cannot (it is read from HEAD, and the gate stops a kit that changes it). Its one line, for this copy, was written on 2026-12-27 after the coordinator had compiled the kit's own file; if that file's text changes the copy, the hash no longer fits and the line has to be checked again. Another line needs the same kind of count in Fable.exe and the owner's word for that address. The copy stays OPEN work, and the kit says so.

## Retail's copies stay (owner, 2027-01-02)

Owner: "make sure that if retail has a copy then we should have a copy. dont change a copy to to point at another function unless retail does so".

- Every function address of Fable.exe keeps a function of its own in our code, with its own row, also when another address has the same bytes. Two addresses are never made one, and the link runs with /OPT:NOICF.
- A double definition may go only where Fable.exe has the function once: its name stands at one address. A unit that takes the place of several files must hold the function of every address of its rows, each equal to Fable.exe with every call target.
- Where the name of a double stands at two or more addresses, it is a wrong name first: each address gets its own name, then the definitions are looked at again.
- A call goes to the address to which it goes in Fable.exe; where Fable.exe has the body written out at the place, ours has it written out too.
- Check before every kit that takes definitions away: names of NAMES.tsv with more than one address among the functions that go; the list must be empty. README gives the count.
