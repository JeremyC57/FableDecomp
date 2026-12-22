# GEN_GDP_B: seven more adapter classes of PKCTRList<T>::ForEach

GEN_GDP_A (landed 46fc8ba666) made the adapters that `PKCTRList<T>::ForEach` builds on its stack instances of one template, `PKCTRItemAdapter<T>`.
These seven came from the NE3 lane after that kit was closed. They have the same shape and use the landed template; the kit changes no header.

| table | item type T | slot 0 Visit | slot 1 deleting destructor | destructor | ForEach that stores the table | funclet row |
|---|---|---|---|---|---|---|
| 0x012B28C8 | `CEvent` | 0x00C15400 | 0x00C15420 | 0x00C153F0 | 0x00C153A0 | 0x01211AD0 |
| 0x012B28D0 | `CEventScript` | 0x00C154B0 | 0x00C154D0 | 0x00C154A0 | 0x00C15450 | 0x01211AF0 |
| 0x012B3BA0 | `CSoundEventEntry` | 0x00C249A0 | 0x00C249C0 | 0x00C24990 | 0x00C24940 | 0x01213050 |
| 0x012B3BF0 | `CStreamBuffer` | 0x00C24BA0 | 0x00C24BC0 | 0x00C24B90 | 0x00C24B40 | 0x01213090 |
| 0x012B4A58 | `SSampleHeader` | 0x00C2F9E0 | 0x00C2FA00 | 0x00C2F9D0 | 0x00C2F980 | 0x01213D10 |
| 0x012B4A60 | `SDriverRecord` | 0x00C2FC30 | 0x00C2FC50 | 0x00C2FC20 | 0x00C2FBD0 | 0x01213D60 |
| 0x012B7EE8 | `CAmbientTrigger` | 0x00C47890 | 0x00C478B0 | 0x00C47880 | 0x00C47830 | 0x012156D0 |

**Why T.** T is the item type that the landed `PKCTRList<T>::ForEach` carries which stores the table. Both slots of every table were read in the exe.
All names are descriptive: libpk has no PDB or RTTI, and the template name is invented.

**The base table.** Each of the seven destructors stores the base table 0x012B1C90, and each bound it as `??_7T@@6B@`. They were the last seven rows to do so.
Now every row names it `??_7CVtable_012b1c90@@6B@`, so the address has one name.

