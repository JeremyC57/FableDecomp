# CAMERAMODES_ALLOCMAIN (0084d270)
## Name
- 0084d270 `?AllocMain@CBaseInit@NCameraModes@@QBEPAVCBase@2@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z`: Ego_r.pdb and FableWin.pdb (read). engine/NCameraModes_CBaseInit.h declares it with this address; 00698f50 binds it. Today's self has no namespace and invented parameter types.
## Rows to edit (drafts, never compiled)
- 0084d270 (drafts/0084d270.cpp): shared headers of landed 0084e420 plus NCameraModes_CBaseInit.h. Fields, from the headers (read): def +0x4c LookOffsetZ, +0x50 FOV, +0x54 RollAngle; mode +0x0c DefaultObservedPositionZOffset, +0x04 DefaultFOV, +0x08 DefaultRollAngle.
- Header addition: the three members are protected; FableWin.pdb has public setters for them (SetDefaultFOV, SetDefaultRollAngle, SetDefaultObservedPositionZOffset). They are declared in engine/NCameraModes_CBase.h but have no inline body. drafts/NCameraModes_CBase_optin.txt is the text of the opt-in (lines 126-128, CYLINDER branch).
- 00698840 (drafts/00698840.cpp): calls 0084d270 by the pointer form. The same row is in GETDEF_CCAMERAMODEDEF, which changes its own name. The draft does both edits: use it in whichever kit lands first, and not twice.
## Settled
- Recommended: land with GETDEF_CCAMERAMODEDEF. Its rows 006988b0 00698c30 00698e40 call 00698840 by old spellings.
- If this kit lands alone: change only the AllocMain declaration and call in 00698840 and leave its own name.
- Fallback for 0084d270 without the header addition: keep the body, put a local `class CBase` and the include of NCameraModes_CBaseInit.h into namespace NCameraModes. HEAD has local models too, so this is no step back, but the shared form is preferred.
- Point to watch: HEAD copies +0x4c and +0x54 as `unsigned long`; the real members are float. Retail copies them through integer registers. If the float copy turns into fld/fstp through the setters, say so and use the fallback.
- No claim line exists for 0084d270.

STATUS: READY TO TRY (compile the 2 drafts and the new opt-in)
