# CX1_PDBSELF_2: three small members (CAFile::GetSafeSectorSize, CTexture::IsBusy, CThingAICreature::PeekPLoudestDetectableSound) define their PDB names instead of stand-ins other rows also define

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_2.tsv`, `logs/edits.patch`). Built at d0eeeb824c. Gated at d0eeeb824c: `KIT_CX1_PDBSELF_2_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x00997B30 `?GetSafeSectorSize@CAFile@@SIJXZ` (was `?AddChildPrimitive@@YIHXZ`), 0x009F9D50 `?IsBusy@CTexture@@QBE_NXZ` (was `?fn_operator@@YI_NXZ`), 0x0082FEC0 `?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ` (was `?AddChildPrimitive@@YIHXZ`).

**Headers.** Three guarded add-only opt-ins, one declaration each, off by default: FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE (engine/CAFile.h), FABLE_RETAIL_CTEXTURE_ISBUSY (engine/CTexture.h), FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND (engine/CThingAICreature.h, both class forms). No layout change.

**Rows.** The three self rows were free-function stand-ins under propagated labels and are now member bodies on the shared headers (MATCH, 6 / 3 / 3 bytes). The six callers rename the callee: 0x00A69810 and 0x00A69830 through the shared header (their +0x20 member is typed `CTexture*`), 0x00911630, 0x00933AA0, 0x00933AE0 and 0x00502170 through the shared headers too (0x00502170 also moves its row-local CCharString / CWideString models onto fable_string.h). All six stay RELOCATION_MATCH. Tests are standalone copies and are unchanged.
**Ownership.** The three targets are Codex-released link-first items (CX1 list); the callers are binder rows (reserved.py with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", link_first ownership).
**Flat-form header edits (for a later gen_class_headers.py run to carry over).** engine/CThingAICreature.h, generated flat class: guarded add-only `FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND` (one declaration; used by rows 0x00911630 and 0x00933AA0, which include the header in its default form). The other two opt-ins of this kit are in hand-written class forms only.

**Oracle names (3).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00997B30 (`_global::ReturnConst_2048_00997b30` -> `CAFile::GetSafeSectorSize`), 0x009F9D50 (`_global::ReturnFalse_ret0_009f9d50` -> `CTexture::IsBusy`), 0x0082FEC0 (`_global::ReturnZero_ret0_0082fec0` -> `CThingAICreature::PeekPLoudestDetectableSound`).

**Link items cleared (3).** 0x00997B30 and 0x0082FEC0 stop defining the 4-row spelling of the free `AddChildPrimitive` stand-in, 0x009F9D50 the 2-row `fn_operator` stand-in: three group-1 collisions cleared; each row and its callers now agree on the PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 0082fec0 split_unknown -> agree_pdb; 00997b30 split_unknown -> agree_pdb; 009f9d50 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: three small members (CAFile::GetSafeSectorSize, CTexture::IsBusy, CThingAICreature::PeekPLoudestDetectableSound) define their PDB names instead of stand-ins other rows also define, 9 rows, 3 tracker moves (CX1 kit CX1_PDBSELF_2)`
- Body: `Link-first group 1 (Codex-released): 0x00997B30, 0x009F9D50 and 0x0082FEC0 defined stand-in spellings that other rows also define; they now define CAFile::GetSafeSectorSize, CTexture::IsBusy and CThingAICreature::PeekPLoudestDetectableSound (Ego_r + FableWin, address order checked) behind guarded add-only header opt-ins, and their six callers bind those spellings. Built at d0eeeb824c: 3 moves expected (split_unknown -> agree_pdb).`
