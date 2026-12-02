# wfm4 landing (2026-12-02): unit AUDIO, new rows 0x00C0AF90 CAudioParamBlock::GetGainTarget + funclet 0x01210E95, 2 co-rows

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`. Hand-back: `pending/2026-12-01_wfm4_handback/AUDIO/`.

## What changed

- **Identity:** the placeholder class CUnprovenAudioChannelBank is the landed CAudioParamBlock. Its rows are slots 1 and 2 of retail vtable 0x012B1E84, beside the landed ctor 0x00C0B200, dtor 0x00C0A9A0 and SetSlot 0x00C0B380. The 52-byte "channel" is libpk/CFader.h's CRampedParam.
- **Header:** libpk/CAudioParamBlock.h gains the add-only opt-in FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS (two virtual declarations, in slot order).
- **Co-rows** (land_all run `2026-12-02_landing_wfm4_audio_audio`): 0x00C0B060 is respelled from `?ReadFirst@CUnprovenAudioChannelBank@@QAEMI@Z` to `?GetGainValue@CAudioParamBlock@@UAEMK@Z` and drops its row-local PKC* / CUnproven* models. Its EH funclet 0x01210EA7 follows its parent.
- **New rows:**
  - 0x00C0AF90 `?GetGainTarget@CAudioParamBlock@@UAEMK@Z` (/EHsc), RELOCATION_MATCH strict, with a test on the shared headers.
  - Its funclet 0x01210E95 (thin include row), RELOCATION_MATCH strict. Its self_symbols line was filled with the parent self by hand, because funclet rows carry no `// Leaf:` line.
- **Names:** libpk has no PDB, RTTI or class strings, so all four are descriptive (style basis), registered in descriptive_names.tsv. The basis wording was corrected to "GameCODA SDK per pass23 NAMING_EVIDENCE" (verifier note).
- **Moves:**
  - 0x00C0B060 and 0x01210EA7: standin -> agree_descriptive.
  - 0x00C0AF90 and 0x01210E95: None -> agree_descriptive.
  - agree_descriptive is now 2,102.

## Ruling RN-WM4AUDIO-1 (yes)

- The rows bind the landed `?g_settingsLock@@3VPKCCriticalSection@@A` for 0x0143BB14. No source names that global; this spelling is correctly typed, is not a placeholder, and adds no 8th spelling.
- Debt D-WM4AUDIO-1. F-WM4AUDIO-1 unifies all its binders on one evidence-based name.

## pk finding judged

- land_all's pk stage stopped on the renamed per-TU static `__ehhandler$` thunk: `__ehhandler$?GetGainValue@...`, gained NOADDR, reach y.
- It is HEAD's handler under the new parent name. HEAD's thunk reads EQ at 0x01210EAF, and the new GetGainTarget thunk reads EQ at 0x01210E9D with `--addrs` (verifier evidence) — the same case as the EAX landing.
- The witness stage was then run by hand: PASS.

## Debt and follow-ups

- **Debt:**
  - pre-existing 0x0143BB14 split;
  - PKCProtectionInstance callees agree_unverified;
  - the landed file name CUnprovenAudioChannelBank_ReadFirst_00c0b060.cpp (F-WM4AUDIO-3);
  - orphan libpk/CUnprovenAudioChannelBank.h (F-WM4AUDIO-2).
- **Follow-ups:**
  - F-WM4AUDIO-4: port slots 3..8 off their stand-in classes;
  - F-WM4AUDIO-5: retire NAME_FIXES_QUEUE line 10335;
  - F-WM4AUDIO-6: header-inline owner form.

## Gates

- **Verifier:** landable, may_land all four rows.
- **land_all:** lander 2/2, tracker exactly 2 moves, witness PASS.
- **New stage:** tracker exactly 2 moves.
- **Other:** purity genuine x4; multi-target lines 21 -> 21.
