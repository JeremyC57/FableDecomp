# NF500 VTUNIT: the R499-6 deleting-destructor units (pilot batch `batches/v1`)

## What the unit is
A deleting destructor g of class X (tracker `rtti_identified`, RTTI `??_G` / `??_E` of X) becomes an Option S THIN member of its retail
owner TU, the constructor row right before it in retail:
- `rows/<g>.cpp`: comments, `// Leaf: ??_GX@@UAEPAXI@Z`, `#include "../src/compiled/<owner Source>"` (the NF422 / NF424 ctor-owned form);
- the owner gains a declaration-only `virtual ~X();` where its class model lacked one, so the `??_G` COMDAT it already emits calls
  `??1X@@UAE@XZ` (the class's own destructor row) instead of the base destructor; a prefix `// Leaf:` is completed (comment only);
- RESULTS: owner old = new (its self is unchanged), g `?ScalarDeletingDestructor@X@@QAEPAXI@Z -> ??_GX@@UAEPAXI@Z`; UNITS `kind` S for
  both; SELF_SYMBOLS for both; CATALOG.tsv relabels g's `` `scalar_deleting_destructor' `` to `` `scalar deleting destructor' `` (GOTCHAS
  nf424: the underscore label trips STANDIN_LEAF on a real `??_G` leaf; vland warns it on all three). No table change: no reloc_bindings
  line has a ddtor as witness or binds the old spellings.
Generator: `tools/vtunit500.py` (prep / grade / analyze), census `tools/census500.py`, name gate `tools/ng500.sh`, tracker dry run
`tracker/trackdry500.sh`. No hand edit in rows/.

## Pilot: CXMVPlayerBuffers, CPhysicsMeshObject, CManagedTexture (batches/v1, 6 rows, 3 units). Gate-clean, resting on R500-1 (all three) and R500-2 (CPhysicsMeshObject) (evidence/GATES.tsv)
| Class | Owner | Ddtor | ~X (tracker) | Owner edit |
|---|---|---|---|---|
| CXMVPlayerBuffers | 0x0042DB40 | 0x0042DB60 | 0x009BC8F0 agree_pdb, landed | none (model already declares `virtual ~X()`); comment only |
| CPhysicsMeshObject | 0x006A6B80 | 0x006A6BA0 | 0x00A127D0 agree_pdb, landed | `virtual ~X();` + Leaf `??0CPhysicsMeshObject@` -> `??0CPhysicsMeshObject@@QAE@XZ` |
| CManagedTexture | 0x00A00600 | 0x00A00620 | 0x00A69E20 agree_pdb, landed | `virtual ~X();` |

R499-6 conditions, each measured:
1. **The set of objects that define `??_7X` is unchanged** (census500: every landed row naming X compiled with its catalog flags, 141
   objects, plus the unit's HEAD / NEW objects; a thin object counted as its owner's TU). CXMVPlayerBuffers {0042db40, 009bc8f0},
   CPhysicsMeshObject 6 TUs, CManagedTexture 6 TUs: HEAD = NEW. Planted control (the thin object counted as a TU of its own): FLAGS for all
   three. The set of TUs defining `??_GX` is unchanged too.
2. **The owner's new undefined `??1X` binds an agree_pdb address under the same spelling**: the thin object's `??_G` relocations resolved
   against retail (vtunit analyze `xr_callees`): `??1X@@UAE@XZ` -> the ~X row above, whose tracker self is that exact string, agree_pdb,
   landed; `??3@YAXPAX@Z` -> 0x00BFE9BC (agree_pdb, self `??3@YAXPAX@Z`). The thin object has no `??1CBaseClass` UND any more.
3. **The owner's leaf bytes stay equal**: objsec of the owner HEAD v NEW: the leaf section's bytes and relocations equal, `.drectve` and
   every non-text section equal; the only change in the object is one relocation inside the `??_G` COMDAT (`??1CBaseClass@@UAE@XZ` ->
   `??1X@@UAE@XZ`; none for CXMVPlayerBuffers).
4. **The slots match retail** (not "the vftable"): each class has one col-0 vftable with one slot, the deleting destructor (rtti-vtables-full);
   the lane object's slot is the weak `??_EX` defaulting to `??_GX`, the body graded at the slot address. No COL: rows compile without `/GR`.

Other gates: vland HEAD = NEW (owners RELOCATION_MATCH PASS both); the thin rows RELOCATION_MATCH PASS under LANDVERIFY_STRICT_LEAF=1 graded
`??_GX` (HEAD stand-ins RELOCATION_MATCH PASS). r449d strict: owners HEADER_POLICY -> HEADER_POLICY; ddtors HEADER_POLICY -> RELOCATION_MATCH
(note: the thin row's own text has no class body, so the strict check does not see the owner's local model through the include; it is
not worse, and it is not a header fix either). name_gate: owners 2 -> 2 FAILs (same: SHARED_HEADER_AVAILABLE + LOCAL_CLASS SZeroed,
existing header debt); thin rows 4 -> 0. Like for like (R499-3b, evidence/symdiff.txt): the thin object against the owner's HEAD object
adds only `??1X@@UAE@XZ` (PDB); against the stand-in object it adds the owner TU's symbols, all PDB except `??0SZeroed@@QAE@XZ`, which
the owner's HEAD object already carries. /FORCE link: HEAD {owner, ddtor} 0 duplicates; NEW one object per TU 0; planted control (owner +
thin, one TU twice) 1 duplicate each (LNK4006 on `??0X`). Old-spelling census (`?ScalarDeletingDestructor@X@@QAEPAXI@Z`, `?Dtor@X@@QAEXXZ`):
NONE outside the unit, NONE in the NEW unit objects; control: the HEAD ddtor object shows both. Table witnesses of the old spellings:
none. Includers of the owners: none. s_unit_check (sandbox with the 6 rows, --objdir the thin objects): 3 units OK, DEF verified.
T3: no T3_PORT_QUEUE line names any of the 6 rows (R499-8: nothing to answer). Tracker dry run (fresh working-tree baseline, overlay of
the 6 rows + SELF_SYMBOLS): exactly 0x0042DB60, 0x006A6BA0, 0x00A00620 rtti_identified -> agree_pdb; 0 other moves; 0 new splits.

## Findings for the ruling record
- **`??_G` copies in other TUs (census500 `ggcopies`)**: X's own destructor row (0x009BC8F0 / 0x00A127D0 / 0x00A69E20) also emits a `??_GX`
  COMDAT, byte-NEQ, because ~X's body is visible in that TU and is inlined into it (it calls the base destructor directly). These copies
  exist at HEAD and the unit does not change them (the definer-TU set is equal). Retail is consistent with this: the retail body at the
  slot calls ~X (not inlined), i.e. it is the constructor TU's copy, which is the one graded. Every other copy is EQ, except CPhysicsMeshObject's
  0x00A12CC0 (the other constructor), byte-equal with a relocation to `??1CBaseClass@@UAE@XZ` (its model lacks the virtual destructor: a
  separate row, not touched here). Ruling asked: R500-1.
- **CManagedTexture**: 0x00A69F70 (CTextureManager::ReduceMipmapLevel) carries an `inline CManagedTexture::~CManagedTexture()` copy (pick-any
  `??1CManagedTexture@@UAE@XZ`), pre-existing, unchanged by the unit.
- **CPhysicsMeshObject** is the `??_E` case: both Ego_r and FableWin name the slot `??_E`, the Ego_d carved set has `??_G`; the retail body
  grades as the `??_G` COMDAT. The tracker already counts it (the `??_G` is in the Ego_d set), so the pilot does not need the norm() patch.

## The 104 constructor-adjacent classes
See MEASURE.md / SCREEN section (vtcand500.py, then vtunit500 prep screen).

## Batch v2 (from the screen of the 101)
CEngineLandscapeMeshBuilder (owner 0x00BE32A0, ddtor 0x00BE32D0, ~X 0x00BE2B20 agree_pdb): every gate PASS with no ruling (all `??_G`
copies EQ); owner edit = the declaration (its `??_G` COMDAT moves from `??1CBaseClassNonCopyable@@MAE@XZ` to its own destructor).
C3DClothPrimitive (0x00A95FE0 / 0x00A96000): HOLD (batches/v2_hold): the other constructor 0x00AC3E00 emits a byte-NEQ `??_G` copy (its
model has no destructor declaration, so the implicit destructor is inlined): R491-6, FOLLOWUPS F500-3.
Tracker (v1 + v2 + a1 together, tracker/TRKCMP_batches_v1_v2_a1.txt): the 4 ddtors and the 30 alloc rows move to agree_pdb, nothing else.
