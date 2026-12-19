# LF2_DSACCEL_1: CDSoundAccelerationQuery::FindDeviceInterface moves onto its shared header, so FindDeviceInterfaceCallback lands

Link-first kit (LF2). It covers HOLDS.tsv item 0x00C5DAA0 (missing_code_hold) and the retype of 0x00C5DB40 that unblocks it. 1 new row,
1 landed row ported in place, 1 shared header gets a guarded opt-in. Plain C++, no asm.

## Rows
| row | change | grade |
|---|---|---|
| 0x00C5DB40 CDSoundAccelerationQuery::FindDeviceInterface | retype: the local CDSoundAccelerationQuery model replaced by engine/CDSoundAccelerationQuery.h; the callback's parameter spelled by the dsound.h tag `_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA` | RELOCATION_MATCH (/GS), leaf unchanged |
| 0x00C5DAA0 CDSoundAccelerationQuery::FindDeviceInterfaceCallback | new row: the stdcall enumeration callback (render device, null-GUID or id match, record id, strncpy 0x103 + NUL into the owner) | RELOCATION_MATCH, test PASS |

## Why
- The MC3 hold had two causes:
  - one dsound.h type had two spellings: the caller used the typedef name `UDSPROPERTY_...`, the landed twin dsEnumDevices 0x00C5E220 the tag `U_DSPROPERTY_...`;
  - the caller modelled CDSoundAccelerationQuery locally although the header exists, so it could not become an owner.
- Both are fixed. Caller and row now agree on `...PAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z`.

## Header opt-in (engine/CDSoundAccelerationQuery.h)
- `FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE`:
  - adds FindDeviceInterface, the static callback and the {GUID, owner} enumeration context;
  - widens the class guard to this opt-in;
  - declarations only, no layout change (m_deviceInterfacePath, 260 bytes at +0, as before).
- The existing FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 path is unchanged.

## Leaf line
- HEAD's `// Leaf:` line of 0x00C5DB40 was cut short at `@@`, so its self_symbols graded column was short as well. The line now carries the full `?FindDeviceInterface@CDSoundAccelerationQuery@@QAEXPBU_GUID@@@Z`, which the strict leaf regrade needs. SELF_SYMBOLS.tsv has an added line with the full spelling.

## Test
- The landed test of 0x00C5DB40 spelt its host struct by the old typedef name. It now uses the tag (`_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA`), so no source binds the retired spelling. The test still passes.

## Names
- Both are descriptive (libpk / GameCODA vendor rule).
- FindDeviceInterface already has its descriptive_names line.
- The callback gets one (DESCRIPTIVE.tsv add, basis style).

## Link items cleared
- unresolved: the caller's spelling of 0x00C5DAA0 had no definition (missing code). The row now defines the spelling the caller binds.
- HOLDS.tsv line 0x00C5DAA0 can be deleted.

## Tables
- reloc_bindings: the old typedef-name spelling is swapped for the tag spelling (same target 0x00C5DAA0, witness 0x00C5DB40).
- Tracker: 0x00C5DAA0 agree_unverified -> agree_descriptive.

## Landing
- Queue subject: `land: LF2_DSACCEL_1, CDSoundAccelerationQuery::FindDeviceInterface moves onto its shared header and its enumeration callback gets a row, 1 row + 1 in-place port (link-first kit LF2_DSACCEL_1)`
- Body: `0x00C5DB40 modelled CDSoundAccelerationQuery locally and spelled the DirectSound device-description parameter by its typedef name, so the held callback 0x00C5DAA0 could not land under one spelling. The caller now uses engine/CDSoundAccelerationQuery.h (one guarded opt-in: the member, the static callback and the enumeration context) and the dsound.h tag spelling its twin dsEnumDevices uses, leaf unchanged; the callback lands as a byte-matching row with a descriptive name.`
