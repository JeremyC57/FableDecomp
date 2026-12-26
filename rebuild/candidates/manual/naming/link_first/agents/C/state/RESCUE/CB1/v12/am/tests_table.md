## The tests

27 tests change. "HEAD" says what the test was before:

- **A**, 5 rows: it had no check; it created an object at most and printed the pass text.
- **B**, 22 rows: it held a copy of the function on classes of its own and checked that copy, not the row.

A new test includes the row's file and calls the row's function; the functions that one calls are recorders in the test. What the old test asked of the function is asked again, now of the row itself. The pass text is the one in the catalog.

| Row | HEAD | What the test checks now |
|---|---|---|
| 0x00C088D0 | B | the system at +0x64 is deleted through its slot 17 and the pointer cleared, under the lock; without one nothing happens |
| 0x00C147F0 | A | the settings are the member at +0x78 |
| 0x00C14800 | A | the settings are the member at +0x84 |
| 0x00C14810 | A | the settings are the member at +0x90 |
| 0x00C14820 | B | the time goes to +0xc8 of the map system, and nothing else changes |
| 0x00C14860 | B | the value goes to +0x9c of the system, under the lock, and nothing else changes |
| 0x00C14890 | B | the value goes to +0xa0 of the system, under the lock, and nothing else changes |
| 0x00C148C0 | B | the handle and the gain go to the map system, under the lock |
| 0x00C14930 | B | the flag at +0xce of the map system takes the value, and nothing else changes |
| 0x00C14970 | B | the map system is asked for the handle, under the lock, and its answer comes back |
| 0x00C149E0 | B | the map system releases the handle, under the lock |
| 0x00C14A50 | B | the map system lets go of the atmosphere first, then what plays, then the atmosphere is deleted |
| 0x00C14AD0 | B | every channel of the bank is deleted by its own atmosphere; the channels of another bank stay |
| 0x00C14B20 | B | UpdateMaps sets the flag at +4 of the map system, under the lock, and nothing else |
| 0x00C14B50 | B | MuteMaps stores a new state and marks the maps as changed; the state it already has changes nothing |
| 0x00C14BC0 | B | FreezeMaps stores a new state and marks the maps as changed; the state it already has changes nothing |
| 0x00C14C30 | A | DeleteMe goes to the sound system at +4 |
| 0x00C14C40 | B | a new atmosphere of 0x44 bytes that knows this system |
| 0x00C14CA0 | B | the count of the list at +0x10, under the lock |
| 0x00C14D00 | B | the atmosphere at that place of the list at +0x10, under the lock |
| 0x00C2A300 | B | the entry that the list at +0x68 finds for the handle gets the gain at +0x160; without an entry nothing is written |
| 0x00C38400 | A | the mixer settings are the member at +0x40 |
| 0x00C38410 | B | DeleteMe asks the atmosphere, under the lock, to delete this channel |
| 0x00C38470 | B | the destructor takes the channel out of the system's list and out of its atmosphere's, and leaves the others |
| 0x00C38570 | B | a new channel keeps its atmosphere and group, sets its gain at once and joins both lists |
| 0x00C38600 | B | SetGain gives the gain at +0xc a new target to reach within the time, under the lock |
| 0x00C38680 | B | through slot 3 the destructor runs, and the object is freed only when it is deleted |
