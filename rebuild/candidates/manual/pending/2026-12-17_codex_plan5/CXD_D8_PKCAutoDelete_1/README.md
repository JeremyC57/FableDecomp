# CXD_D8_PKCAutoDelete_1

Base: 716b4e2d86bd5c8c8e98cf4e3ef815a87dbf52e5

The pending checker accepted 11 decisions. The 6 associated unwind records inherit their parent spellings. The tracker confirmed each one remained open. These names are descriptive. Each new spelling requires the basis in DECISIONS.tsv at integration. No PDB or RTTI name was found.

These template decisions need to land with their owners. The bank factory at 00c08d40 has a prior pick-any mismatch and defines the getter and release bodies in the same translation unit. The metadata loader binds the bank data specialization. The record list transfer rows 00c2f7d0, 00c2fa20 and 00c2fc70 each define a release helper in the transfer body. Coordinate those owners and their unwind rows before attempting the template port. Do not add a second strong definition for any of the helpers.

The type assignments use the host class from CScriptHost.h and the three CBankData field types in CBankProcessor.h. In particular, the event record uses a struct key in the source and its decorated names.

## Decisions

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c09920 | `?GetChecked@?$PKCAutoDelete@VCScriptHost@@@@QAEPAVCScriptHost@@XZ` | LoadBank wraps the 0xa4-byte bank constructed at 00c0edf0 using vtable 012b25a8. The getter and release operation are both called on that holder. Their assertions name PKCAutoDelete.h. |
| 00c099f0 | `?Release@?$PKCAutoDelete@VCScriptHost@@@@QAEPAVCScriptHost@@XZ` | LoadBank wraps the 0xa4-byte bank constructed at 00c0edf0 using vtable 012b25a8. The getter and release operation are both called on that holder. Their assertions name PKCAutoDelete.h. |
| 00c17740 | `?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ` | The loader binds the typed getter at 00c17740 and release at 00c17850. Cleanup 00c17910 invokes 00c2ef30, frees the object and clears the owner pointer. |
| 00c17850 | `?Release@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ` | The loader binds the typed getter at 00c17740 and release at 00c17850. Cleanup 00c17910 invokes 00c2ef30, frees the object and clears the owner pointer. |
| 00c17910 | `??1?$PKCAutoDelete@UCBankData@@@@QAE@XZ` | The loader binds the typed getter at 00c17740 and release at 00c17850. Cleanup 00c17910 invokes 00c2ef30, frees the object and clears the owner pointer. |
| 00c2f030 | `??1?$PKCAutoDelete@USSampleHeader@@@@QAE@XZ` | The list at bank +0x00 owns SSampleHeader. Transfer 00c2f7d0 uses record 00c3b850 and releases ownership at 00c2f070. Cleanup 00c2f030 destroys the same item via 00c3b840. |
| 00c2f070 | `?Release@?$PKCAutoDelete@USSampleHeader@@@@QAEPAUSSampleHeader@@XZ` | The list at bank +0x00 owns SSampleHeader. Transfer 00c2f7d0 uses record 00c3b850 and releases ownership at 00c2f070. Cleanup 00c2f030 destroys the same item via 00c3b840. |
| 00c2f150 | `??1?$PKCAutoDelete@USDriverRecord@@@@QAE@XZ` | The list at bank +0x10 owns SDriverRecord. Transfer 00c2fa20 uses record 00c3b970 and releases ownership at 00c2f190. Cleanup 00c2f150 destroys the same item via 00c3b960. |
| 00c2f190 | `?Release@?$PKCAutoDelete@USDriverRecord@@@@QAEPAUSDriverRecord@@XZ` | The list at bank +0x10 owns SDriverRecord. Transfer 00c2fa20 uses record 00c3b970 and releases ownership at 00c2f190. Cleanup 00c2f150 destroys the same item via 00c3b960. |
| 00c2f270 | `??1?$PKCAutoDelete@UCEventRecord@@@@QAE@XZ` | The list at bank +0x20 owns CEventRecord. Transfer 00c2fc70 uses record 00c3b7a0 and releases ownership at 00c2f2b0. Cleanup 00c2f270 destroys the same item via 00c3b6b0. |
| 00c2f2b0 | `?Release@?$PKCAutoDelete@UCEventRecord@@@@QAEPAUCEventRecord@@XZ` | The list at bank +0x20 owns CEventRecord. Transfer 00c2fc70 uses record 00c3b7a0 and releases ownership at 00c2f2b0. Cleanup 00c2f270 destroys the same item via 00c3b6b0. |

## Unwind associations

| Parent | Unwind |
| --- | --- |
| 00c09920 | 01210c40 |
| 00c099f0 | 01210c60 |
| 00c17850 | 01211ec0 |
| 00c2f070 | 01213c80 |
| 00c2f190 | 01213ca0 |
| 00c2f2b0 | 01213cc0 |

No selected record was left unresolved.

These are decisions only. No header, source or gate results accompany this folder.
