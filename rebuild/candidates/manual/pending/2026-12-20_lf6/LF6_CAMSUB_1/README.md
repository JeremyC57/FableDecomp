# LF6_CAMSUB_1: NCameraModes::CPhysicsTargetModelGoTo::GetType and CSubComponentBase::Reset define their PDB names instead of gap-scan stand-ins other rows also define

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CAMSUB_1.tsv`, `logs/edits.patch`). Built at 30b4668a72. Gated at 30b4668a72: `KIT_LF6_CAMSUB_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0084FD10 `?GetType@CPhysicsTargetModelGoTo@NCameraModes@@UBE?AW4ESubComponentType@2@XZ` (was `?Get@T@@QAEHXZ`), 0x0084FBF0 `?Reset@CSubComponentBase@NCameraModes@@UAEXXZ` (was `?Hook@T@@QAEXXZ`).

**Headers.** None changed. Both rows define the out-of-line virtuals the shared engine/NCameraModes_CPhysicsLeaf.h (CYLINDER branch) declares; ESubComponentType from engine/NCameraModes_Types.h.

**HOLDS.tsv** lines 0084fd10 and 0084fbf0 (MC3_CAMGOTO_1 NAME_FIXES).
**Group 1 collisions.** Both rows defined gap-scan placeholder spellings shared with 130+ other rows (`Get` / `Hook` on a placeholder class); the landed camera-mode rows and vtables bind the PDB spellings, which no row defined (vtable-slot alias items). Both probes MATCH.
**Tests.** The rows keep their HEAD tests (standalone PASS stubs).
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 0); step 6b 2 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0084FD10 (`NCameraModes::CPhysicsTargetModelGoTo::vfunc_2` -> `NCameraModes::CPhysicsTargetModelGoTo::GetType`), 0x0084FBF0 (`NCameraModes::CSubComponentBase::vfunc_1` -> `NCameraModes::CSubComponentBase::Reset`).

**Link items cleared (2).** group 1 collisions (shared placeholder spellings) at 0x0084FD10 and 0x0084FBF0; the PDB spellings the camera-mode vtables bind are now defined (U_vslot alias items).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0084fbf0 standin -> agree_pdb; 0084fd10 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NCameraModes::CPhysicsTargetModelGoTo::GetType and CSubComponentBase::Reset define their PDB names instead of gap-scan stand-ins other rows also define, 2 rows, 2 tracker moves (LF6 kit LF6_CAMSUB_1)`
- Body: `Link-first HOLDS: 0x0084FD10 and 0x0084FBF0 defined gap-scan placeholder spellings that 130+ other rows also define, while the camera-mode vtables bind ?GetType@CPhysicsTargetModelGoTo@NCameraModes@@ and ?Reset@CSubComponentBase@NCameraModes@@. Both rows now define those FableWin names on the shared engine/NCameraModes_CPhysicsLeaf.h. Built at 30b4668a72: 2 moves expected (standin -> agree_pdb).`
