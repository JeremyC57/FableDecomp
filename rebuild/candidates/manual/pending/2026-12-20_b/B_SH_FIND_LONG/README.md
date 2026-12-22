# B_SH_FIND_LONG: 21 rows, std::find and five small groups on the shared STLport templates

Account B link-first kit (B6), strong copies, wave 2. Built at 1f54502604. Gated at 97db021280. One header edit, an opt-in that is off by default.

**Problem.** Seven rows call `std::__find<long*, long>` (0x0050E540) through a private copy of it or under a stand-in name. The other rows hold strong or differing copies of landed homes, or bind them under stand-in names.

**Fix.**
- **find over long.** 0x004FEEC0, 0x00605570, 0x006BC160, 0x007FEC30, 0x007FEFE0, 0x007FF190 and 0x008285D0 use the shared body in stlport/fable_algorithm.h. 0x007FEFE0 moves to engine/CTCNamedUserActionPoints.h. 0x007FF190's copy of
  vector<long>::push_back (0x00485FF3) differed at HEAD and is equal now.
- **Perceivers.** 0x0064639C and 0x0064A2DB use engine/NPlayerGui_CDrawPerceivers.h and the shared list. 0x00655CDC, landed as a range constructor, is `std::find` over that list. 0x0064A2DB's copy of it differed at HEAD (53 bytes against 40) and is
  equal now.
- **Region graph.** 0x00828360, 0x00828590 and 0x008286A0 use engine/CVectorMap.h and bind LowerBound (0x00827B60, 0x00827B00) by its PDB name. 0x00828360 takes the shared STLport list and vector as well.
- **Script things.** 0x008AC140 is the shared `__uninitialized_copy`. 0x008ACD30 and 0x008AD5F0 pass T* as STLport does, so they bind it by its name, and their copies equal it.
- **Bribes.** 0x007B42D0 becomes an Option S thin row of 0x007B5370, whose file held a second strong body of it. 0x007B5470 is the shared CPersistContext::TransferVector.
- **Hidden duplicates.** 0x0091C9C0 moves to engine/CThingSearchTools.h, and its strong copy of 0x0049C370 becomes the shared pick-any body. 0x007C99F0 only declares 0x004E8C1A now and holds 0x007CA250 inline.

**Option S units (OPTION_S.tsv).** No unwind funclet belongs to any of these rows. No landed file includes them.
- Both PDBs put GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe> (0x007B5370) in tc_guard.obj, and FableWin.pdb puts TransferBinaryIn (0x007B42D0) there too.
- 0x007B5370 (owner), 0x007B42D0 (thin). Nothing is added to the owner: its file at HEAD already defines both functions. By the bytes: retail's frame is 8 bytes, because the persist-traits object shares the count's stack slot. VC7.1 does that only when it sees that 0x007B42D0 never touches `this`; with the body only declared the frame is 12 bytes and the row differs.

**Names.**
- CDrawPerceivers::RemovePerceivingThing, CPersistTraits<CCrimeWaitingForBribe>::TransferBinaryIn, GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe> and CPersistContext::TransferVector<CCrimeWaitingForBribe>: Ego_r.pdb and FableWin.pdb.
- The others are STLport 4.6 template instances. The element types come from the rows that call them.

**Home changes.** Strong to pick-any, bytes unchanged: 0x008AC140, an instance of an STLport template. The other homes of the kit keep their kind.
Every landed row that defines its name was compiled and compared with it (`logs/DEFINERS.tsv`): 0x008ACD30, 0x008AD5F0 and, outside the kit, 0x00ED3370. All are identical. So are the kit's other copies of names it introduces.

**Header opt-in (new).** stlport/fable_algorithm.h FABLE_RETAIL_STLP_REMOVE: STLport's inline `remove` and `remove_copy`, used by 0x006BC160 and 0x008285D0, which each had a private copy.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None is booked. 0x008ACD30 holds a copy of CScriptThing's deleting destructor 0x004AB170 (it comes with the implicit copy constructor); it equals the home, through the landed opt-in FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR and
a small helper in an anonymous namespace that is never called and is marked in the source as scaffolding, not retail.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x007CA090 0x00827E40.

**Left.**
- 0x0040E170 has the self `__find<long*, long>` as well. Its callers bind another instance. Account A holds it.
- 0x008AC180 (`__uninitialized_fill_n` over CScriptThing) is held by account A. Its callers already use the right name.
- These called rows keep a wrong self; the kit binds the right name by a table line: 0x007B3B80.
- 0x0064A2DB keeps its differing copy of 0x0056C860, 0x00605570 those of 0x00429C53 and 0x0042B312, and 0x008AC140 and 0x008AD5F0 one of 0x004AB170.
- The bribe deque rows 0x007B3760, 0x007B5400, 0x007B5530 and 0x007B5560 are not in the kit. 0x007B4F70 and 0x007B5270 share their stand-in name of the deque, so the rows go together, on stlport/fable_deque.h.

**Moves.** EXPECTED_MOVES.tsv (11).

## Landing
- Queue subject: `land: 21 rows take std::find and their list, vector and map helpers from the shared headers, 11 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_FIND_LONG): private copies of std::__find<long*, long> go, the perceiver list, region graph, script thing and bribe helpers take their PDB or STLport names, and two strong duplicates of vector growth leave their callers. Leaves unchanged; one new header opt-in, off by default. Built at 1f54502604.`
