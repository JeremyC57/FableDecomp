# Landing def70_img (2026-12-09, account A, agent DEF70)

One row: 0x0055FC90 `CTCHeroOnlineScoreboard::GetCachedImage`, self respell and full header port (D-DEF64-2).

- Self `...@@QAE?AUCTexturePointer@@ABVCWideString@@J@Z` -> `...@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z` (Ego_r 0x005D8B70 +
  FableWin 0x022E4320; the spelling binder 0x0055FEC0 already bound). 560 bytes, byte-equal; every row-local model is gone.
- Callee fix: the free `GetSaveDir` was made up; 0x0041A5B0 is `NResourceDirectoryNames::GetScoreboardImageCacheDir` (both PDBs).
- Header: engine/CCountedPointer.h gains two scaffolding opt-ins in the NF225 `_SIZE_BODY` block (`..._CTEXTURE_SHAREDATA_SIZE_BODY`,
  `..._CTEXTURE_ASSIGN_SIZE_BODY`) so the row's pick-any copies of ShareData / operator= equal their owners 0x0042913A / 0x00429A62. One
  existing `#if` line is extended with the two new macros; everything else is added lines. PPID.txt is the coordinator's includer proof.
- Table: 3 made-up lines deleted (census: no other landed source uses them), 2 added. T3 nf311 0x005698A0 resolved and removed.

## Rulings (coordinator)
- RN70-1: the stand-in self of 0x0042913A (`?ShareData@CCPtr@@QAEXPAXPAJ@Z`) does not block the opt-in; its self respell to
  `ShareData<CTexture>` is queued (also the stand-in selves 0x005669C0 and 0x008FCF90).
- RN70-2: a SELF_SYMBOLS line for a row that had none (ora2's 0x0091D930 / 0x0093D580) is the wanted form.

Left open: two stale phrases in the row's top comment; test unchanged. Inferred: buffer size 262 (261 gives the same frame),
`CPixelFormat(8,8,8,8)` as the source form, find / Reset as visible noinline bodies.
