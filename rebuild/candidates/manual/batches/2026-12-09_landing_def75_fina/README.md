# Landing def75_fina (2026-12-09, account A, agent DEF75)

Ten rows (0x008C55B0, 0x008C8F70, 0x008C91E0, 0x008CD820, 0x008CDA30, 0x008CF610, 0x008CF700, 0x008EC470, 0x008EC700, 0x008F47E0): the
combat-action `FinishAction` overrides. Leaf bytes and relocations unchanged.
- Callee 0x00859A20 `?FinishAction@CCombatActionBase@@QAEXXZ` -> the two-PDB `@@MAEXXZ` (protected virtual) in all ten; the ten selves move
  `?FinishAction@<Class>@@QAEXXZ` -> `@@UAEXXZ` (both PDBs for all ten). Table: 1 delete (the QAEXXZ line).
- Tracker: 0x00859A20 split_fixable -> agree_pdb and the ten rows rtti_identified -> agree_pdb. Queue lines 894 3873 3888 7593 12970 13811 close.
- Decision (coordinator): five rows (0x008C8F70, 0x008C91E0, 0x008CF610, 0x008CF700, 0x008EC700) emit another action class's vtable as a short
  stand-in COMDAT; the now-virtual base member adds a third slot to it (8 -> 12 bytes, one more relocation; evidence/COPYCMP_head_new.txt).
  Accepted: those tables were already wrong-size stand-ins (vtgate BAD at HEAD and new, T3 nf459 family) and the PDB access / virtual
  spelling is the proven one.
- Census note: the wrong spelling had ten binders, found by compiling every landed source that names the member; the table showed one
  (a table line keeps one witness). A grep census cannot see access / virtual variants.
- Inherited from HEAD: witness grades 5 of 10 (the other five fail its clang pre-check: NOPRECHECK); relsym 9 problems; passchk 2 false positives.
