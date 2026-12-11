# Existing-thing CreateShot overload

The FableWin and Ego_r overload signatures are already registered for this row. The historical global read at 0137573F used g_bShotsEnabled. FableWin public GEnableShots in NGlobalConsole resolves to the address this overload and its sibling read at entry. The source now uses the shared NGlobalConsole declaration and the original CThing, CDefPointer, CDefString, CDefinitionManager, CTCWeapon and shot-component declarations.

All 297 bytes, 11 relocations and six registered selectable bodies agree. Seven CC alignment bytes follow the return. Standalone and subject-linked fixtures each passed 64 scenarios. They check the optional shooter fallback, explicit or weapon-provided index, guard exits, parameters and def lifetime.
