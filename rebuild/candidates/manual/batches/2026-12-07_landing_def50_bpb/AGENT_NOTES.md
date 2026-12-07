# Agent DEF50 (2026-12-07): the naming lane after DEF49 (worktree wt_DEF50)

## Status
Runs ready in `runs/` (land_scripted format, each with README.md, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv, EXPECTED_MOVES.tsv, evidence/):

| run | rows | what | moves |
|---|---|---|---|
| bpa | 6 | R48-3 category B: y-off scoped to the row function + CActionParam inline-dtor opt-ins (no header) | 0 |
| bpb | 11 | R48-3 category B for the NF364 YOFF_TU rows: same, plus the add-only CCountedPointer.h twin `..._RESET_SIZE_BODY_SON_TU` | 0 |
| nfa | 1 | 0x0045C91D respelt to FableWin `??$GFSerialiseMapBinaryOut@JKU?$less@K@std@@@@YI..@Z` (already bound there) + port onto the shared template | 1 |
| nfb | 2 | F49-3: 0x00578A8D is `?ReleaseData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXXZ` (FableWin); 0x00570332 joins batch A | 1 |
| f5 | 3 | F49-5: 0x004E3210 / 0x004E32F9 / 0x004E4552 store the vftable through the inline ~CDefPointeeBase (bound ??_7CDefPointeeBase@@6B@) in place of the made-up ?g_vtbl@@3HB | 0 |

Held: Q49-1 (held/q1: newly NEQ includers, Q50-1); 0x0047E196 (category B, no scoped form); 0x005A3E47 / 0x005A79E6 (HEADER_POLICY at HEAD);
0x004EBA84 / 0x004E281F / 0x004E5EEC (F49-5, HEADER_POLICY: a local class where an engine header exists; the full port is blocked by
made-up member-dtor callee selves); the 4 C-pragma objects and the 17 /O2 objects (Q49-3 evidence, Q50-2).

