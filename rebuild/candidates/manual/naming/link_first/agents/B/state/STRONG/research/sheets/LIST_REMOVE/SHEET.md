# LIST_REMOVE: std::list<CThingObject*>::remove (home 0091AD70)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
- Name: `CUnprovenElement_0091ad70` is CThingObject. The one call in the exe is 0091B0E7 in CAIStateGroup_HandyMan::AcquireWorkSpot 0091B010, which binds `list<CThingObject*>::remove` (read); its list is filled by GetAllThingsInRoughArea<CThingObject, list<CThingObject*>, ..> (Ego_r.pdb order, row comment). list<CThing*>::remove is another address, 00863130.
- 0091AD70: only the element name changes.
- 0091B010: it needs a visible body of remove (row comment) and so emits a second copy, today with the operands of the compare the other way round. Retail: `mov ecx,[ebx] ; cmp ecx,[eax+8]`, the value first (read). Make it equal to the home.
- Compare that copy with the home before the build: 54 bytes.

STATUS: READY TO TRY (compile both rows)
