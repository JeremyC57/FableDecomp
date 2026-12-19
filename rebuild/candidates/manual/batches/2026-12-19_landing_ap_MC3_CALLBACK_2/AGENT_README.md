# MC3_CALLBACK_2: dsEnumDevices and the two ImeUi SendCompString hooks

Missing-code kit (MC3 track, small referenced units in `LEFT_SMALL.tsv`, all on the full-link probe's missing list). 3 new rows, plain C++,
RELOCATION_MATCH, tests PASS. No landed row changes. Each row uses the spelling its landed caller binds.

| row | name | len | flags | stored by |
|---|---|---|---|---|
| 0x00C5E220 | dsEnumDevices (DirectSound device-enumeration callback) | 126 | base | CSalOutputKS::Create 0x00C5E4E0 |
| 0x00CB25F0 | SendCompString (ImeUi.cpp, Unicode window) | 115 | /Gr /GS | ImeUi_Initialize 0x00CB5180 |
| 0x00CB2230 | SendCompString_Ansi (ImeUi.cpp send path for an ANSI window) | 209 | /Gr /GS | ImeUi_Initialize 0x00CB5180 |

- dsEnumDevices: for a render device (DataFlow 0) whose id matches the request, or any device when the request is the null GUID `__uuidof(0)`
  0x012B8FF4, it copies the id and the KS interface path (strncpy 259, then terminates) and stops the enumeration.
  - The GUID tests are the inline memcmp of IsEqualGUID.
  - Types follow dsound.h (`_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA`, the tag the landed caller's spelling uses).
- SendCompString and SendCompString_Ansi:
  - Both are /Gr /GS, like their landed ImeUi.cpp neighbours (0x00CB2590 ComposeCandidateLine). NEW_ROWS carries the flags, and each source has
    the `// Flags:` line.
  - SendKeyMsg is spelt as in the landed 0x00CB2710.
  - SendCompString_Ansi uses the index loop for the OnChar path, which gives retail's scheduling (the pointer loop puts the `mov esi` before the
    branch).

## Names
- SendCompString: Ego_r.pdb 0x00C937F0 and FableWin.pdb 0x0357F9E0 name it, as an undecorated file-static there. It is used here in the external
  spelling the landed caller binds.
- dsEnumDevices and SendCompString_Ansi: no PDB names them. Each has a DESCRIPTIVE.tsv line (caller-binding / style).

## Held from this batch
- 0x00C5DAA0 CDSoundAccelerationQuery::FindDeviceInterfaceCallback, dsEnumDevices' twin, is held.
  - The landed caller 0x00C5DB40 spells its parameter `UDSPROPERTY_..._A_DATA`. dsound.h's tag is `_DSPROPERTY_...`, so one type would have two
    spellings.
  - Respelling the caller makes it an owner. It models CDSoundAccelerationQuery locally while engine/CDSoundAccelerationQuery.h exists, so strict
    step 4 would reject it.
  - The fix is to retype 0x00C5DB40 onto that header, with the callback added as an opt-in.

## Gate notes
- Tracker: 2 expected moves agree_unverified -> agree_descriptive (EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: MC3_CALLBACK_2, dsEnumDevices and the ImeUi SendCompString / SendCompString_Ansi hooks get manifest rows and byte-matching sources, 3 rows (missing-code kit MC3_CALLBACK_2)`
- Body: `CSalOutputKS::Create and ImeUi_Initialize pass these three functions by address under spellings that had no manifest line, so the full-link probe found them unresolved. Each new row is plain C++ under the caller's spelling (RELOCATION_MATCH, tests PASS); the two ImeUi rows carry the /Gr /GS flags of their ImeUi.cpp neighbours. SendCompString is the Ego_r / FableWin name; dsEnumDevices and SendCompString_Ansi take descriptive lines. 2 tracker moves to agree_descriptive.`