## Landing order
Suggested: bpb, bpa, nfa, nfb, f5 (no run depends on another).
- bpb: apply HEADERS/engine/CCountedPointer.h (add-only) first.
- nfa: pull T3 first (`runs/nfa/T3_PULL.tsv`, the exact nf303 line keyed 0x0045C91D; land_check with `--release-t3 nf303`); relabel 1 line.
- nfb: TABLE_CHANGES (1 delete, 1 add), relabel 1 line, and remove the descriptive_names.tsv line in DESCRIPTIVE_REMOVE.tsv
  (its measured move 0x00578A8D agree_descriptive -> agree_pdb assumes that removal). No run depends on another (each run's orig/ and head/ are HEAD).
Net moves: exactly 2 (runs/EXPECTED_MOVES_ALL.tsv).

## Scope 2: R48-3 continued (runs bpa / bpb; q3/; held)
- **Category B recipe** (gen/bprobe.py `scope,son,dtor`): drop every `optimize("y", ..)` line, put `y off` before the row function and
  `y on` after it, swap NF364's `..._YOFF_TU` for the new `..._SON_TU`, and add the CActionParam inline-dtor opt-ins the object needs.
  19 of 20 objects: leaf identical, every ??_G copy EQ under the simulated binding, 0 EQ->NEQ on any symbol, 4-9 NEQ->EQ gains each
  (list insert / _M_create_node, `operator new(size_t, void*)`, CCountedPointer ctors / DeleteData, ...).
- **Why the SON_TU twin.** NF364's block restores `y off` after itself by contract. With the row's file-wide y-off gone, every header after
  CCountedPointer.h was still y-off and the ??_G copies stayed frame-pointer (probe1/probe2: scope alone and "keep the top y-off, y-on after
  the includes" both failed). The twin defines the same specialization with no pragma (the state there is the owner's, s on + y on).
- **Not a header-placement rule.** 0x0047E196 includes every header at the command-line state and still emits /Os frame-pointer ??_G
  copies; 0x00577AC0's s-on placed before NUISystem_CActionParamSLONG.h fixes the SLONG copy but turns CVectorMap::LowerBound NEQ. The
  state a pick-any copy takes is not simply the state at its header definition; probe before generalising.
- **Held:** 0x0047E196 (scoping breaks 3 EQ copies; y-on at the end of the TU does not fix the ??_G); 0x005A3E47 / 0x005A79E6
  (HEADER_POLICY at HEAD, held/bp/ has their recipe sources); the 4 left-out A rows with a changing leaf and 3 HEADER_POLICY A rows (not
  attempted); 0x00570332 is in nfb.
- **Q49-3 evidence (q3/, Q50-2).** Per copy, `Q49_3_BY_OBJECT.tsv` (36 lines) / `Q49_3_COPIES.tsv`:
  - Compiled in the row's own TU with the retail-form inline dtors (catalog flags; leaf unchanged on all 22 objects, q3/probe_dtor.txt),
    29 of the 33 category C / C-pragma copies are the /O2 inline body, and that body is byte-identical (relocations masked) to retail's
    own /O2 copy of this family at 0x0054A480 (CActionParamFloat ??_G). 4 copies (0x00535AB0 / 0x00535AC0 / 0x0054DF50 base, 0x00544D20
    ULONG) still call the dtor out of line under those rows' own macros.
  - Retail (q3/RETAIL_SCAN.txt): all 13 .text references to 0x0122F83C named. The four spelling addresses hold the /Os body (29 bytes,
    `pop ecx`); 0x0047CEF3 (EBOOL) has the same /Os body; 0x00485524 (CActionParamCCountedPointer, /Os `pop ecx`) and 0x0054DB10 (String, /O2
    `add esp,4`) destroy a member first and store the vftable after it; 0x0054A480 (Float) is the only /O2 body of the bare-vftable-store
    form; the three `mov [esi+0x18]` are the CComponent ctors. No /O2 or frame-pointer body of the four classes exists, so
    retail's linker kept the /Os COMDAT and discarded every /O2 one.

## Scope 1: Q49-1 (held; held/q1/, Q50-1)
- Header: held/q1/HEADERS/engine/CSubDefClassBase.h (no dtor declared; DEF49's opt-in becomes a no-op).
- Object census of 4,368 includer objects (the header-closure grep, DEF49's 6 extra tests, and 141 Option S `.cpp` includers), each
  compiled with HEAD headers and with the overlay: 4,199 identical, 161 order / alignment only, 2 `$SG` label numbering only, 2 test
  `main`s changed, **4 row leaves newly NEQ** (0x00682810, 0x00603000, 0x00680050, 0x007CCF50: two loads swapped; HEAD = retail),
  0 newly EQ. Held as the brief says; Q50-1 asks about a keep-declared opt-out for those 4 rows (not built).

## Scope 3: F49-5 (run f5; held/f5)
- The six rows store 0x01230BA0 through the made-up `?g_vtbl@@3HB`. No new table line for it (a made-up spelling). The edit: the inline
  `CDefPointeeBase::~CDefPointeeBase()` of engine/CDefPointeeBase.h emits retail's `mov [esi],??_7CDefPointeeBase@@6B@ ; call ??1CResource`.
- 3 rows land (strict-clean now; HEAD was HEADER_POLICY for all six). 3 held: engine headers exist for their classes, so strict rejects
  the local class; the full sm-form port needs the +0x28 member dtors' made-up selves respelt first (NAME_FIXES.tsv).

## Scope 4: DEF49's NAME_FIXES
- 0x0045C91D: run nfa (FableWin one PDB; retires T3 nf303 keyed 0x0045C91D: land with `--release-t3 nf303`, REL=nf303 in lcrest).
- 0x00578A8D: run nfb. Structure decides between the two FableWin spellings: 0x00578E4A is `jmp 0x00578A8D` (the dtor stub), as the
  CAction / CComponent pairs. The ??1 line goes, the ReleaseData line comes; the descriptive_names line goes.
- 0x0041C88F (self + `??_7CActionParam@@6B@` binder): waits on Q50-2, with 0x0047CEF3 (EBOOL) and 0x0054A480 (Float), both FableWin
  one-PDB spellings (NAME_FIXES.tsv).
- New: 0x004292C0's made-up self (STLport `_M_increment`, already bound); the F49-5 member-dtor selves.

## Scope 5: not attempted (context). HELD.tsv lists it.

## Header-set check
- Changed: engine/CCountedPointer.h (bpb, add-only `..._SON_TU`). CCountedPointer.h and the NUISystem headers are the def lane's
  (BRIEF_DEF32 / DEF33 chain); not in BRIEF_BEH57's set (NScript, NCreatureMode, CAIStateGroup, plus BEH56's).
  hdrcheck2: default=same and every pre-existing macro =same; includers 14,812/14,812 same.
- held/q1: engine/CSubDefClassBase.h (DEF set), not handed back as a run.

## Gates run (per run; READMEs and evidence/)
Strict grades (HEAD and new, ns and st); relsym; ppcheck; pk_all vs HEAD (gates.sh) plus the `--addrs` simulation; vtgate2 new vs HEAD;
hdrcheck2 and the includer compare (bpb); the R41-1 census (nfb: CComponentContainer, 30 + 2,228 sources; bpa/bpb/f5/nfa: no binding change);
R52-1 links both orders (and f5 with its owner 0x0042D910); trkrun; the witness stage (15/15 table lines over the 23 rows); stock
land_check pre (screen OK, stops at the missing DEF50 claim line) and lcrest PASS on all five (nfa with REL=nf303).

## Process disclosures
- git: none. The shim is on PATH only inside trkrun.sh; land_check ran without it.
- Writes: only under $A. Processes: no pkill, no kill; every background job finished before hand-back.
- Landing marker: polled by cq.sh, cl1.sh, grade_run2, gates.sh, lnk.sh, wit.sh, lcall.sh, census2, q1obj (per source) and bprobe
  (per compile, after F50-3). Not polled: the vtgate2 / ppcheck / ppinc / objdump / coffeq reads.
- Evidence: address + mnemonic only.