**Funclet rows.** The seven rows in the last column only include the source of their ForEach. HAND.tsv gives each the pair that this kit already plans for
its parent (the table's name; map only). `gdel/funclet_hand.py` made the lines and stops when a parent pair is missing. Their self names do not change.

**Flags.** The deleting destructors and destructors compile with /EHsc: retail has the 30-byte deleting destructor that calls the destructor, which VC7.1
emits only with /EHsc (31 bytes with the destructor expanded otherwise). CATALOG_EDITS.tsv lists the rows.

**Declared differences.** In DECLDIFF.tsv only the ForEach rows appear. Their own function has retail's bytes; what changes is the local one-slot model
of the adapter, replaced by the shared two-slot class, so the unit emits that class's table and the pick-any copies of its members.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 17 at HEAD, 4 after the kit. New to the link: 0. (1 names are only new to these rows: a landed row already leaves them undefined.)

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 21. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 70:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C153A0 | `??1?$PKCTRItemAdapter@UCEvent@@@@UAE@XZ` | pick-any | 0x00C153F0 | pick-any | yes | new |
| 0x00C153A0 | `??_G?$PKCTRItemAdapter@UCEvent@@@@UAEPAXI@Z` | pick-any | 0x00C15420 | pick-any | yes | new |
| 0x00C153A0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C153F0 | `??_G?$PKCTRItemAdapter@UCEvent@@@@UAEPAXI@Z` | pick-any | 0x00C15420 | pick-any | yes | new |
| 0x00C153F0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C15420 | `??1?$PKCTRItemAdapter@UCEvent@@@@UAE@XZ` | pick-any | 0x00C153F0 | pick-any | yes | new |
| 0x00C15420 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C15450 | `??1?$PKCTRItemAdapter@VCEventScript@@@@UAE@XZ` | pick-any | 0x00C154A0 | pick-any | yes | new |
| 0x00C15450 | `??_G?$PKCTRItemAdapter@VCEventScript@@@@UAEPAXI@Z` | pick-any | 0x00C154D0 | pick-any | yes | new |
| 0x00C15450 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C154A0 | `??_G?$PKCTRItemAdapter@VCEventScript@@@@UAEPAXI@Z` | pick-any | 0x00C154D0 | pick-any | yes | new |
| 0x00C154A0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C154D0 | `??1?$PKCTRItemAdapter@VCEventScript@@@@UAE@XZ` | pick-any | 0x00C154A0 | pick-any | yes | new |
| 0x00C154D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24940 | `??1?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAE@XZ` | pick-any | 0x00C24990 | pick-any | yes | new |
| 0x00C24940 | `??_G?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAEPAXI@Z` | pick-any | 0x00C249C0 | pick-any | yes | new |
| 0x00C24940 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24990 | `??_G?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAEPAXI@Z` | pick-any | 0x00C249C0 | pick-any | yes | new |
| 0x00C24990 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C249C0 | `??1?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAE@XZ` | pick-any | 0x00C24990 | pick-any | yes | new |
| 0x00C249C0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24B40 | `??1?$PKCTRItemAdapter@UCStreamBuffer@@@@UAE@XZ` | pick-any | 0x00C24B90 | pick-any | yes | new |
| 0x00C24B40 | `??_G?$PKCTRItemAdapter@UCStreamBuffer@@@@UAEPAXI@Z` | pick-any | 0x00C24BC0 | pick-any | yes | new |
| 0x00C24B40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24B90 | `??_G?$PKCTRItemAdapter@UCStreamBuffer@@@@UAEPAXI@Z` | pick-any | 0x00C24BC0 | pick-any | yes | new |
| 0x00C24B90 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24BC0 | `??1?$PKCTRItemAdapter@UCStreamBuffer@@@@UAE@XZ` | pick-any | 0x00C24B90 | pick-any | yes | new |
| 0x00C24BC0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2F980 | `??1?$PKCTRItemAdapter@USSampleHeader@@@@UAE@XZ` | pick-any | 0x00C2F9D0 | pick-any | yes | new |
| 0x00C2F980 | `??_G?$PKCTRItemAdapter@USSampleHeader@@@@UAEPAXI@Z` | pick-any | 0x00C2FA00 | pick-any | yes | new |
| 0x00C2F980 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2F9D0 | `??_G?$PKCTRItemAdapter@USSampleHeader@@@@UAEPAXI@Z` | pick-any | 0x00C2FA00 | pick-any | yes | new |
| 0x00C2F9D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FA00 | `??1?$PKCTRItemAdapter@USSampleHeader@@@@UAE@XZ` | pick-any | 0x00C2F9D0 | pick-any | yes | new |
| 0x00C2FA00 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FBD0 | `??1?$PKCTRItemAdapter@USDriverRecord@@@@UAE@XZ` | pick-any | 0x00C2FC20 | pick-any | yes | new |
| 0x00C2FBD0 | `??_G?$PKCTRItemAdapter@USDriverRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FC50 | pick-any | yes | new |
| 0x00C2FBD0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FC20 | `??_G?$PKCTRItemAdapter@USDriverRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FC50 | pick-any | yes | new |
| 0x00C2FC20 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FC50 | `??1?$PKCTRItemAdapter@USDriverRecord@@@@UAE@XZ` | pick-any | 0x00C2FC20 | pick-any | yes | new |
| 0x00C2FC50 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C47830 | `??1?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAE@XZ` | pick-any | 0x00C47880 | pick-any | yes | new |
| 0x00C47830 | `??_G?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAEPAXI@Z` | pick-any | 0x00C478B0 | pick-any | yes | new |
| 0x00C47830 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C47880 | `??_G?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAEPAXI@Z` | pick-any | 0x00C478B0 | pick-any | yes | new |
| 0x00C47880 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C478B0 | `??1?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAE@XZ` | pick-any | 0x00C47880 | pick-any | yes | new |
| 0x00C478B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01211AD0 | `??1?$PKCTRItemAdapter@UCEvent@@@@UAE@XZ` | pick-any | 0x00C153F0 | pick-any | yes | new |
| 0x01211AD0 | `??_G?$PKCTRItemAdapter@UCEvent@@@@UAEPAXI@Z` | pick-any | 0x00C15420 | pick-any | yes | new |
| 0x01211AD0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01211AF0 | `??1?$PKCTRItemAdapter@VCEventScript@@@@UAE@XZ` | pick-any | 0x00C154A0 | pick-any | yes | new |
| 0x01211AF0 | `??_G?$PKCTRItemAdapter@VCEventScript@@@@UAEPAXI@Z` | pick-any | 0x00C154D0 | pick-any | yes | new |
| 0x01211AF0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213050 | `??1?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAE@XZ` | pick-any | 0x00C24990 | pick-any | yes | new |
| 0x01213050 | `??_G?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAEPAXI@Z` | pick-any | 0x00C249C0 | pick-any | yes | new |
| 0x01213050 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213090 | `??1?$PKCTRItemAdapter@UCStreamBuffer@@@@UAE@XZ` | pick-any | 0x00C24B90 | pick-any | yes | new |
| 0x01213090 | `??_G?$PKCTRItemAdapter@UCStreamBuffer@@@@UAEPAXI@Z` | pick-any | 0x00C24BC0 | pick-any | yes | new |
| 0x01213090 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213D10 | `??1?$PKCTRItemAdapter@USSampleHeader@@@@UAE@XZ` | pick-any | 0x00C2F9D0 | pick-any | yes | new |
| 0x01213D10 | `??_G?$PKCTRItemAdapter@USSampleHeader@@@@UAEPAXI@Z` | pick-any | 0x00C2FA00 | pick-any | yes | new |
| 0x01213D10 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213D60 | `??1?$PKCTRItemAdapter@USDriverRecord@@@@UAE@XZ` | pick-any | 0x00C2FC20 | pick-any | yes | new |
| 0x01213D60 | `??_G?$PKCTRItemAdapter@USDriverRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FC50 | pick-any | yes | new |
| 0x01213D60 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012156D0 | `??1?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAE@XZ` | pick-any | 0x00C47880 | pick-any | yes | new |
| 0x012156D0 | `??_G?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAEPAXI@Z` | pick-any | 0x00C478B0 | pick-any | yes | new |
| 0x012156D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |

## Landing
- Queue subject: `land: seven more adapters of the libpk list enumeration become instances of PKCTRItemAdapter<T> (GEN kit GEN_GDP_B)`
- Body: `The adapters of the lists of CEvent, CEventScript, CSoundEventEntry, CStreamBuffer, SSampleHeader, SDriverRecord and CAmbientTrigger: Visit, deleting destructor and destructor of each are members of PKCTRItemAdapter<T>. The base table 0x012B1C90 has one name now. All names descriptive (no PDB or RTTI in libpk).`
