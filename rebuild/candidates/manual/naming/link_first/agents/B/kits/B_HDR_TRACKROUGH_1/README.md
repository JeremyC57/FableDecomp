# B_HDR_TRACKROUGH_1: two new shared headers (header-only kit, no includers)

Producer B3 (account B), 2026-12-20. Base: FullDecomp 4294e9d769. This kit answers R-B3-1, option (a) routed through A.
A commits the two files below to FullDecomp first. B_TRACKROUGH_1 (rows 0x0093CC60 / 0x0093CDB0) stays held until A's tip has them.

## Files (stage/)
- `rebuild/include/engine/CThingFilter_HasTrackName.h`, new
- `rebuild/include/engine/CAIStateGroup_NonVillageGuardPatrol.h`, new

The SHA-256 of each file is in `logs/stage_sha256.txt`.

## No includers at HEAD; no land_check
`logs/no_includers.log` was run at 4294e9d769:
- Neither path exists at HEAD.
- 0 `#include` lines name either file.
- The one `git grep -F` hit is a prose mention in `rebuild/candidates/.../T3.txt`, not an include.

So the commit changes no object. Gate 4b has nothing to check, and **no land_check is needed**. This is the EXTRA_RULES "Header-only kits" case for brand-new headers with no includers, as with engine/CBaseList.h (ef067316bb).

## CThingFilter_HasTrackName.h (always on; it needs only fable_string.h)
**Layout:** Ego_r.pdb (`ghidra_out/struct_layouts_egor.tsv`) gives sizeof 4, with `CCharString TrackName` at +0x00.

**Methods.** Every spelling below is grep -F'd in the ghidra_out PDB name sets, so all are proven and none needs a DESCRIPTIVE line.

| Spelling | Name sets (address) | Header |
|---|---|---|
| `??RCThingFilter_HasTrackName@@QBE_NABVCThingTrackNode@@@Z` | egor 005a3d40; fablewin 01f954d0 | Declared only. Out of line in retail at **0x006A7F30**, so this kit gives no body. |
| `??0CThingFilter_HasTrackName@@QAE@ABVCCharString@@@Z` | fablewin 02b823a0 | Inline in retail. Copy-constructs TrackName; 0x0093CC60 calls the CCharString copy ctor 0x0099EC30 inline. The header gives the inline ctor. |
| `??1CThingFilter_HasTrackName@@QAE@XZ` | fablewin 02b823d0 | Inline. It stays implicit here and destroys TrackName. |

The parameter name `track_name` is descriptive. It is not a symbol, so it has no naming effect.

**Why it is needed:** three rows carry their own local copy of this class today: 0x0093CDB0, 0x0093CC60 and 0x00977C40. That breaks the shared-header rule. B_TRACKROUGH_1 moves the first two onto this header. 0x00977C40 is a later follow-up.

## CAIStateGroup_NonVillageGuardPatrol.h (opt-in `FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL`; empty by default)
**Layout:** Ego_r.pdb gives sizeof 0x1C. The base CAIStateGroupBase covers +0x00..+0x13. `CIntelligentPointer<CThingTrackNode const> CurrentGuardpostThing` sits at +0x14, which is the `CIntelligentPointer<CThingTrackNode_const_>` row in struct_layouts_egor.tsv. The header asserts sizeof == 0x1c.

**Base:** RTTI `??_R1A@?0A@EA@CAIStateGroup_NonVillageGuardPatrol@@8` and the related records are in egod_carved_names.tsv. The landed rows (0x0093CA60, 0x008FF5D6) already derive the class from CAIStateGroupBase.

**Member declared:** `?IsRunnable@CAIStateGroup_NonVillageGuardPatrol@@UAE_NXZ`, in egor 009603c0 and fablewin 02b821c0; retail 0x0093CC60 is the B_TRACKROUGH_1 row.

**Other members:** Cleanup, Update, FindNextGuardPatrolPosition, Alloc, GetName, the ctor and the dtor are all in the PDB sets, but are not declared yet. Later ports add them as declarations.

**Why the opt-in:** the class needs the CAIStateGroupBase MEMBERS model. It also needs engine/CThingTrackNode.h, which does not compile without CCharString first. Its default-macro compile fails at CThingTrackNode.h(12) for that reason, before this kit's guard was added. So by default the header expands to nothing. A row opts in together with `FABLE_RETAIL_CAISTATEGROUPBASE(_MEMBERS)`, `FABLE_RETAIL_CINTELLIGENTPOINTER` and `FABLE_RETAIL_CCHARSTRING`.

**Sub-opt-in `..._POINTER_OWNER`** (default off; marked `// Fidelity: scaffolding, not retail`):
- It follows the precedent `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32`, at **engine/CIntelligentPointer.h line 316** at 4294e9d769, with the marker on line 317.
- Retail's out-of-line copies of `CIntelligentPointer<const CThingTrackNode>`'s ctor (0x0065E0F8) and of its scalar deleting dtor (0x0065E117) are size-mode code.
- To reproduce them, the opt-in:
  1. keeps the ordinary dtor at speed;
  2. defines the specialized ctor under `#pragma optimize("s",on)`;
  3. places a declaration (the size assert) where VC7.1 fixes the mode of the generated ??_G;
  4. then restores the command-line settings with `#pragma optimize("",on)`.
- A row using it has no row-head optimize pragma before its include.

## logs/compile.log
Each header is compiled alone with cl 13.10.3077 (VC7.1 RTM, `$S/wine/vc71rtm`) and `/O2 /Oy /W3 /D_USE_ANSI_CPP`, with the kit stage include directory placed ahead of the tree's. Four TUs:
- each header with default macros (an empty TU plus its `#include`);
- each header with the 33 opt-ins B_TRACKROUGH_1's row 0x0093CC60 uses (listed in the log).

`RESULT: ALL CLEAN`: rc 0, with no errors and no warnings in any of the four.

## Follow-ups
- B_TRACKROUGH_1 is held until A's tip has these files. Then it is rebuilt with `FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL` added to row 0x0093CC60, and gated as usual.
- 0x00977C40's local CThingFilter_HasTrackName moves to this header later.
