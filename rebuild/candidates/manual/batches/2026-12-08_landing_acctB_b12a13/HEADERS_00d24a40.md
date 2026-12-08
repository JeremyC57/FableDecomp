# Header overlay for 0x00D24A40 (B12A run 13, 2026-12-08)

- engine/CQ_BowerstoneTownLifeIntroScript.h: copied from the current repo header; ONE add-only section
  `#ifdef FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH` (default branch token-identical) defining the nested entity
  script `CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh : CEntityScriptBase` (declarations only).
  Evidence: FableWin.pdb LF_CLASS 0x11E5D (fieldlist: ParentClass `CQ_BowerstoneTownLifeIntroScript&` (LF_POINTER 0x11E49 mode ref)
  +0x14 protected, PMasterData +0x18 protected, Alloc public static, GetParentScript public virtual, Init / Main private virtual, no
  inline attribute on Main); Ego_r.pdb CBowerstoneIntroGuardToPosh 28 bytes; landed Alloc 0x00D24330 (`push 1Ch`), Init 0x00D243E0,
  GetParentScript 0x00D243D0; vtable 0x012CB5E0 slot 1 = Main 0x00D24A40. Same form as the landed
  FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITCONTACT (0x00F0A960). Static assert sizeof == 0x1c added inside the opt-in.
- Touches no A-claimed header. The landed GuardToPosh rows (Alloc / Init / GetParentScript / scalar deleting dtor) still use local
  models; porting them onto this opt-in is a follow-up (not done here).
