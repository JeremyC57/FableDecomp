# Coordinator rulings (2026-12-02): C12

- **0x00889950 is held (verifier block).** The respell gives it the mutable PA `std::__copy<CBlendedEnvironmentTheme*, ...>` instance. Retail call sites and the STLport source make it the const-first PB instance; 0x00889830 is the PA one.
  - It is settled as one unit with 0x00889830 and 0x0088A520 (queued C12-PAPB).
  - C12-R1 (partial narrowing) is moot until then. By precedent (RN-WN1D-3 / R513-2) narrowings do land.
- **C12-R2: yes.** include/fable_string.h serves CCharString / CBasicString<char>, so a row-local CBasicStringChar rename is a header dodge. u22 / u23 stay header_lane, waiting for the C12-F1 / F2 out-of-line declarations (Erase / Append / MakeOwnCopyOfData).
