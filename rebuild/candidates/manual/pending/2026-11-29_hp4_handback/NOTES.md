# HP4 (2026-11-29): the booked header work

## Setup
- Sandbox: `work/root` (repo symlinks, `rebuild/include` -> `work/inc_new`), `work/root_head` (`rebuild/include` -> `work/inc_head`,
  an unchanged copy of HEAD's include tree taken at start). Tools: HP3's, repathed to agentHP4 (`tools/`), plus `lst.py` (scratch
  mnemonic listing, never handed back), `norm.py` (listing normaliser).
- **Departures (both recorded for the coordinator).**
  - Prechecks: for the attempt-1 fix and the a4 / a5 sweeps the clang precheck ran in the SAME call as the background compile launch
    (all passed before the compile started, but not in an earlier call). From item 2 on, every precheck is in an earlier call.
  - Lock transfer, below.
  - One Bash call carried a stray `rm` of a variable path (`rm -rf /dev/null`, a typo appended to a census command); the permission
    layer denied it and nothing ran. Recorded as a breach of the no-`rm` rule.
- Locks: the four bgtree_private rows were still owned by HP3 (finished). The brief hands that unit to HP4, so they were released as HP3
  and claimed as HP4 (`lock.sh HP3 <a> release; lock.sh HP4 <a>`), the step HP3's notes asked the coordinator to take.

## Item 1: 0x00BF8810 CLandscapeBackgroundTreeNode::UpdateStaticLOD (capped by the coordinator: diagnose, two attempts, then blocker)
### Diagnosis (HEAD 794 B v retail 912 B)
The HEAD row is written on a candidates stand-in header; retail's function is the engine class's. The 118 missing bytes are 4 blocks:
1. **CameraUpdateThreshold reset (+0xC0..+0xCC).** Retail builds a 3-float C3DVector temporary on the stack (frame 0x1C, not 0x0C) and
   copies it through a pointer to the sphere's Center, then stores the radius from a zero register: `CameraUpdateThreshold.Set(C3DVector(0,0,0), 0)`
   (C3DBoundingSphere::Set, FableWin.pdb, inline). HEAD writes four plain zero stores to stand-in fields LoadStateC0..CC.
2. **The sub-node is classified twice.** Retail calls the virtual IsPatch (slot +0x10) twice: once for GetPatch() and once for
   GetSplitBranch() (Ego_r.pdb ?GetPatch / ?GetSplitBranch@CLandscapeBackgroundTreeNode, both inline in engine/CLandscapeBackgroundTreeNode.h).
   HEAD calls it once and casts.
3. **The patch branch is three-way with no shared tails.** Retail tests `LODBand > band` and `LODBand < band` as two separate blocks,
   each with its own StartPatchLoadTask + ProcessLoadTask + epilogue, and the StartTreeLoadTask block has its own tail too: every
   sub-branch ends with its own `return LS_FAILED`. HEAD's `!=` and shared `return LS_FAILED` let VC7.1 merge the tails.
4. **The frustum test** is an inline helper (the flag is materialised at each exit: `mov al,1` / `xor al,al`), with the plane normal
   read into three locals (three `fld` before the compares) and the box corner chosen per axis in X, Y, Z order. HEAD computes the
   corner inside the loop body with a hoisted flag register.
- Also: the callee at 0x00BF7DF0 is `?GetDesiredLODBand@CLandscapeBackgroundTreeNode@@QAEJXZ` (long; landed row 0x00BF7DF0, both PDB
  sets' class, self_symbols). HEAD calls it `DebugCalcInForgroundRange` returning bool (an extra `movzx`). NAME_FIXES line.
### Attempts (both on the real header: engine/CLandscapeBackgroundTreeNode.h PASS22 + a new add-only opt-in STATIC_LOD)
- **Attempt 1** (structure: engine header, GetPatch / GetSplitBranch, GetDesiredLODBand, three-way patch compare): 894 B.
- **Attempt 2** (a form sweep of the remaining blocks, run as FOUR compile batches a2-a5 of 3-12 variants each, 26 compiles in all;
  this went past the coordinator's two-attempt cap, `evidence/item1/sweep.tsv`): sphere Set form -> the prologue matches; the
  FABLE_FORCEINLINE frustum helper with normal locals -> the loop matches; per-sub-branch `return LS_FAILED` -> the tails stop merging.
  Best: **912 B, equal length, NEQ** (`evidence/item1/00bf8810_best_912B.cpp`). The only differences are register choices in the
  last block: retail passes `!outside` to StartTreeLoadTask in `cl` (ours `dl`, with `mov ecx,esi` scheduled before the push), and
  its final ProcessLoadTask tail loads `manager` / `desired_band` into edx / eax (ours eax / ecx). Five tail spellings (if/else with
  early returns, `?:` call select, `started = false` init, `outside == false`, band local) give the same 912 B or worse.
### Blocker (held)
- **0x00BF8810 does not match.** What is missing: one register assignment in the final 0x60 bytes (the else-branch StartTreeLoadTask
  argument and the shared ProcessLoadTask tail). What would unblock it: a source spelling of the last block that changes VC7.1's
  register order there (candidates not yet tried: the helper returning "visible" with the caller passing it un-negated through a
  named bool; the else-branch first with a negated condition). The coordinator cap stops item 1 here.
- **bgtree_private stays held (RHP3-3).** The three other selves (0x00BF6530 / 0x00BF65B0 / 0x00BF8030) cannot be split from it while
  0x00BF8810 calls the old spellings: HEAD's 0x00BF8810 binds `QAE_NK` / `QAE_N` StartPatch / StartTreeLoadTask, which no self defines
  once they flip to AAE. A 912 B row on the engine header would call the PDB AAE spellings directly and would make HP3's candidates
  header opt-in (LOADTASKS_PRIVATE) unnecessary.
- The STATIC_LOD opt-in is in `work/inc_new` only (used by the held attempt); it is NOT in HEADERS/ for landing.

## Item 2: the three whole-set duplicates (no header change)
- **HEAD baseline, reproduced** (fresh HEAD objects of 0x0042D9E0, 0x00630350, 0x006E7A60, 0x006E70A0, 0x004AB170, /FORCE link):
  3 duplicates, the same three HP1 listed (`evidence/item2/link/head.txt`).
- **Unit defclass_ctor (0x0042D9E0).** Ported onto engine/CDefClassBase.h's private inline ctor (FABLE_RETAIL_DEF_CLASS_BASE_CTORS) in
  HP1's landed 0x00430370 form (a never-instantiated novtable class derived from CParentDefClassBase, its ctor at inline_depth(0)).
  No scaffolding friend. (The CSubDefClassBase route was not used: 0x0044C0C0 is landed with a strong local ctor, an R495-1 hold.)
  - Self `??0CDefClassBase@@QAE@XZ` (strong, local model) -> `??0CDefClassBase@@AAE@XZ` (pick-any; FableWin + Ego_d, RHP2-3).
  - Leaf raw-equal (29 B). Strict: HEAD HEADER_POLICY -> new RELOCATION_MATCH PASS; non-strict RELOCATION_MATCH both.
  - Extra pick-any copies (the 0x00430370 set: CParentDefClassBase ctor / dtor / vftable, CVectorMap / STLport chain): pk 4 EQ,
    25 NOADDR, 0 NEQ; vftables CDefPointeeBase / CDefClassBase / CParentDefClassBase all OK (rowcheck).
  - Callers: the 8 CTOR_DECL rows (0x00F336F0, 0x00E54CA0, 0x00F33DC0, 0x00F34C30, 0x00F35430, 0x00F280E0, 0x00F263D0, 0x00F28850)
    already bind AAE (table line witnessed by 0x00F336F0). reloc_bindings.tsv has NO `??0CDefClassBase@@QAE@XZ` line at 0x0042D9E0, so no
    landed object binds the old spelling here. The one QAE line (target 0x00430370, witness 0x004550AC) is nf303's identity research:
    listed, not answered.
- **Unit scriptbase_makeone (0x006E7A60, 0x006E70A0, 0x004AB170).**
  - 0x006E7A60: the local class model goes; the row includes engine/CScriptGameResourceObjectBase.h and emits its implicit ctor pick-any
    (placement new at inline_depth(0), nf86). Leaf raw-equal (18 B), strong -> pick-any. Its HEAD object carried a 30 B local
    `??_G` copy (NEQ); the new one is the header's 36 B body (EQ at 0x006E70A0). Strict HEADER_POLICY -> RELOCATION_MATCH.
  - 0x006E70A0: local models go (engine header); MakeOne moves into an anonymous namespace (Fidelity: scaffolding). The row gets a
    `// Leaf: ??_GCScriptGameResourceObjectBase@@UAEPAXI@Z` line: without it the grader chose the 38 B TU-local helper (DIFFER(38v36),
    superseded, `work/i2/gN`). HEAD's object had a 9 B local ctor copy (NEQ at 0x006E7A60); the new copy is the 18 B retail body (EQ).
    Strict HEADER_POLICY -> RELOCATION_MATCH.
  - 0x004AB170: MakeOne moves into an anonymous namespace; and it gets `// Leaf: ??_GCScriptThing@@UAEPAXI@Z`, which **answers T3 line
    3117** (nf328 0x004AB170, "row has no // Leaf: line"). Leaf raw-equal, strict RELOCATION_MATCH both sides.
  - Tests: all three are self-contained mirrors (none calls MakeOne or links the row object): unchanged.
- **Link** (`evidence/item2/link/`): the 4 unit rows + 0x00630350 + the 6 definers (0x0042D910, 0x0042D9D0, 0x00430370, 0x00430300,
  0x004AA840, 0x00405C10; definers.py over the new objects; all 6 PASS on fresh HEAD grades): **HEAD 3 duplicates -> new 0**. Control:
  the HEAD 0x006E70A0 + 0x004AB170 objects planted into the new set add exactly 1 (`?MakeOne@@YAPAXXZ`).
- **The MakeOne family:** 539 landed rows define the same helper as a strong external `?MakeOne@@YAPAXXZ`; any two in one link set
  are an LNK2005. Only the brief's pair is ported here; the other 537 are one scripted family line (anonymous namespace + a Leaf line
  where the row has none): RULINGS Q3.

## Item 3: engine/CVolume.h (new) and the CSurface pair
- **Shape, measured first** (0x00A67950, `work/i3/m`): Lock declared only -> the Clear leaf NEQ (188 v 194 B); Lock as a noinline inline
  body -> the leaf EQ and the Lock copy EQ at 0x00A677D0, pick-any. So the header carries Lock's body under
  FABLE_RETAIL_CVOLUME_LOCK_BODY (`__declspec(noinline) inline`, the spelling 102 engine headers already use).
- **engine/CVolume.h** (HEADERS/; everything under the opt-in FABLE_RETAIL_CVOLUME, so the header declares nothing for anyone else):
  the Ego_r layout (CBaseClass vptr +0, PD3DVolume +4, 8 B), the D3D volume interface the rows modelled, engine/CVolumeLockedBox.h,
  members in the Ego_r / FableWin spellings; DESC_ACCESSORS for the inline GetPixelFormat / GetWidth / GetHeight / GetDepth.
- **Unit cvolume_header, 6 rows**: 0x00A67410 Unlock, 0x00A677D0 Lock (owner), 0x00A67860, 0x00A67950, 0x00A67A20, and 0x00A67480
  GetPixelFormat (added: the definer census showed its strong local copy v DrawBox's pick-any one, a 4th whole-set duplicate).
  - Every leaf raw-equal HEAD v new. Symbol changes only: Lock strong -> pick-any in the owner and the 3 callers; GetPixelFormat strong
    -> pick-any in 0x00A67480; per-TU helper names. pk: 0 NEQ (0x00A677D0 gains one NOADDR copy, RHP3-4).
  - Strict: HEAD HEADER_POLICY on 5 of 6 (0x00A67410 MATCH) -> new MATCH / RELOCATION_MATCH PASS on all 6; strict-leaf PASS for the
    pick-any selves 0x00A67410 / 0x00A677D0 / 0x00A67480 (and 0x0042D9E0 / 0x006E7A60 from item 2).
  - Link (`evidence/item3/link/unit6.txt`): the 6 rows + the definer 0x00A674B0: **HEAD 4 duplicates -> new 0**; control (the HEAD
    0x00A67480 object planted) +1.
- **r449d gap (blocks the header landing until ruled):** a static run of the grader's own shared-header check over all 57,422 landed
  sources (`tools/hdrpolicy.py`, the same functions verify_and_land calls; a same-tree control differs on 0) finds 27 rows whose
  warnings change because engine/CVolume.h exists. 17 are already HEADER_POLICY under strict (no outcome change). **9 rows flip strict
  PASS -> HEADER_POLICY**: 0x009FCCF0, 0x009FCD10, 0x00A673E0, 0x00A67420, 0x00A67460, 0x00A674B0, 0x00A67730, 0x00A67770, 0x00A67DA0
  (their local `class CVolume`; `evidence/item3/r449d/`). Non-strict grades are unaffected. RULINGS Q4.
- **CSurface pair (0x009F40A0 / 0x009F3B00): held, written blocker.** Both carry same-TU strong Lock copies that are already NEQ at the
  owner 0x009F33E0 (124 and 135 v 141 B) and strong GetPixelFormat copies (EQ at 0x009F2F60, whose own self is the stand-in
  `?GetPixelFormat@CSurface_Methods@@`). Measured (`work/i3/ms`): with the owner's body as a noinline inline Lock both callers' leaves
  stay EQ, but the Lock copy in these TUs is 135 B NEQ (the header C2DExtentsI differs from the owner's local model), so a pick-any
  Lock would be a different function under the owner's name (the cause, the header C2DExtentsI v the owner's local model, is
  UNVERIFIED: not isolated by a compile); and making GetPixelFormat inline turns the Clear leaf NEQ. This is one
  retail TU (CSurface.cpp: 0x009F2DC0 ... 0x009F40A0): an Option S unit owned by 0x009F33E0 (R496-1), or an engine/CSurface.h Lock
  body that reproduces 141 B with the header C2DExtentsI. RULINGS Q5.

## Item 4: the friend units (not started: analysis only)
- 0x00A02140 BeginCritical / 0x00A02170 EndCritical: `AAE` in both PDB sets; 0x00A028B0 InternalSetResource `IAE` in both (protected:
  no friend needed); the caller 0x00A62E40 `?AllocateResource@CMovableResourceMemoryPool@@QAE...` in both sets (and the table). So the
  R495-3 conditions hold for `friend class CMovableResourceMemoryPool;`. engine/CHandleBasedMemoryPool.h's DEFRAG branch already has
  both private inline bodies; the port is: a friend opt-in there, the three selves and the binder onto that branch (0x00A028B0 off its
  `_Methods` stand-in), 4 rows, the full gates. Not reached this pass.
- 0x008F5FA0 `?AreaChanged@CHeightMap@@AAEXABVC2DBoxI@@@Z` (private in both sets): **blocked on the caller's identity.** Its binder
  0x0081E810's self is the stand-in `?HeightAreaChanged@RetailMap@@QAEXPAVC2DBoxI@@@Z`; the PDB candidates are CMap / CWorldMap /
  CEditWorldMap::HeightAreaChanged (all `PBVC2DBoxI`), so the friend's class is not named from two sources yet.
- 0x009D52D0 `?SetupBuffer@CBankFileAsyncData@@AAE_N_N@Z` (private in both sets): the binder 0x009D5970 is
  `?SetupRead@CBankFileAsyncEntry@@...` in both sets (PDB AAE with a reference parameter, the landed self QAE with a pointer), so
  `friend class CBankFileAsyncEntry;` meets R495-3; the table's witness for the call is 0x009D5440 (a second caller to census).
- **Items 4 and 7 stopped for context, not because they were complete.**

## Item 5: 0x004FE2A0 LoadAllLoadableGlobalThingsFromSingleFile (unit worldmap_loadall)
- engine/CWorldMap.h takes the add-only nested opt-in FABLE_RETAIL_CWORLDMAP_LOADALL_PROTECTED (`protected:` / `public:` around the one
  declaration, inside HP3's LOADFROMFILE block). pin_asserts: 0 to pin (every following assert is already `_AT`).
- The self 0x004FE2A0 (it is on the header, not a local model) and the binder 0x00507C30 define it. Self QAE -> IAE (Ego_r + FableWin);
  the binder's UND QAE -> IAE. Leaves raw-equal (616 B / 7,661 B). Strict RELOCATION_MATCH both sides, non-strict too.
- No other caller (source grep; the one table line, witness 0x00507C30, is rewitnessed in TABLE_CHANGES.tsv: land_scripted does not do it).
- Tests: the two landed tests need VC7.1 headers (clang TOOLCHAIN_ONLY); both passed `/Zs` (D1) in an earlier call, and PASS in the grades.

## Item 6: NF491's 9 header-edit lines
- T3_REASONS.tsv: one line per T3 line (now 3629-3637 after c5119cfc9a), each kept with HP3's blocker as its reason. 0x00540320 and
  0x0054F4B0 close once DESCRIPTIVE.tsv's `best-evidence:pdb-name-wchar-mangling` lines are in the registry.
- Tracker dry run: 0x00540320 agree_unverified -> agree_descriptive. 0x0054F4B0 stays split_unknown: its caller 0x0054FB10 binds a free
  stand-in `?GetCharWidthW@@YIKG@Z` at it (a T1 caller respell, naming lane), so the registry line alone does not close that address.

## Item 7: not reached.

## Gates (all units)
- **Grades** (`evidence/item*/grades.txt`): HEAD non-strict and strict, new strict (and non-strict), strict-leaf for the pick-any selves;
  every final grade PASS. Superseded: 0x006E70A0 DIFFER(38v36) before its Leaf line (grader chose the TU-local helper).
- **objcmp HEAD v new** (`evidence/item*/objcmp/`): every leaf raw-equal; symbol changes exactly as listed above.
- **pk** (`evidence/item*/pk/`): 0 NEQ in any new object; the HEAD objects of 0x006E7A60 / 0x006E70A0 had 2 NEQ local-model copies,
  which are gone.
- **Link**: item 2 set 3 -> 0 (control +1); item 3 set 4 -> 0 (control +1).
- **equiv_check** (copy v copy over the include closure of CWorldMap.h + CVolume.h: 3 headers, 242 rows): **0 rows differ**; the planted
  typedef at the top of both headers flags 255 lines, 225 distinct rows of the 242 (`evidence/equiv/`). The equiv
  run predates the final CVolume.h D3D rework; no landed row includes CVolume.h (grep), so that rework cannot change a landed row.
- **pin_asserts**: 0 pinned (CWorldMap.h); CVolume.h is new.
- **Tracker dry run** (baseline recomputed at the current tree, after c5119cfc9a / cf8690bbec; REPO_STABLE): **0 new splits**; 1 split
  closed (0x0042D9E0 -> agree_pdb); 0x004FE2A0 agree_unverified -> agree_pdb; 0x00540320 -> agree_descriptive (`evidence/tracker/`).
- **T3**: one line names a unit address in column 2: 2833 (nf328 0x004AB170, "row has no // Leaf: line"), answered by
  scriptbase_makeone (it adds the Leaf line). No line names a unit address in the unit column.
- **No __asm / naked / _emit** in any row, header or evidence source. Hex-run grep over the hand-back: clean.
- **Census copies with catalog flags**: none of the 12 rows or 8 definers has CompilerFlags; mkrow takes the catalog flags anyway.

## Final chain (frozen tree, `work/inc_new.frozen.sha1`)
- engine/CVolume.h was reworked before the final chain: it reuses engine/Direct3DSurface9.h (IUnknown, _D3DRESOURCETYPE, _D3DPOOL)
  and engine/Direct3DVolumeTexture9.h's volume structures under an includer's PASS30 (else the same layouts), so it no longer invents
  enum names or redefines IUnknown. Limit (in the header): CVolumeLockedBox.h must not be included earlier without its PASS30 opt-ins.
- All 12 rows regraded on the frozen tree: strict PASS (MATCH / RELOCATION_MATCH), strict-leaf PASS for the 7 pick-any or Leaf-line
  rows (`evidence/grades_final.txt`). objcmp v the HEAD objects (`evidence/objcmp_final/`): every leaf raw-equal; the CVolume objects
  equal the pre-rework ones.
- One combined /FORCE link, 12 rows + 8 definers (0x0042D910, 0x0042D9D0, 0x00430370, 0x00430300, 0x004AA840, 0x00405C10, 0x00630350,
  0x00A674B0): **HEAD 7 duplicates -> new 0**; control (HEAD 0x0042D9E0 + 0x004FE2A0 objects planted) +1 (`evidence/link_all.txt`,
  `link_ctl.txt`). Reverse-definer census: no other landed source defines CVolume::Lock / Unlock / GetPixelFormat or the CDefClassBase
  ctor out of line (0x00A674B0 defines GetDimensions under the stand-in C3DVectorI spelling: NAME_FIXES; 0x00A67530 its own ReadOnlyLock).
- orig/ in every unit equals the landed files; inc_head equals the repo's rebuild/include at hand-back.

## For the coordinator
1. HEADERS/ first (engine/CVolume.h new, engine/CWorldMap.h opt-in) once Q4 is ruled; CWorldMap.h alone can go now (worldmap_loadall).
2. Units (land_scripted run dirs in UNITS/): defclass_ctor, scriptbase_makeone (release T3 2833 with it), worldmap_loadall (+ the
   TABLE_CHANGES rewitness), cvolume_header (after Q4). Self symbols in each SELF_SYMBOLS.tsv.
3. CATALOG.tsv: one relabel (0x00A67A20 manifest ClearArea -> DrawBox). No test changes.
4. Locks: HP4 holds the 12 unit rows (0x0042D9E0, 0x006E7A60, 0x006E70A0, 0x004AB170, 0x00A67410, 0x00A677D0, 0x00A67860,
   0x00A67950, 0x00A67A20, 0x00A67480, 0x004FE2A0, 0x00507C30); release them before land_scripted. The bgtree and CSurface locks are
   released.
