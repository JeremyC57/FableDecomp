**Access and type as in the PDBs.** `GForcedStaticMapUpdateList` is a `CArray<CCharString>` (was `std::vector`), `StaticParticleSims` is protected (was public), `GAlreadyHovered` is a protected `std::list<CHoverable*>` (had three other names or types). `SThingNullName` and `DEFAULT_CAMERA_MODE_DEF` have internal linkage in retail, so each file has its own symbol for them.

**Shared header.** `CTexture.h` gets one new switch, `FABLE_RETAIL_CTEXTURE_BLANKTEXTURE`, that declares the private static `BlankTexture`. Without the switch nothing changes.

**Local classes replaced.** 0x0053D970 uses `engine/NUISystem_CMenuEntry.h` and `engine/NUISystem_CUIDef.h` now, 0x012289B0 uses `engine/CArray.h`; their own class models are gone. 0x0121A110 has the empty class `CDirtyDiscError`: no shared header has it, and the row had a made-up empty class in its place.

**Sound library.** The exit destructors 0x0122ADD0 0x0122ADE0 0x0122ADF0 0x0122AE30 take the landed names of their initializers (`g_soundLock`, `g_lock_0143bb14`, `g_DefaultAllocator`, `g_OpenAL`). No PDB covers this library; the kit does not judge these names. The rows of the sound lane that use other names for 0x0143BB14 are in the table above.

**Tracker moves.** An exit destructor that gets the table name `_$E2` goes to "standin", as the 55 rows of C_ATEXIT_1 and the 7 of E4_CALLS_2 did. `_$E2` is the compiler's own name; there is no better one, and each row has one name now instead of two.

## Left out
- 0x01229120 and 17 rows that use `CAnimationEntry::RegisteredComponentsByType` through `CAnimationEntry.h`: both PDBs have the member private, all of them bind it public. They agree with each other; the group can be put right in one kit later. The initializer 0x0121AE80 is in this kit and follows 0x01229120.
- 0x0122A9A0 defines `CMemoryAllocator::Deallocator` public, the PDB has it protected. No other row binds it; it needs a switch in `CMemoryAllocator.h`. Its initializer 0x01224240 is in this kit.
- 0x0121AE20 0x0121AE30 (CTCInventoryItem) and 0x0121A360 (`CPlayerGui::PGuiDef`) go with their groups in E4_INVSTAT_1 and E4_GUIDEF_1.
