# MC2_JOY_1: CJoystickDX::EnumAndInit 0x00AB6B10 gets its missing body, and its caller binds the PDB name

Gated KIT_MC2_JOY_1_GATES_PASS on origin/FullDecomp f5966811ed (logs/land_check.log).

- New row 0x00AB6B10 CJoystickDX::EnumAndInit: 506 B, RELOCATION_MATCH, test PASS. It is the DirectInput EnumDevices callback, protected static
  __stdcall BOOL. Ego_r.pdb (0x00C57100) and FableWin.pdb (0x034BA430) both name it.
- engine/CJoystickDX.h (replace): new opt-in FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT declares EnumAndInit and the slot-12 override
  SetExclusiveMode. It is declarations only; step 4b found 11 includers equivalent.
- Owner 0x00AB6DE0 CJoystickDX::SetExclusiveMode: name fix plus port. It passed the placeholder callback
  EnumJoysticksCallback_00ab6b10 over a local CJoystickDX model. It is now on the shared header and passes CJoystickDX::EnumAndInit.
  The bytes are the same, and the test is unchanged. TABLE_CHANGES deletes the placeholder reloc binding, whose only binder was
  0x00AB6DE0.
- CInputManagerDX has no shared header, so both rows model it locally up to DInput at +0x80, as the retail offsets show.
- Tracker: 00ab6b10 standin -> agree_pdb.

## Landing
- Queue subject: `land: MC2_JOY_1, the joystick's DirectInput enumeration callback gets its body and its caller the PDB name, 1 row (missing-code kit MC2_JOY_1)`
- Body: `Adds CJoystickDX::EnumAndInit 0x00AB6B10 (named in both PDBs), RELOCATION_MATCH with a passing test, on engine/CJoystickDX.h, which gains a declarations-only opt-in. The landed SetExclusiveMode 0x00AB6DE0 is ported onto that header and drops the placeholder callback binding (same bytes). Move: 00ab6b10 standin -> agree_pdb.`
