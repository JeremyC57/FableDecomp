# CXD_C8_Mixer_1

Base: 56a0fbad14988c3d2750b8f6ebd30d756e13ab03

Fifteen decisions, nine dependent unwind records and one retained destructor. Decisions only. No source edits, header claims, builds or measured moves. The tracker showed 17 stand-ins and eight unresolved splits. The pending check passed against 846 ledger lines. The kit passed reservation. The 40-address scan also includes parked D4 wrapper 00c09830 and P2 caller 00c15b90. Neither is claimed here.

## Mixer proof

CSoundSystem::GetMixer at 00c0a5b0 returns Params at +0x34 as LHA::CMixer*. The constructor 00c0b200 and destructor 00c0a9a0 install 012b1e84. The table has exactly nine entries. Slots 0 through 2 are 00c0b380, 00c0af90 and 00c0b060. The remaining six entries align with the two PDB field lists in method order, bounds, names and parameter types. The object layout and offsets are asserted in libpk/CAudioParamBlock.h.

| Slot | Retail | LHA::CMixer | FableWin 70bfd / 70bfc | Ego_r 62cd1 / 62cd0 |
| --- | --- | --- | --- | --- |
| 3 | 00c0aa10 | GetGainSendFaderCount | 70bf1 | 62cc5 |
| 4 | 00c0aa40 | SetGainSendFaderName | 70bf2 | 62cc6 |
| 5 | 00c0ab60 | SetPitchSendFader | 70bf3 | 62cc7 |
| 6 | 00c0aad0 | GetPitchSendFader | 70bf0 | 62cc4 |
| 7 | 00c0ac00 | GetPitchSendFaderCount | 70bf1 | 62cc5 |
| 8 | 00c0ac30 | SetPitchSendFaderName | 70bf2 | 62cc6 |

Both PDBs encode unsigned int as 0x75 and float as 0x40. Name pointers are FableWin 110d through 110c and Ego_r 1358 through 1357, each a pointer to const char. The private concrete names are descriptive. The shared concrete header currently reaches slot 2 with the gain reader switch. The proven-virtual opt-in in EXTRA_RULES requires same-class proof. These records support the interface but provide no private-class PDB match. A header owner must resolve that difference before porting these rows.

## Binder dependencies

- The factory caller 00a3ef00 belongs to AudioStorage and has a retained DriverGroups self. Refresh its spelling after landing. The factory creates the system with 00c094a0. Keep its setup model and the existing shared owner layout synchronized.
- Keep the established CAudioParamBlock destructor. ONE_ADDRESS names the existing unwind 01210df0. D4 disposition is needed for 00c09830.
- SetMaskBit16 and SetMaskBit8 forward to 00c0ae70 with the selected bit limit. Coordinate 00c2c590 and 00c2c600 with EventObjects and keep their unsigned mask pointer arguments. The formatter at 00c0ad10 uses the two strings immediately following the mixer table and the library CString helpers.
- GetGain requires the descriptive entry absent at the prior g26 refusal. Its value-first fastcall declaration of MultiplyMaskedParams preserved retail scheduling. Require full equivalence at both sites before reconciling the declaration. The matching GetGain caller 00c34440 is covered by PooledResources. The separate CTarget at 00c361f0 belongs with the ambient grid.
- At 00c15a70 the two callers store a float from ST0. The player constructor 00c16050 sets gain mask +0xc and global gain +0x10. Its other caller 00c15b90 is owned by P2 and follows SetGlobalGain at 00c15e30. Coordinate the constructor and the pitch caller 00c15c00 with StreamInstance and LHASystems.
- P5C_RD_1 lists 00c0b510 as an owner for literal pool work. Keep SetImmediate and align the remaining Reset caller at 00c3a970 after the owner and EventObjects decisions settle.

Refresh the tracker, reservations and pending decisions after each dependency lands. DECISIONS.tsv includes the evidence for each proposed spelling.

## Additional address references

- 00c096e0  `?CreateSoundSystem@@YGPAUCSoundSystem@@PAUCSoundSystemSetup@@@Z`  
  one-source:00a3ef00 and libpk/CSoundSystemOwner.h. Preserve the factory signature used by the sound manager. It allocates the system, calls 00c094a0 with the setup and resolved entry and returns the new instance.
- 00c0aee0  `?SetMaskBit16@@YIXK_NPAG1@Z`  
  one-source:00c0ae70 and 00c087c0. Retain the measured fastcall used in the sixteen-bit path. Forwards index, boolean and two mask pointers to SetMaskBit with limit 16.
- 00c0af00  `?SetMaskBit8@@YIXK_NPAG1@Z`  
  one-source:00c0ae70 and 00c0a8c0. Retain the measured fastcall used in the eight-bit path. Forwards index, boolean and two mask pointers to SetMaskBit with limit 8.
- 00c0b130  `?GetPitch@CAudioParamBlock@@QBEMMG@Z`  
  one-source:libpk/CAudioParamBlock.h and 00c34410. Retain GetPitch. The matching voice caller passes a float and pitch mask to the eight-factor calculation. The music player uses the mask at +0xe.
- 00c0b180  `?MultiplyMaskedParams@@YIMPBUCRampedParam@@KMK@Z`  
  one-source:00c0b420 and 00c0b200. Retain the measured fastcall. ECX holds the gain array and EDX the mask. The two stack words hold the initial float and count. GetGain passes 16 ramped parameters.
- 00c0b420  `?GetGain@CAudioParamBlock@@QBEMMG@Z`  
  one-source:libpk/CAudioParamBlock.h and 00c34440. Retain GetGain. Multiplies the input by masked gains at +4 through 00c0b180 and clamps the float to zero through one. CVoiceParams uses this signature.
