# CXD_C8_SoundPlayParameters_1

Base: dc779457ef8143a689a7ec6f4e05d4f1bf804412

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 22 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c1bb80 (g26). The prior unit lacked a descriptive record at 00c1ba20. Check its evidence and the complete caller set together.
- 00c1bba0 (g26). The prior unit lacked a descriptive record at 00c1ba20. Check its evidence and the complete caller set together.

## Original review

24 descriptive decisions only. The initializer at 00c1bc90 remains a blocker. No staged edits, build, gate or measured moves. The pending check passed on 24 decisions against 44 ledger lines. The reservation check cleared all 32 listed addresses including the additional binders.

## Evidence

The evidence column in DECISIONS.tsv identifies the source and packed field for each spelling. The class and method signatures follow the 20-byte struct in rebuild/include/libpk/CSoundPlayParameters.h. The Ego_r CResourceOptions layout in ghidra_out/struct_layouts_egor.tsv supplies the **public** field names and types. 00c16310 transfers those fields in order. 00c27c10 selects overrides by mask, and 00c20580 reads each selected getter and calls its paired setter. No PDB / RTTI name found for the private methods. Insufficient naming evidence for a proven name. Keep the existing descriptive entries for the 13 addresses already registered, including both distance setters. Add the remaining descriptive entries with the basis in DECISIONS.tsv.

## Application constraints

- The old g26 distance setter batch lacked a descriptive for 00c1ba20. This group includes it. Use the landed stdcall encoder, keep the two scale operations in order and switch both helper binders together.
- The previous initializer port produced 133 bytes against 121. It is excluded. The landed 00c1bc90 compiles the setters before the initializer with automatic inlining disabled. Its scalar setters preserve ECX across calls. A port must retain that property without adding strong copies of the landed setters. Coordinate the shared header and prove this before switching those binders.
- Check both source and test models at 00c094a0, 00c12940, 00c199a0, 00c1bc90, 00c1e7d0, 00c20580, 00c61ca0 and 00c62530. Some do not appear in rows_touched. 00c094a0 currently labels the float pair as integer words, so keep the bits intact. At 00c199a0 and 00c62530 the maximum comes from the record at +8. 00c1e7d0 calls the signed loop-count getter. 00c61ca0 calls the probability getter. Preserve unrelated signatures and the symbols of the scale constants.
- Coordinate 00c12940 and 00c20580 with lane A. The adjacent 00c1bad0 belongs to that lane and is excluded. No shared header claim.

## Additional address references

- 00c1b9a0  `?SetDefaultRange@@YGXMM@Z`  
  one-source:00c1b9a0. 00c094a0 passes two words from +1c and +20. The self stores the floats at 0139c96c and 0139c970 for the two distance setters in 00c1bc90.
- 00c1b9c0  `?GetGain@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c20580. Mask 1 copies Gain. The byte at +0 scaled by 1/127 inverts SetGain at 00c1bb20.
- 00c1b9e0  `?GetPitch@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c12940. StartEvent adds spread to this return. The +8 word times 0.01 inverts SetPitch at 00c1bb40.
- 00c1ba00  `?GetPitchVar@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c20580. Mask 100h copies PitchVar. The +1 byte times 0.01 inverts SetPitchVar at 00c1bb60.
- 00c1ba60  `?GetMinDist@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c20580. Mask 4 copies MinDist. Reads +10h through DecodeFixed16, paired with 00c1bb80.
- 00c1ba70  `?GetMaxDist@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c20580. Mask 8 copies MaxDist. Reads +12h through DecodeFixed16, paired with 00c1bba0.
- 00c1ba80  `?GetPriority@CSoundPlayParameters@@QBEIXZ`  
  one-source:00c20580. Mask 10h copies Priority. Zero-extends +0ah into the unsigned return type used for CResourceOptions.Priority.
- 00c1ba90  `?GetLoopCount@CSoundPlayParameters@@QBEHXZ`  
  one-source:00c20580. Mask 20h copies LoopCount. Sign-extends the short at +4 into the signed int used by CResourceOptions.LoopCount.
- 00c1baa0  `?GetGainSendFaders@CSoundPlayParameters@@QBEGXZ`  
  one-source:00c20580. ApplyTo merges this +6 word with WhichGainSendFaders and writes it through 00c1bbe0.
- 00c1bac0  `?GetGroup@CSoundPlayParameters@@QBEIXZ`  
  one-source:00c20580. Mask 40h copies Group. Zero-extends +0ch to the unsigned Group type in CResourceOptions.
- 00c1bb00  `?GetProbability@CSoundPlayParameters@@QBEMXZ`  
  one-source:00c20580. Mask 200h copies Probability. The scaled +0eh word is compared to random chance in 00c12940.
- 00c1bb20  `?SetGain@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. Add16BitDriver passes CResourceOptions.Gain. Packs value times 127 into +0.
- 00c1bb40  `?SetPitch@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. Add16BitDriver passes CResourceOptions.Pitch. Packs value times 100 into +8.
- 00c1bb60  `?SetPitchVar@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. Add16BitDriver passes CResourceOptions.PitchVar. Packs value times 100 into +1.
- 00c1bb80  `?SetMinDist@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. CResourceOptions.MinDist passes to the setter writing the encoded word at +10h. Include the 00c1ba20 descriptive decision with this port.
- 00c1bba0  `?SetMaxDist@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. CResourceOptions.MaxDist passes to the setter writing the encoded word at +12h. Include the 00c1ba20 descriptive decision with this port.
- 00c1bbc0  `?SetPriority@CSoundPlayParameters@@QAEXI@Z`  
  one-source:00c16310. CResourceOptions.Priority is unsigned int. The setter writes its low word at +0ah.
- 00c1bbd0  `?SetLoopCount@CSoundPlayParameters@@QAEXH@Z`  
  one-source:00c16310. CResourceOptions.LoopCount is int. The setter writes the signed short at +4.
- 00c1bbe0  `?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z`  
  one-source:00c16310. CResourceOptions.GainSendFaders is unsigned short, packed at +6 and merged by the first mask in 00c20580.
- 00c1bbf0  `?SetPitchSendFaders@CSoundPlayParameters@@QAEXG@Z`  
  one-source:00c16310. CResourceOptions.PitchSendFaders is unsigned short, narrowed at +3 and merged by the second mask in 00c20580.
- 00c1bc00  `?SetGroup@CSoundPlayParameters@@QAEXI@Z`  
  one-source:00c16310. CResourceOptions.Group is unsigned int. The setter writes the low word at +0ch.
- 00c1bc10  `?SetInterruptable@CSoundPlayParameters@@QAEX_N@Z`  
  one-source:00c16310. CResourceOptions.Interruptable supplies the bool controlling bit zero of +2. Preserve the field spelling.
- 00c1bc70  `?SetProbability@CSoundPlayParameters@@QAEXM@Z`  
  one-source:00c16310. CResourceOptions.Probability is scaled by 65535 and packed into the word at +0eh, read at 00c1bb00.
