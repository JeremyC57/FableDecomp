# LF5_VSTUB_1: Six small virtual and static members define their PDB names instead of shared made-up T:: stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_VSTUB_1.tsv`, `logs/edits.patch`). Built at 180c77ca75. Gated at 180c77ca75: `KIT_LF5_VSTUB_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0069E830 `?OnUninit@CViewBase@NDisplayView@@UAEXXZ` (was `?Hook@T@@QAEXXZ`), 0x007A5440 `?OnKill@CTCForcePushPower@@UAEXXZ` (was `?Hook@T@@QAEXXZ`), 0x007A6160 `?HasFrameUpdate@CTCForcePushPower@@UBE_NXZ` (was `?Get@T@@QAE_NXZ`), 0x00404940 `?SetHeight@CIMEFont@NUISystem@@UAEXI@Z` (was `?Set@T@@QAEXH@Z`), 0x007898F0 `?GetDefaultAmountOfMoneyWanted@CTCMoneyReceiver@@SIJXZ` (was `?AddChildPrimitive@@YIHXZ`), 0x00BCA100 `?GetTotalBytesAllocated@?$CEngineDynamic3DResourceManager@V?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@@@UBEJXZ` (was `?Get@T@@QAEHXZ`).

**Headers.** None changed. CTCForcePushPower rows use engine/CTCBase.h with a local derived declaration (as the landed 0x00771820); NDisplayView::CViewBase, NUISystem::CIMEFont and CTCMoneyReceiver have no shared header anywhere under rebuild/include and are declared locally. 0x00BCA100 uses engine/CEngineVertexBufferPool.h (the template body plus its explicit instantiation for the one retail argument).

**Rows.** NDisplayView::CViewBase::OnUninit 0x0069E830 (`ret`), CTCForcePushPower::OnKill 0x007A5440 (`ret`) and ::HasFrameUpdate 0x007A6160 (true), NUISystem::CIMEFont::SetHeight 0x00404940 (Height +0x10, Ego_r layout), CTCMoneyReceiver::GetDefaultAmountOfMoneyWanted 0x007898F0 (static __fastcall, 50). All MATCH. Each virtual is at the vftable slot the symbol map's `vt` source names (checked against the retail RTTI vftables with vtslot.py). Also CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3> >::GetTotalBytesAllocated 0x00BCA100 (TotalMemAllocated +0x0C, slot 0), MATCH.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (6).** group-1 collisions: each row leaves a shared made-up spelling it defined with other rows (0069e830 ?Hook@T@@QAEXXZ, 007a5440 ?Hook@T@@QAEXXZ, 007a6160 ?Get@T@@QAE_NXZ, 00404940 ?Set@T@@QAEXH@Z, 007898f0 ?AddChildPrimitive@@YIHXZ, 00bca100 ?Get@T@@QAEHXZ) and defines its own PDB spelling; no landed row referenced the old spellings at these addresses.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00404940 standin -> agree_pdb; 0069e830 standin -> agree_pdb; 007a5440 standin -> agree_pdb; 007a6160 standin -> agree_pdb; 00bca100 standin -> agree_pdb; 007898f0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six small virtual and static members define their PDB names instead of shared made-up T:: stand-ins, 6 rows, 6 tracker moves (LF3 kit LF5_VSTUB_1)`
- Body: `Six small members (a view's OnUninit, two force-push component virtuals, the IME font's SetHeight, the money receiver's default amount and the vertex-buffer pool manager's GetTotalBytesAllocated) take their PDB names and leave shared made-up stand-ins. Built at 180c77ca75: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
