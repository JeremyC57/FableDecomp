# NF499 VTABLE_UNIT: evidence for the 917 deleting-destructor targets (stream B, screen emits_vtable). Nothing landed.

## The question
NF498 screened 917 stream-B targets whose RTTI name is a deleting destructor (`??_G` scalar / `??_E` vector). R487-1 treats "the fix makes a
vftable appear" as a stop. The landed `??_G` / `??_E` rows are stand-ins (`?ScalarDeletingDestructor@X@@QAEPAXI@Z`, `X_scalar_deleting_destructor`)
that hand-write the compiler's body. The real symbol exists only as a compiler-generated COMDAT of a TU that emits X's vftable.

## Where retail's deleting destructor comes from (no compiles)
The linker keeps the first COMDAT instance and lays functions out by object, so a deleting destructor sits inside the .obj slice of the
TU it was taken from. Retail neighbours of the 917 (catalog order, `auto-re-candidates.tsv`):

| Neighbour | Targets |
|---|---:|
| right after the class's own constructor | 101 |
| right before the class's own destructor | 89 |
| right after another member of the class | 271 |
| other (an inline / template / unnamed neighbour) | 456 |

So for about half the 917 the owner TU is named by retail placement, the same evidence Option S uses (one retail .obj slice = one TU).

## The three classes
Chosen from `rebuild/manifest/rtti-vtables-full.tsv`: one vftable, one slot (the deleting destructor), single inheritance, every other
row landed agree_pdb, and the deleting destructor right after the constructor in retail:

| Class | Constructor row | Deleting destructor | PDB symbol at the address |
|---|---|---|---|
| CXMVPlayerBuffers | 0x0042DB40 | 0x0042DB60 | `??_GCXMVPlayerBuffers@@UAEPAXI@Z` |
| CPhysicsMeshObject | 0x006A6B80 | 0x006A6BA0 | `??_ECPhysicsMeshObject@@UAEPAXI@Z` |
| CManagedTexture | 0x00A00600 | 0x00A00620 | `??_GCManagedTexture@@UAEPAXI@Z` |

The unit (`tools/vt499.py`): the constructor row's own TU, with the user-declared `virtual ~X();` its class model lacks (declared, never
defined: the destructor is its own row), graded twice: as the constructor (its Leaf) and as the deleting destructor (`// Leaf: ??_GX...`,
`LANDVERIFY_STRICT_LEAF=1`). In a landing the second is an Option S thin row (`#include "../src/compiled/<constructor row>"`); the
experiment repeats the owner text because the owner change is not landed.

## Results (`work/vt/ANALYSIS.txt`, `tools/vt499.py analyze`; locks NF499 on all six rows, every source clang-prechecked first)

### 1. The vftable already appears at HEAD
Every HEAD constructor object (vland --recheck-landed, the landed text) already DEFINES `??_7X@@6B@` and a `??_GX@@UAEPAXI@Z` COMDAT, for all
three classes: a constructor of a polymorphic class stores the vptr, so VC7.1 emits the vftable and the deleting destructor it names in
that TU. Grading the deleting destructor from that TU makes no vftable appear; it gives a name to a COMDAT the build already carries.
The landed `?ScalarDeletingDestructor@X@@QAEPAXI@Z` rows are hand-written copies of that COMDAT under a stand-in name.

