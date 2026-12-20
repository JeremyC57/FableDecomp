# LF6_ABPC_1: NPlayerGui::CDrawAbilityButtonsPC::Draw takes its PDB spelling on a shared-header model of the PC class

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ABPC_1.tsv`, `logs/edits.patch`). Built at 7aedb14f70. Gated at 7aedb14f70: `KIT_LF6_ABPC_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x006571F0 `?Draw@CDrawAbilityButtonsPC@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` (was `_ForwardTarget_00651b04`).

**Headers.** engine/NPlayerGui_CDrawAbilityButtons.h gains the guarded add-only opt-in `FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC`: class NPlayerGui::CDrawAbilityButtonsPC : CDrawAbilityButtons with the ten member declarations Ego_r.pdb / FableWin.pdb spell for it (ctor 0x006579B0, Draw 0x006571F0, the protected virtual overrides and the two protected mapping helpers; access and constness from the mangled names). Declarations only: neither PDB's layout table records the class, so its own data is not modelled; the base layout and every includer's text are unchanged unless they define the macro.

**Hand-over.** From LF5 (coordinator 2026-12-19): the callee 0x00651B04 is in this lane's in-flight work; LF5's probe used a local PC class, which this kit moves into the shared header as the coordinator asked.
**Was.** The free gap-scan forwarder `extern "C" Forward()` (`_Forward`, a spelling 58 rows define: group 1) calling `_ForwardTarget_00651b04`. The row's callee binding now reads ?Draw@CDrawAbilityButtons@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@@Z, the landed 0x00651B04's own spelling (HAND callee pair, LEAFEQ).
**DrawExpressionButton.** The PC spelling takes std::vector<long>& in both PDBs, unlike the base's vector<CDefPointer<const CExpressionDef> >&, so the opt-in declares it as its own protected virtual, as the PDBs do.
**File name.** The row keeps gapscan_sub006571f0_006571f0.cpp (no file renames this round, NAME-R1).
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 0); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x006571F0 (`NPlayerGui::CDrawAbilityButtonsPC::vfunc_2` -> `NPlayerGui::CDrawAbilityButtonsPC::Draw`).

**Link items cleared (1).** group 1: 0x006571F0 leaves the shared made-up `_Forward` spelling and defines the Draw override its vftable slot names.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00651b04 split_fixable -> agree_pdb; 006571f0 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NPlayerGui::CDrawAbilityButtonsPC::Draw takes its PDB spelling on a shared-header model of the PC class, 1 rows, 2 tracker moves (LF6 kit LF6_ABPC_1)`
- Body: `Link-first: 0x006571F0 was a free gap-scan forwarder under the made-up `_Forward` spelling that 58 rows share. It is NPlayerGui::CDrawAbilityButtonsPC::Draw (both PDBs; RTTI vftable slot), a tail call of CDrawAbilityButtons::Draw 0x00651B04, now defined on a guarded opt-in of engine/NPlayerGui_CDrawAbilityButtons.h that declares the PC class's PDB members. Built at 7aedb14f70: 2 moves expected (split_fixable -> agree_pdb, standin -> agree_pdb).`
