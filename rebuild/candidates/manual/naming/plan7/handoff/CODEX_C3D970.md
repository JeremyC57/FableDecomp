# Handoff to CODEX: 0x00C3D970 CCoda3DSource::CCoda3DSource() (from PLAN6 producer P3, held kit P3_C3D_1)

Coordinator ruling 2026-12-18 (EXTRA_RULES, "coordinator rulings for P3"): 0x00C3D970 goes to CODEX as option A. It becomes an
Option S thin row of 0x00C3DFD0 (CCodaContext::Create) in CODEX's lane, and P3 hands over the proven body, the descriptive line and
the evidence. No new gate rule for ??_G alias copies. This file is that handoff; there is no kit.

## The row
- Address 0x00C3D970, 18 bytes: `push esi ; mov esi,ecx ; call 0x00C42D60 ; mov dword ptr [esi],012B5AB0h ; mov eax,esi ; pop esi ; ret`.
- Source today: rebuild/src/compiled/00/c3/C3DAnimationUtil_C3DAnimationUtil_00c3d970.cpp, self `??0C3DAnimationUtil@@QAE@XZ` on a
  row-local model (base `CIcicleData`). That spelling is a propagated label: a repeated-shape batch named four GameCODA constructors
  (0x00C3D970, 0x00C573E0, 0x00C3F660, 0x00C3F7B0) and their vftables C3DAnimationUtil. Fable's own C3DAnimationUtil is a tools
  class (Ego_r) and is not at these addresses. Do not use the symbol map's P1 names `??_7C3DAnimationUtil` for 0x012B5D40 / 0x012B5DE0:
  they derive from the same wrong label.
- Proposed self: `??0CCoda3DSource@@QAE@XZ` (one source, GameCODA SDK 2.10; no PDB name set names it).

## Evidence for the name (one source plus retail structure)
1. GameCODA SDK 2.10: CCodaContext::Create allocates `new CCoda3DSource[n]`; the SDK CCoda3DSource constructor is empty over
   CCodaSource (pass 22 NAME_FIXES 0x00C3D970).
