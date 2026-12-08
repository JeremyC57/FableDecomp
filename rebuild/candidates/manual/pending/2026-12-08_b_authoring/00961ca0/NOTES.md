# 0x00961CA0 CAIStateGroup_IceTrollIcicleAttack::IsRunnable -- working, 0 grades (b1208 run 20 ended on context before the first draft)
Research only. FableWin.pdb ?IsRunnable@CAIStateGroup_IceTrollIcicleAttack@@MAE_NXZ = 0x02C2DA30 (calls/jumps read with fwn.py).
FableWin statement order (release bytes agree):
- `CTCTargetingBase* targeting; if (GetCreature().GetTC(&targeting))` (GetTC<CTCTargetingBase> expanded: `test ch,1` = TC 8, LowerBound 0x0040F020),
- `target = targeting-><virtual +0x74>()` (FableWin `call edx`), `if (IS_THING_ALIVE(target))` (IS_THING_ALIVE<CThing*>, inline `test [ebp+91h],1`),
- `CDefPointer<const CSnowTrollDef> def(<ENullDef>)`; one condition `GetCreature().GetPBaseDef()->GetSubDef(&def) && def->[+0x5C] > 0.0f`
  (retail: the GetPBaseDef temp is a counted pointer, `inc [esi+4]`, GetSubDef<CSnowTrollDef> out of line 0x008C7A70 (landed), the bool
  kept in [esp+13h], the temp released before the test: so the whole test is one full-expression),
- then `(target->GetPos() - GetCreature().GetPos()).GetSquaredMagnitude2D() < GFSqr(def->[+0x5C])` (GetPos 0x004C73D0 out of line,
  `fcompp ; test ah,5 ; jp`), and on success `PTarget(+0x14) = CIntelligentPointer<CThing>(target); return true;` (inline ctor, vtable
  0x01238C6C, SetPItem, GetPItem, SetPItem, dtor), def released on every exit.
- Model to start from: landed 0x00954B50 CAIStateGroup_MazeTutorialBattleTeleport::IsRunnable (same family: targeting, GetSubDef, PTargetThing).
Not checked yet: the class header (engine/CAIStateGroup_IceTrollIcicleAttack.h members, IsRunnable opt-in), CSnowTrollDef's +0x5C member
name (Ego_r layout), the targeting virtual's name at +0x74, CDefPointer's ENullDef ctor opt-in.
