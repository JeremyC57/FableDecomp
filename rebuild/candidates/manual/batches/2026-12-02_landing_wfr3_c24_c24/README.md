# wfr3 landing (2026-12-02): closure pool C24, 3 binder rows, 4 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C24/` (28 units: 4 ported, 3 header_lane, 21 held; VERDICTS one reason each). Rulings are in COORDINATOR_RULING.md there.

## Rows

- 0x009FCD40 (u28): the row-local CVolume / CVolumeTexture become engine/CVolume.h + engine/CVolumeTexture.h (the landed twin 0x00A69550 form). The call binds `?Swizzle@CVolume@@QAEXAAVCVolumeLockedBox@@@Z`; the self moves from the made-up `?ForwardToVolumeLevel@CVolumeTexture@@QAEXKPAX@Z` to FableWin `?Swizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z` (catalog relabel CVolumeTexture::Swizzle).
- 0x00433670 (u12): the stand-in global CUIDef and free CUIDef_Alloc become engine/NUISystem_CUIDef.h (FABLE_RETAIL_CUIDEF_ALLOC). The call binds `??0CUIDef@NUISystem@@QAE@XZ`; the self moves to the PDB `?Alloc@CUIDef@NUISystem@@SIPAVCDefClassBase@@XZ` (Ego_r + FableWin).
- 0x00936070 (u2): the row-local stand-in filter class CThingFilter_OnFire is renamed to its PDB name CThingFilter_IsOnFire (C03-2); the call binds `??RCThingFilter_IsOnFire@@QBE_NABVCThing@@@Z`. Its self stays a stand-in template instance until the whole-row port C24-F7.

Gates: lander 3 landed; tracker exactly the 4 expected moves; pk 0 leaf-referenced NEQ (one reach-only NEQ `CThing::IsIncludedInThingScans` copy in 0x00936070, also NEQ at HEAD: debt); witness 3 of 3, control 3 of 3. Purity genuine.

## Moves

0x00A67440, 0x0062FE60, 0x006A8A80 split_fixable -> agree_pdb; 0x009FCD40 agree_unverified -> agree_pdb. agree_pdb is now 33,005. 0x00433670 narrows 3 -> 2 spellings. T3 closed: nf303 504, nf311 1051, rename2 3158.

## Rulings

- Verifier block: 0x00531BA0 pulled (an open HOLDS line names its leaf-referenced NEQ copy), with its ConvertToScreen table line, the 0x0052E580 move and T3 nf303 756.
- C24-R1: 0x00433670 lands while T3 nf303 line 755 (its own split) stays open. The lander's holds stage stops on it, so the line was pulled for the landing and restored (C06-R4 handling).
- C24-R2: no DESCRIPTIVE line for 0x00936070's stand-in self (descriptive_names lists best-guess names, not stand-ins); C03 precedent governs.