### 2. The unit grades at the retail address
| Class | HEAD ctor | NEW ctor | NEW deleting destructor (`LANDVERIFY_STRICT_LEAF=1`) |
|---|---|---|---|
| CXMVPlayerBuffers | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS (objsec ALL_EQ: its model already declared `virtual ~X()`) | **RELOCATION_MATCH PASS**, graded `??_GCXMVPlayerBuffers@@UAEPAXI@Z` |
| CManagedTexture | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS | **RELOCATION_MATCH PASS**, graded `??_GCManagedTexture@@UAEPAXI@Z` |
| CPhysicsMeshObject | RELOCATION_MATCH PASS | first run LEAF_MISMATCH (the ctor's landed `// Leaf:` is the prefix `??0CPhysicsMeshObject@`, which strict leaf rejects); **rerun with the full Leaf `??0CPhysicsMeshObject@@QAE@XZ`: RELOCATION_MATCH PASS** | first run (Leaf = the PDB name `??_E...`) LEAF_MISMATCH(`??_G...`); **rerun with Leaf `??_GCPhysicsMeshObject@@UAEPAXI@Z`: RELOCATION_MATCH PASS** at 0x006A6BA0, whose PDB name in both sets is `??_E` (`work/vt2/vland_n.log`) |

- **The declaration matters.** Without the user-declared `virtual ~X();` (HEAD models of CPhysicsMeshObject / CManagedTexture), the
  class's destructor is implicit and the `??_G` COMDAT calls the BASE destructor `??1CBaseClass@@UAE@XZ`. With it, the COMDAT calls
  `??1X@@UAE@XZ`, the class's own destructor row (agree_pdb at its own address), as retail's body does. objsec of the constructor HEAD v NEW:
  every `.text` byte equal; the only relocation change is that call inside the `??_G` COMDAT (`??1CBaseClass` -> `??1X`). The
  constructor's own section is ALL_EQ.
- **`??_E` at a 30-byte body: a weak alias (hypothesis, with evidence).** In every lane object VC7.1 writes the vftable slot as
  `??_EX@@UAEPAXI@Z`, a WEAK EXTERNAL (storage class 105) whose default is `??_GX@@UAEPAXI@Z`; the object defines only `??_G`. When no TU
  defines a vector deleting destructor the linker binds the slot to the `??_G` body. The PDB name sets disagree in exactly this way:
  CManagedTexture's slot is `??_E` in Ego_r and `??_G` in FableWin; CPhysicsMeshObject's is `??_E` in both; CXMVPlayerBuffers' `??_G`
  in both. Shown for one class: CPhysicsMeshObject's retail body (PDB `??_E` in both sets) grades RELOCATION_MATCH as the `??_G`
  COMDAT under strict leaf (rerun above). The mechanism (the PDB recording the weak name) is still an inference from these facts. Scope of a tracker rule: 218 of the 917 targets are
  `??_E` at 30 bytes (the scalar shape), 198 are `??_G` at 30 bytes, 501 are longer bodies (not examined).

### 3. vftable bytes and relocations v retail
| Class | NEW `??_7` section | Retail vftable | Verdict |
|---|---|---|---|
| CXMVPlayerBuffers | 1 slot -> `??_E` (weak -> `??_G`) | 1 slot at 0x01230C34 -> 0x0042DB60 (`??_G`) | slot count and target equal (by the weak default) |
| CPhysicsMeshObject | 1 slot -> `??_E` (weak -> `??_G`) | 1 slot at 0x0125D084 -> 0x006A6BA0 (`??_E`) | equal |
| CManagedTexture | 1 slot -> `??_E` (weak -> `??_G`) | 1 slot at 0x0129C880 -> 0x00A00620 (`??_G`) | equal |

- **The COL is missing in every lane object.** Retail's dword before each vftable points at a Complete Object Locator whose
  TypeDescriptor is `.?AVX@@` (read from the exe, checked for all three). The lane compiles rows without `/GR` (VC7.1's default; 2 catalog
  rows carry `/GR`), so the `??_7` section is 4 bytes, the slot only, with no `??_R4` relocation. vland grades functions, not this data,
  so no grade sees it. It is a build-flag fact for the vftable data, not a naming one (FINDINGS line proposed in FOLLOWUPS F499-10).

### 4. Duplicate COMDATs (/FORCE link, `link_*` in ANALYSIS.txt)
- HEAD set (ctor object + the stand-in deleting-destructor object): 0 duplicates.
- NEW set, one object per TU (Option S: the thin row adds no object to a link or census set): 0 duplicates.
- Planted control: the NEW ctor object and the NEW deleting-destructor object (two objects of ONE TU) linked together: 1 duplicate each
  (LNK4006 on the strong `??0X@@QAE@XZ`). The check sees a duplicate when there is one. `??_7` / `??_G` are pick-any COMDATs: they never
  report, which is also why every landed constructor of the class already carries them without a link error.

## Scope of this evidence
Three 1-slot vftables (the deleting destructor is the only virtual), constructor-adjacent in retail, owners already polymorphic through
their base (CBaseClass / CBaseClassNonCopyable). Not measured: how many of the 101 constructor-adjacent owners define `??_7` at HEAD
(their cached objects would answer it without compiles), and any class with more slots, multiple inheritance or a longer body.

## What a generator for the 917 would look like
Per target (address g, PDB name `??_GX` / `??_EX` from SCREEN_BE):
1. **Owner TU by retail placement**: the catalog neighbour before g (after the class's constructor: 101; another own member: 271) or after
   it (the class's destructor: 89). 456 have no own-class neighbour: hold (identity of the TU unknown). The owner must be a landed row whose
   object (cached symbols) already DEFINES `??_7X@@6B@` (else the change really makes a vftable appear: R487-1 stop stays).
2. **Owner edit** (only when needed): declare `virtual ~X();` in the owner's class model when the model's destructor is implicit and
   retail's destructor is its own row. Proof: owner objsec .text ALL_EQ; the only relocation change is the `??_G` COMDAT's call target, to
   the destructor's own agree_pdb symbol; owner grade unchanged; strict r449d HEAD = new; name_gate no worse (R484-1 holds: no field moves).
3. **The g row becomes an Option S thin row** (`// Leaf: ??_GX@@UAEPAXI@Z`, `#include "../src/compiled/<owner>"`), graded with
   `LANDVERIFY_STRICT_LEAF=1`; s_unit_check on the owner; the old stand-in self `?ScalarDeletingDestructor@X@@QAEPAXI@Z` censused (sources +
   table witnesses) NONE outside the unit.
4. **`??_E` targets with the 30-byte scalar body** grade `??_G`; the tracker needs the weak-alias rule (below) or they stay split.
5. Link / census sets take one object per TU; the planted-control link stays in the gate.

## The ruling I would ask for (R499-6)
**Accept the deleting-destructor unit as an Option S member of its retail owner TU when the owner's HEAD object already defines the
class's `??_7`**: no vftable appears, so R487-1's stop does not apply; the owner may take a user-declared `virtual ~X();` (declaration only,
proven by objsec: owner text equal, one call target inside the `??_G` COMDAT moving to the destructor's own PDB symbol). And a tracker rule:
**a target whose PDB public is `??_EX@@UAEPAXI@Z` and whose graded body is the `??_GX@@UAEPAXI@Z` COMDAT counts as agreeing** (VC7.1 writes the
slot as a weak `??_E` defaulting to `??_G`; the PDB names the slot). Rows whose owner TU is not named by placement (456) stay research;
an owner without a `??_7` at HEAD keeps the R487-1 stop. Pilot: these three classes as the first batch, then the 101 after-constructor ones.
