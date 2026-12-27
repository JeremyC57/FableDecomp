## The tests

84 tests change. "HEAD" says what the test was before:

- **A**, 24 rows: it had no check; it created an object at most and printed the pass text.
- **B**, 54 rows: it held a copy of the function on classes of its own and checked that copy, not the row.
- **C**, 6 rows: it ran the code of the row already.

A new test includes the row's file and calls the row's function; the functions that one calls are recorders in the test. What the old test asked of the function is asked again, now of the row itself. The pass text is the one in the catalog.

| Row | HEAD | What the test checks now |
|---|---|---|
| 0x00C08B80 | C | as before; only a small class PKCDeferredBank is added, which the shared header no longer gives to this test |
| 0x00C147B0 | A | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C147D0 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C15150 | A | PKCTRList<CSoundAtmosChannel>: the destructor leaves another class table behind and touches nothing else |
| 0x00C15160 | A | PKCTRList<CSoundAtmos>: the destructor leaves another class table behind and touches nothing else |
| 0x00C15170 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C151A0 | A | PKCTRList<CSoundAtmosChannel>::MorphToArray makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151B0 | A | PKCTRList<CSoundAtmosChannel>::MorphToTree makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151C0 | A | PKCTRList<CSoundAtmosChannel>::Find makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151E0 | A | PKCTRList<CSoundAtmosChannel>::Remove makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15200 | A | PKCTRList<CSoundAtmosChannel>::Add makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15220 | B | PKCTRList<CSoundAtmosChannel>::GetFirst makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15230 | B | PKCTRList<CSoundAtmosChannel>::GetLast makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15240 | B | PKCTRList<CSoundAtmosChannel>::GetItemByIndex makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15250 | B | PKCTRList<CSoundAtmosChannel>::Reserve makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15260 | B | PKCTRList<CSoundAtmosChannel>::GetCount makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15270 | A | PKCTRList<CSoundAtmosChannel>: through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C15290 | B | PKCTRList<CSoundAtmos>: the constructor keeps the container it is given at +4 and calls nothing on it |
| 0x00C152B0 | C | PKCTRList<CSoundAtmos>::MorphToArray makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152C0 | C | PKCTRList<CSoundAtmos>::MorphToTree makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152D0 | C | PKCTRList<CSoundAtmos>::Find makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152F0 | C | PKCTRList<CSoundAtmos>::Remove makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15310 | C | PKCTRList<CSoundAtmos>::Add makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15330 | B | PKCTRList<CSoundAtmos>::GetFirst makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15340 | B | PKCTRList<CSoundAtmos>::GetLast makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15350 | B | PKCTRList<CSoundAtmos>::GetItemByIndex makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15360 | B | PKCTRList<CSoundAtmos>::Reserve makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15370 | B | PKCTRList<CSoundAtmos>::GetCount makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15380 | B | PKCTRList<CSoundAtmos>: through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C153A0 | B | PKCTRList<CSoundAtmosChannel>: ForEach sends an adapter through the container, and the caller's visitor gets the item itself |
| 0x00C153F0 | B | PKCTRList<CSoundAtmosChannel>: the adapter's destructor leaves the table of its base behind and touches nothing else |
| 0x00C15400 | B | PKCTRList<CSoundAtmosChannel>: the adapter hands the visitor the item, not the container's entry |
| 0x00C15420 | B | PKCTRList<CSoundAtmosChannel>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted |
| 0x00C15440 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C15450 | B | PKCTRList<CSoundAtmos>: ForEach sends an adapter through the container, and the caller's visitor gets the item itself |
| 0x00C154A0 | B | PKCTRList<CSoundAtmos>: the adapter's destructor leaves the table of its base behind and touches nothing else |
| 0x00C154B0 | B | PKCTRList<CSoundAtmos>: the adapter hands the visitor the item, not the container's entry |
| 0x00C154D0 | B | PKCTRList<CSoundAtmos>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted |
| 0x00C154F0 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C15540 | B | TransferAllFrom reserves room for both counts, moves every channel over in order and leaves the source empty |
| 0x00C155B0 | A | the container is asked with the list and the address of the key, and its answer comes back |
| 0x00C155D0 | A | two channels are equal only when they are one object, also when they play one bank |
| 0x00C155F0 | B | channels are in the order of their banks, unsigned, and those of one bank in the order of their addresses |
| 0x00C15620 | B | the key is a pointer to a bank; it matches the channels of that bank |
| 0x00C15640 | B | the key is below a channel when its bank is, as unsigned numbers |
| 0x00C15660 | A | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C156A0 | B | TransferAllFrom reserves room for both counts, moves every item over in order and leaves the source empty |
| 0x00C15710 | A | two entries are equal only when they are one object |
| 0x00C15730 | A | the order is that of the addresses, as unsigned numbers |
| 0x00C15740 | B | asking an unkeyed list for a key gives 0 after the message with file and line 39 and one debugger break; the message goes to the hook when there is one |
| 0x00C157F0 | B | asking an unkeyed list for a key gives 0 after the message with file and line 44 and one debugger break; the message goes to the hook when there is one |
| 0x00C158A0 | A | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C158E0 | B | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C15900 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C15950 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C159A0 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C159F0 | B | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C2C590 | B | SetGainFaderSend hands the fader, the state and its own two words to SetMaskBit16, under the lock |
| 0x00C2C600 | B | SetPitchFaderSend hands the fader, the state and its own two words to SetMaskBit8, under the lock |
| 0x00C2C6B0 | B | the constructor clears the four words at +4 to +0xa and nothing behind them |
| 0x00C2C6E0 | B | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C2C700 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C2C710 | A | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C2C730 | A | the mixer settings are the member at +0x38 |
| 0x00C2C750 | B | DeleteMe asks the system, under the lock, to delete this atmosphere |
| 0x00C2C7E0 | B | no bank or an unknown group gives 0 and makes nothing; a known one gives a new channel that both parts of the system hear of, under the lock |
| 0x00C2C8F0 | B | both parts of the system hear of the channel before it is destroyed and freed, all under the lock |
| 0x00C2C970 | B | the count is that of the atmosphere's own channel list, read under the lock |
| 0x00C2C9D0 | B | the channel comes from the atmosphere's own list by its index, under the lock |
| 0x00C2CA40 | B | the map system gets the atmosphere, the id, the last value and then the other four in order; its answer comes back |
| 0x00C2CAD0 | B | each call takes the next handle of the event manager and passes a copy of the position; the answer comes back |
| 0x00C2CBD0 | B | a new atmosphere knows its system, has a list without channels and mixer settings, and is in the system's list; the steps, their order and the system read last; with exceptions also the unwinding |
| 0x00C2CC60 | B | the destructor deletes every channel that is left, takes the atmosphere out of the system's list and destroys its own list |
| 0x00C2CD90 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C2CDC0 | B | TransferAllFrom reserves room for both counts, moves every channel over in order and leaves the source empty |
| 0x00C2CE30 | A | two entries are equal only when they are one object |
| 0x00C2CE50 | A | the order is that of the addresses, as unsigned numbers |
| 0x00C2CE60 | B | asking an unkeyed list for a key gives 0 after the message with file and line 39 and one debugger break; the message goes to the hook when there is one |
| 0x00C2CF10 | B | asking an unkeyed list for a key gives 0 after the message with file and line 44 and one debugger break; the message goes to the hook when there is one |
| 0x00C2CFC0 | B | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C2CFE0 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C2D030 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C2D080 | B | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C2D0A0 | B | through slot 7 the destructor runs, and the object is freed only when it is deleted |
