# NE2_CLASS_3A: CReverbDspProcessor replaces three stand-in classes

36 rows edited, 8 tracker moves. Class-rename trial, base class for kit 3 (approved by main 2026-12-22). Names: GameCODA SDK 2.10.

**They are one class.** `CVtable_012bf050` (26 files), `CDspObject` (8 files) and `CVtable_012BF050` (0x00C74480) stand for the same class:

- 31 files declare it with the same members (a constructor and a virtual destructor) and bind the same two addresses: 0x00C74420 and 0x00C74450.
- 0x00C74420, 0x00C74450 and 0x00C74480 store the same vftable 0x012BF050 and use the same two statics, 0x0143CCDC and 0x0143CCE0.
- No file declares a data member, so the layout is the vptr alone (4 bytes) in all of them; the derived classes put their first member at +4.
- No use of `CDspObject` belongs to another class.

**Name.** ReverbDspModule.obj in the SDK's CODAApi.lib defines the constructor, the destructor, the deleting destructor and CreateProcessor of
`CReverbDspProcessor`. Their instructions, calls and references are the ones retail has. One landed row (0x00C74510) already bound 0x0143CCDC by its SDK name.

| address | was | name |
|---|---|---|
| 0x00C74360 | CreateSharedOps | `?CreateProcessor@CReverbDspProcessor@@AAE_NXZ` |
| 0x00C74420 | CVtable_012bf050 constructor | `??0CReverbDspProcessor@@QAE@XZ` |
| 0x00C74450 | CVtable_012bf050 destructor | `??1CReverbDspProcessor@@UAE@XZ` |
| 0x00C74480 | CVtable_012BF050 deleting destructor | `??_GCReverbDspProcessor@@UAEPAXI@Z` |
| 0x012BF050 | vftable | `??_7CReverbDspProcessor@@6B@` |
| 0x0143CCDC | s_pSharedTable, s_pOps, Backend_0143ccdc | `?m_pDSP@CReverbDspProcessor@@1PAVCReverbFns@@A` |
| 0x0143CCE0 | s_refCount, CacheEnabled_0143cce0 | `?m_iDSP_ResourceCount@CReverbDspProcessor@@1HA` |

**Edit.** Every row takes the class from engine/CReverbDspProcessor.h under its two existing opt-ins (no header change). 0x00C74480 comes from the unit of the
destructor (Option S), because two units may not define the same destructor. 0x00C6A8B0 used both statics through global names of its own; its processor
struct now derives from the class.

**Tests.** 38 tests change. 33 of them take the class from the shared header and define its constructor and destructor themselves, with the bodies they had
before. The tests of the four base rows (0x00C74360, 0x00C74420, 0x00C74450, 0x00C74480) now compile the row's own source in; before, they tested a copy of the code. Every check
is kept. The test of 0x00C6A8B0 only changes names.

**Whole-object comparison (class-rename rule).** 35 of the 36 row objects equal the landed ones apart from renamed symbols. The other is 0x00C74480: its own function is
equal; its old unit's two helpers are gone: `??0CVtable_012BF050@@QAE@XZ` (inline constructor, 9 bytes) and `?NewCVtable_012BF050@@YAPAUCVtable_012BF050@@XZ` (24 bytes).
Nothing references them: in the landed object only their own `.debug$F` records name them, no table binds them, and no other source uses the name `NewCVtable_012BF050`.
Nothing is added, and its vftable keeps its one slot.

**Rows that include an edited row.** 30 landed EH funclet rows compile the source of an edited constructor or destructor. Each was rebuilt against the parent's old and new text: all 30 are
equal as whole objects apart from the renamed symbols and the compiler's own label numbers (`$L`, `$T`), which shift because the header adds declarations.
The `$T` labels were paired by relocation position, section, offset and class (logs/rb_ne2.py; negative tests in logs/tobj_negtest.log).
The eighth move is 0x012167D0, an EH funclet of 0x00C74360: it becomes agree_std because its parent now has a settled name. No table line binds a name to its address.
SELF_MULTI_OK.tsv records this pair for the one-name-one-address check: the funclet row includes the parent source, so its self line spells the parent, as at HEAD.

**Left for later.** 0x00C74360 keeps its row-local `CDspOps`, which is the SDK's CReverbFns: that class has rows of its own. Five tests (0x00C74CE0, 0x00C74D30, 0x00C76B60, 0x00C891A0, 0x00C89B60)
still declare a `CDspObject` of their own, because its statics have the type `CDspOps*`; they go with that class. The derived classes keep their
invented names (kit NE2_CLASS_3 and the reverb family). 0x00C743F0 is not landed; the SDK names it `?DestroyProcessor@CReverbDspProcessor@@AAEXXZ`.

## Landing
- Queue subject: `land: the reverb DSP base class takes its SDK name CReverbDspProcessor and one shared model, 36 rows, 8 tracker moves (NE kit NE2_CLASS_3A)`
- Body: `Three stand-in classes and four names for its two statics become one; the SDK library has the same code for it.`
