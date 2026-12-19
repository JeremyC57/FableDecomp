# MC3_CAMGOTO_1

NCameraModes::CPhysicsTargetModelGoTo's scalar deleting destructor 0x008500B0 gets a row. VC7.1 emits it only beside the class's vftable, in a translation unit that stores the vptr. The only such code is the class's own constructor 0x0084FCF0 (unreferenced in retail, because the CPhysicsLeaf constructors inline it), which also had no row. So the constructor lands as the owner, and the ??_G is an Option S thin row that includes it.

| Address | Function | Grade | Name evidence |
|---|---|---|---|
| 0x0084FCF0 | NCameraModes::CPhysicsTargetModelGoTo::CPhysicsTargetModelGoTo(CBase&, const CGameCameraManager&) | RELOCATION_MATCH | stores vftable 0x01275918; FableWin.pdb (one PDB), arguments and `ret 8` agree |
| 0x008500B0 | NCameraModes::CPhysicsTargetModelGoTo `scalar deleting destructor' | RELOCATION_MATCH | slot 3 of 0x01275918; FableWin ??_E alias; twin of the landed ??_GCSubComponentBase 0x0084FC20 |

Header: `NCameraModes_CPhysicsLeaf.h` gets a guarded opt-in, `FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE`, inside its CYLINDER branch. It makes CSubComponentBase's constructor inline (its two stores sit in 0x0084FCF0) and makes both destructors inline and empty (the ??_G copies call no destructor and keep only the base vptr store). The `#else` branches keep the HEAD declarations verbatim. The header has no static asserts.

vftables: vtgate2 handles them (single inheritance) but reports GATE2 BAD because of two landed placeholder self spellings: GetType 0x0084FD10 (`?Get@T@@QAEHXZ`) and CSubComponentBase::Reset 0x0084FBF0 (`?Hook@T@@QAEXXZ`). Their FableWin names go back in NAME_FIXES.tsv. All other slots match retail (_purecall where retail has it), and the ??_GCSubComponentBase copy reads EQ against 0x0084FC20.

## Landing
- Queue subject: `land: MC3_CAMGOTO_1, CPhysicsTargetModelGoTo's constructor and scalar deleting destructor get rows (missing code, 2 rows)`
- Body: `The constructor 0x0084FCF0 is built on the shared NCameraModes_CPhysicsLeaf.h, with a guarded opt-in for the inline sub-component constructor and destructors. Its translation unit emits the class's vftable and the ??_G 0x008500B0, which lands as an Option S thin row of it. Two placeholder spellings the vftable exposed go back as name fixes.`