2. Retail caller 0x00C3DFD0 (CCodaContext::Create) pushes 0x00C3D970 with element size 0x1DC (sizeof(CCoda3DSource) == 476) and
   destructor 0x00C3D0E0 to the vector constructor iterator 0x00C3E108. Its landed source already binds `??0CCoda3DSource@@QAE@XZ`
   at 0x00C3D970 (the record's other spelling).
3. The body calls 0x00C42D60 (already bound as `??0CCodaSource@@QAE@XZ`, witness 0x00C3DB80) and stores 0x012B5AB0, the table
   CCodaContext::Create3DSource 0x00C3DB80 stores after its inlined copy of this constructor (`??_7CCoda3DSource@@6B@`, witness
   0x00C3DB80; NF441 CLASS_TABLE identified, slot 0 = 0x00C3D910, the pass 23 CCoda3DSource vector deleting destructor).

## What P3 proved (P3_C3D_1, built at fdf3aeb2f8)
- respell_batch prep / build --headers: 1 row proven, LEAFEQ PASS of `??0CCoda3DSource@@QAE@XZ` against the HEAD leaf under the renames
  `??0C3DAnimationUtil@@QAE@XZ -> ??0CCoda3DSource@@QAE@XZ`, `??0CIcicleData@@QAE@XZ -> ??0CCodaSource@@QAE@XZ`,
  `??_7C3DAnimationUtil@@6B@ -> ??_7CCoda3DSource@@6B@`. Header check: 25 includers of engine/CCoda3DSource.h, none preprocesses
  differently (only the row defines the new macro).
- Tracker check (with the descriptive line applied): 2 moves, 0x00C3D970 and 0x012B5AB0 split_fixable -> agree_descriptive.
- Table lines the build wrote: `delete ??_7C3DAnimationUtil@@6B@ 012b5ab0 (witness 00c3d970, its only binder)`;
  `rewitness ??0CIcicleData@@QAE@XZ 00c42d60 -> witness 00c44580` (the one binder of that spelling left; both are CODEX addresses,
  hence reserved.py --kit RESERVED_HIT 2 for P3).

## Why it stopped as a standalone row (gate step 5)
- A standalone constructor TU emits the vftable, and through ??_7 slot 0 (the ??_E alias) a pick-any `??_GCCoda3DSource@@UAEPAXI@Z`
  (30 B). Retail has no ??_G body: 0x00C3D0E0 is referenced only from ??_E 0x00C3D910 and from Create 0x00C3DFD0. The copy is
  comdat_cmp IDENTICAL to landed 0x00C3DB80's, but the leaf reaches it, so booking never clears it, and `addr:00c3d910` would grade
  DIFFERENT. Gate line: `00c3d970 ??_GCCoda3DSource@@UAEPAXI@Z STOP unbooked and reached by the leaf`.
- Landed 0x00C3DB80's object defines `??0CCoda3DSource@@QAE@XZ` as a pick-any COMDAT, so a strong definition in a standalone row
  would likely stop at step 6b too. 0x00C3DFD0's object defines the real ??_E.

## Option A for CODEX (the ruling)
Make 0x00C3D970 an Option S thin row of 0x00C3DFD0 (`#include` of the 0x00C3DFD0 source, the 0x004FB310 form), with the header's
inline constructor form available there, so that TU emits the constructor COMDAT next to the real ??_E (0x00C3D910). Points to check:
the thin row's leaf `??0CCoda3DSource@@QAE@XZ` leafeq against today's HEAD leaf (above renames); whether 0x00C3DFD0's TU emits the
out-of-line constructor at all once `new CCoda3DSource[n]` needs its address (it must, for the vector constructor iterator argument);
0x00C42D60 / 0x00C3D910 / 0x00C3DFD0 are CODEX records. If the inline form is enough there, the opt-in below is not needed; if the
out-of-line form is needed, use it.

### Header opt-in P3 used (engine/CCoda3DSource.h, guarded, add-only)
```
 #ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
  // SDK empty derived constructor calls the complete source constructor and installs the derived table.
+#ifdef FABLE_RETAIL_CCODA3DSOURCE_CTOR
+ // Opt-in (row 0x00C3D970): the out-of-line copy of that constructor, the one `new CCoda3DSource[n]` in CCodaContext::Create
+ // (0x00C3DFD0) hands to the vector constructor iterator; defined by the row, same class layout and vtable as the inline form.
+ CCoda3DSource();
+#else
  CCoda3DSource() {}
+#endif
  virtual bool Create(unsigned int);
 #endif
```

### Row body P3 proved (leafeq)
```
// Leaf: ??0CCoda3DSource@@QAE@XZ
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODA3DSOURCE_CTOR
#include "engine/CCodaContext.h"
#include "engine/CCoda3DSource.h"
FABLE_STATIC_ASSERT(sizeof(CCoda3DSource)==476);

CCoda3DSource::CCoda3DSource()
{
}
```
(the prelude is the landed sibling CCodaContext::Create3DSource 0x00C3DB80's.)

### DECISIONS.tsv lines (lane to be set to CODEX)
```
address	new_symbol	basis	evidence	lane
00c3d970	??0CCoda3DSource@@QAE@XZ	one-source:gamecoda-sdk	GameCODA SDK 2.10 CCodaContext::Create allocates new CCoda3DSource[n] and the SDK CCoda3DSource constructor is empty over CCodaSource; retail 0x00C3DFD0 passes this address with element size 0x1DC (sizeof CCoda3DSource 476) and destructor 0x00C3D0E0 to the vector constructor iterator (0x00C3E108); the body calls the CCodaSource constructor 0x00C42D60 and stores vtable 0x012B5AB0, the CCoda3DSource table CCodaContext::Create3DSource 0x00C3DB80 stores (NF441 CLASS_TABLE identified; pass 22 NAME_FIXES 0x00C3D970); no PDB set names it; was the propagated stand-in ??0C3DAnimationUtil@@QAE@XZ (coordinator ruling C11-R1)	B
012b5ab0	??_7CCoda3DSource@@6B@	one-source:gamecoda-sdk	GameCODA SDK 2.10 class CCoda3DSource (no RTTI in the CODA module): the table CCodaContext::Create3DSource 0x00C3DB80 stores after its inlined constructor and the out-of-line constructor 0x00C3D970 stores; NF441 CLASS_TABLE identified (slot 0 = 0x00C3D910, the pass 23 CCoda3DSource vector deleting destructor); the table already binds ??_7CCoda3DSource@@6B@ at 0x012B5AB0 (witness 0x00C3DB80); the other spelling ??_7C3DAnimationUtil@@6B@ was the 0x00C3D970 stand-in	B
```

### descriptive_names.tsv line (DESCRIPTIVE.tsv add)
```
action	address	symbol	basis	note
add	00c3d970	??0CCoda3DSource@@QAE@XZ	one-source:gamecoda-sdk	GameCODA SDK 2.10 CCodaContext::Create allocates new CCoda3DSource[n] and the SDK CCoda3DSource constructor is empty over CCodaSource; retail 0x00C3DFD0 passes this address with element size 0x1DC (sizeof CCoda3DSource 476) and destructor 0x00C3D0E0 to the vector constructor iterator (0x00C3E108); the body calls the CCodaSource constructor 0x00C42D60 and stores vtable 0x012B5AB0, the CCoda3DSource table CCodaContext::Create3DSource 0x00C3DB80 stores (NF441 CLASS_TABLE identified; pass 22 NAME_FIXES 0x00C3D970); no PDB set names it; was the propagated stand-in ??0C3DAnimationUtil@@QAE@XZ (coordinator ruling C11-R1)
```

## Related rows left for CODEX (same propagated label; recommendation from P3 step 3)
- 0x00C3F660 / 0x00C3F7B0 (tracker agree_pdb on `??0C3DAnimationUtil@@QAE@XZ`, a name on four addresses) are the out-of-line copies
  of the CSalMixerLimiterMMX / CSalMixerLimiterSSE2 constructors: they store vftables 0x012B5D40 / 0x012B5DE0 (pass 23 names), base
  constructor 0x00C3EFA0 `??0CSalMixerLimiter@@QAE@XZ`. Fixing them drops two agree_pdb records to descriptive and touches CODEX
  0x00C3F9D0 / 0x00C3EFA0. Check vftable slot 0 and whether retail has a scalar deleting body first: the same no-home ??_G stop is likely.
- 0x00C573E0 and its vftable 0x012B8E20: plan5 SHARED_ROWS (lanes C, CODEX); the class is still the CVtable_012B8E20 stand-in.
- Lesson: before porting any 18-byte constructor row, read vtable slot 0 and check retail has a scalar deleting body; a standalone
  constructor TU always emits the vftable and a ??_G behind the ??_E alias.
