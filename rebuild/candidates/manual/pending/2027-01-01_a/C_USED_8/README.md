# C_USED_8: eighteen UI rows give up their own empty end of the action list

18 rows change their source by one added line each, all proven by the builder on 118aa7868d. Their own functions were equal before and still are, and nothing that a row runs changes. No header and no test changes.

## The fault

Each of the 18 functions makes a `std::list<CCountedPointer<NUISystem::CAction> >` on first use and appends an action. Their local `_List_base` had no destructor, so the compiler made one of its own. It came into each object under the name of 0x005357E0 and was a single `ret`.

- Fable.exe's 0x005357E0 clears the list, which gives every action back, and frees the sentinel.
- Nothing in the 18 objects calls the copy. But it is a pick-any copy: a plain link that meets one of these objects before row 0x005357E0 takes the empty one for the whole program. By address, 0x00532D00 stands before it.

Now `~_List_base();` is only declared, in the local class. The copy is gone from all 18 objects, so whatever the order of the link is, 0x005357E0 is the only one that they leave.

Rows: 0x00532D00, 0x0053E180, 0x0053E210, 0x0053E2A0, 0x0053E330, 0x0053E3C0, 0x0053E450, 0x00558F40, 0x00559400, 0x00559490, 0x005598F0, 0x00559980, 0x0055AA80, 0x0055AB10, 0x0055B520, 0x0055B5B0, 0x0055B640, 0x0055B6D0

## What was checked

- Every function of the 18 objects against the objects of the head (logs/copies.txt). In each object exactly one function changed: `~_List_base<CCountedPointer<CAction> >` 0x005357E0 is gone. No open symbol is new: nothing in the rows needs the destructor.
- One more copy in each object differs in form from its home and is called by nothing there, as at the head: `list<CCountedPointer<CAction> >::push_back`. I read the one of 0x00532D00 line by line against 0x00535710: the same steps in the same order; only the place where one register is saved differs. The 17 others show the same difference in the number and place of the bytes.
- Who else has a copy of 0x005357E0: I searched the objects of all 52,441 landed rows, compiled again where a source had changed since the last full set. Besides the home, 27 other rows have one. 25 are equal; the two in 0x0053848F and 0x005384DD do the same and only clean the stack in another way.
- **No new test**, as agreed for copies that nothing calls: there is no function left that a test could call. The 18 tests are unchanged and pass. They run a model, not the row's object, so they would not show this fault.

## Checks

```
build: 18 rows proven, 0 renames, 18 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 18 row objects, 54 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_8: 18 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_USED_8: 54 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 18 / 18 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_8 18 rows, 0 not PASS
PKGATE C_USED_8 PASS
KIT_C_USED_8_PRECHECK_PASS
```

- Stage hash 22302ac80c53db7d32dbc5933c909090039d53fc (18 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: eighteen UI rows no longer bring an empty end for the action list`
- Body: `The functions that add an action to a UI component each carried an empty copy of the list's destructor. Nothing in them called it, but a plain link could have taken it for the whole program, and no action list would have been given back. The destructor is only declared there now, so the real one at 0x005357E0 is used.`
