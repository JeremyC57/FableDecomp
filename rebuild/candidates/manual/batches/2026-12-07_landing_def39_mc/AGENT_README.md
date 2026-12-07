# runs/mc (DEF39 scope 2, R38-5): the CTCInventoryMagic ctor 0x0072DB90's pick-any destructor copy -- READY

R38-5 asked for a retail-order link proof of the 97-byte `??1CTCInventoryMagic@@UAE@XZ` copy in 0x0072DB90's object. The proof shows the copy
cannot be resolved by link order, and the source fix removes it.
- **Why the copy existed:** the ctor's model (FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22 without `_PASS22_DTOR`) declares no destructor, so VC7.1
  generated the implicit one for the vftable's `??_G`: a select-any COMDAT of 97 bytes (evidence/COMDAT.txt), NEQ against retail's 91.
- **Link proof (HEAD, evidence/LINK_ctor_dtor_HEAD.txt):** the landed dtor 0x0072DBE0 defines `??1CTCInventoryMagic@@UAE@XZ` as a NODUPLICATES
  COMDAT (91 bytes), so VC7.1 3077 link.exe refuses the pair with LNK2005 in both orders (ctor first, dtor first). No link order keeps
  retail's bytes; in retail the destructor is one out-of-line definition in this TU.
- **Fix:** the row also defines FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR (the landed dtor 0x0072DBE0's model of the same header: the
  user-declared `virtual ~CTCInventoryMagic()` of Ego_r + FableWin and the retail overrides). The object now has `??1` as an undefined external;
  linked with 0x0072DBE0 it links clean and keeps 0x0072DBE0's body (evidence/LINK_ctor_dtor_NEW.txt).
- Leaf unchanged: strict headers + strict leaf RELOCATION_MATCH PASS at HEAD and after. Comment block added; no other source change.
- vtmi (evidence/VTMI_HEAD.txt / VTMI_NEW.txt): the CBase table 0x012668D8 goes from 3 BAD (__purecall) to OK; the primary 0x012668EC from 10 BAD
  to 4. The 4 left are the dtor 0x0072DBE0's own 4 (target-side stand-in spellings: 0x0072DAC0, 0x005BFB96 Copy, 0x0072DD10 `_Clear@8`,
  0x0057A233), so the new slot lines are the ones 0x0072DBE0 already witnesses (no TABLE_CHANGES).
- Gates: relsym 0 problems; pk_all: HEAD 1 NEQ (the ??1 copy) -> 0 NEQ; ppcheck same; land_check pre PASS after the claim check. Tracker: no
  move (measured). No header change.
