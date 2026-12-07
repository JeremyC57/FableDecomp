# held/sm_b (DEF48): 0x00454629 CSpecialEffectsDef::CSpecialEffectsDef on engine/CSpecialEffectsDef.h (+ 0x00454647 ??_G, 0x0045C8C3 Transfer)

Draft `00454629_draft.cpp` + the add-only opt-in `FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES` (HEADERS/; Transfer slot 18, GetSizeofClass slot 20).
- The ctor body is retail's 26 bytes exactly (implicit ctor; the wrapper CSpecialEffectsStringMap() inlined, map() called), and the same TU
  emits CSpecialEffectsStringMap() = retail 0x00453888.
- vtgate2 BAD on `??_7CSpecialEffectsDef@@6B@` (0x0123300C, 25 slots):
  - slot 0: our `??_GCSpecialEffectsDef@@UAEPAXI@Z` calls the implicit `~CSpecialEffectsDef` out of line (28 bytes); retail 0x00454647
    inlines it (44 bytes: `~_Rb_tree` 0x004518E1, CDefPointeeBase vftable store, ~CResource 0x009FC550, `pop ecx` = /Os).
  - slot 18: 0x0045C8C3's landed self is the made-up `?Transfer@S@@QAEXPAVCPersistContext@@@Z` (NAME_FIXES).
- Forms tried for slot 0 (address + mnemonic evidence in NOTES): /Os pragma before or after the includes; /O2 (inlines, but `add esp,4`
  and map() NEQ); user-declared `virtual ~CSpecialEffectsDef() { }` (no inline); FABLE_FORCEINLINE dtor (inlines but stores its own vptr
  first: GOTCHAS agentFAM10); /d2inlS20, /d2inlS39, /d2inlT200; `/Og-` + optimize("gs") (budget inliner; also moved map()); /O1.
  None gives retail's /Os body with the implicit dtor inlined. No landed header-based ??_G of this shape exists (110 retail rows with the
  CDefPointeeBase store + `pop ecx` tail are landed, all row-local models).
- Next step: an LTCG-style inline split (GOTCHAS landing fw, c2 trace of 0x107284A3) or a ruling that accepts the out-of-line call as
  vtgate NOTE debt; then port 0x0045C8C3 (slot 18) in the same run and pull T3 nf303 (keyed 0x00454629).
