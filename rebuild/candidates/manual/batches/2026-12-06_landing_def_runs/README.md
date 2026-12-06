# DEF respell runs: CAIScratchpadDef ctor, RecentreCamera, Close (2026-12-06, Account A)

Three one-row land_scripted runs by agent DEF, landed with land_check (pre / land / relabel / tracker / pk / rename / witness, `*/checks/`).
- **scratchpad:** 0x007ABB30 respelt `??0CAIScratchpadDef@@QAE@XZ` -> `??0CAIScratchpadDef@@AAE@XZ` (both PDB name sets and type records:
  private, user-declared) on engine/CAIScratchpadDef.h (VIRTUAL_MODEL + CTOR_DECL + new add-only `_CCHARSTRING_MEMBERS`: the four string
  members typed CCharString at their existing offsets). Was strict HEADER_POLICY at HEAD; now RELOCATION_MATCH strict, 0 WARN.
- **recentre:** 0x006978C0 -> `?RecentreCamera@CGameCameraManager@@QAEXXZ` (both PDB name sets + Ego_r donor order; was a free
  `AskHeroQuestion` stand-in). MATCH strict, new test; relabel CGameCameraManager::RecentreCamera.
- **close:** 0x0066E73D -> `?Close@CManager@NHeroInformationScreens@@QAEXXZ` (queue land1116gn; its landed binder 0x004A0220 already binds
  it). MATCH strict; relabel.
- Binder census: no landed row bound the old spellings; TABLE_CHANGES header-only. Tracker: exactly the 3 expected moves
  (agree_unverified / split_fixable -> agree_pdb), agree_pdb 33,354. pk: R524-1 NOADDR notes only. rename, witness OK.
- Closes NAME_FIXES_QUEUE `PRIORITY def1` (0x007ABB30), `PRIORITY def3` 0x006978C0 and land1116gn (0x0066E73D).
