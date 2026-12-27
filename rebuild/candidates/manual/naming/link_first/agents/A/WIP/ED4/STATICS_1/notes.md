**Access and type as in the PDBs.** `GForcedStaticMapUpdateList` is a `CArray<CCharString>` (was `std::vector`), `StaticParticleSims` is protected (was public), `GAlreadyHovered` is a protected `std::list<CHoverable*>` (had three other names or types). `SThingNullName` and `DEFAULT_CAMERA_MODE_DEF` have internal linkage in retail, so each file has its own symbol for them.

**Shared header.** `CTexture.h` gets one new switch, `FABLE_RETAIL_CTEXTURE_BLANKTEXTURE`, that declares the private static `BlankTexture`. Without the switch nothing changes.

**Local classes replaced.** 0x0053D970 uses `engine/NUISystem_CMenuEntry.h` and `engine/NUISystem_CUIDef.h` now, 0x012289B0 uses `engine/CArray.h`; their own class models are gone. 0x0121A110 has the empty class `CDirtyDiscError`: no shared header has it, and the row had a made-up empty class in its place.

**Sound library.** The exit destructors 0x0122ADD0 0x0122ADE0 0x0122ADF0 0x0122AE30 take the landed names of their initializers (`g_soundLock`, `g_lock_0143bb14`, `g_DefaultAllocator`, `g_OpenAL`). No PDB covers this library; the kit does not judge these names. The rows of the sound lane that use other names for 0x0143BB14 are in the table above.

**Tracker moves.** An exit destructor that gets the table name `_$E2` goes to "standin", as the 55 rows of C_ATEXIT_1 and the 7 of E4_CALLS_2 did. `_$E2` is the compiler's own name; there is no better one, and each row has one name now instead of two.

**Copies that the objects did not have at HEAD** (each object compared with its HEAD object). They are functions of the shared classes and of the STLport containers that the rows use now, all pick-any. Those with a home in Fable.exe (0x004133A0 0x00414DE0 0x0041CCE4 0x00429A45 0x004B8D30 0x0055C300 0x005DFAA0 0x005E0110 0x005E2460 0x005E2980 0x005E3040 0x005E30C0 0x00695D90 0x00696B30 0x00696D60 0x00696EB0 0x006FAD10 0x007AE190) were compared with it byte by byte, all equal (pk_all: 105 equal, 0 differing copies gained). The others have no home: accessors, constructors of empty containers, helper templates.

**Link.** 10 data symbols are defined in two objects of the kit. Each time it is one thin row and the row that it includes (OPTION_S.tsv), so the gate takes them as one.

**Undefined name.** The object of 0x0121ED80 has the weak name `??_ECAnimFilterNoGroup` now. It is the compiler's alias for the `??_G` in the same object; the included row 0x01229A10 has it at HEAD.

**Other tracker moves.** The strings `TITLE_NAME`, `WEAPONS_SUBTITLE`, `CLOTHES_SUBTITLE`, `ITEMS_SUBTITLE`, `UNKNOWN_THREAT_OPINION_SOURCE` and `SThingNullName` go to "agree_unverified": both PDBs have the initializers of these names, the tracker does not read that for file statics. 0x013CA618 `GSystemManager` goes to "agree_descriptive", because `descriptive_names.tsv` still has a line that says no PDB has the name. Both PDBs have `dynamic initializer for 'GSystemManager'` (lib_system_manager.obj), so that line is out of date. This kit does not touch it.

**Class tables.** 0x00699BF0 and 0x008CFF60 show "BAD" in the class table check; the result is the same at HEAD.

## Left out
- 0x01229120 and 16 rows that use `CAnimationEntry::RegisteredComponentsByType` through `CAnimationEntry.h`: both PDBs have the member private, all of them bind it public. They agree with each other; the group can be put right in one kit later. The initializer 0x0121AE80 is in this kit and follows 0x01229120.
- 0x0122A9A0 and its initializer 0x01224240 (`CMemoryAllocator::Deallocator`): the PDB has the variable protected, the header declares it public. Also the object of 0x0122A9A0 has a copy of `CMemoryAllocator`'s deleting destructor that differs from 0x009A0AE0; a thin row would write that copy a second time. Both rows go together later.
- 0x01224070 (`dynamic initializer for 'CXMVPlayer::PlayerFont'`): its table name is right already; `einit_thunks.tsv` proves it by the hash of the row's text, so the text stays.
- 0x0121AE20 0x0121AE30 (CTCInventoryItem) and 0x0121A360 (`CPlayerGui::PGuiDef`) go with their groups in E4_INVSTAT_1 and E4_GUIDEF_1.
