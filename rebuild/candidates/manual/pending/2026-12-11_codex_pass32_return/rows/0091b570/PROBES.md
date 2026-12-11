# CAIStateGroup_SeekPerceivedThing::Update

FableWin 02BD3740, Ego_r 0093EE90 and the Ego_d ai_state_group_seek_perceived_thing.obj procedure agree on the public virtual void Update(). The retail body covers 0091B570–0091B761 inclusive. RET is followed by fourteen CC bytes before the next function. The packet's 752-byte estimate includes other functions.

Ego_d names tc_perception, tclist, pos, area, anim_entry and action. The FableWin instructions use the non-const CThing::GetTC<const CTCPerceiveThing> at line 44. Line 52 copy-constructs the C3DVector position. Line 53 calls the four-long C2DBoxI constructor, with an eight-unit half extent in each dimension. Line 58 constructs CThingFilter_IsNot and CThingFilter_IsPerceivingThing, binds them with GFFilter_Bind2 and searches the map into the local list. Line 59 prints the list size in FableWin. Retail resumes directly with the std::for_each member notification. The action plays ALARM at index zero, constructs CSoundPair(0), faces the perceived thing, and runs to its position.

The previous 515-byte object used a reference to the creature's position and an explicit enum in its GetTC call. Correcting the types, rectangle construction and bind expression,, and varying list construction, produced 498 bytes with 164 differing bytes. Making the actual GetAllTCsInRoughArea specialization visible to VC7 allowed it to retain the sentinel across the search. This made the physical Update exact. The inline map lookup in that specialization also yields its full landed 683-byte native implementation. The awareness comparison uses the pre-existing size-optimized out-of-line body at 00643B3B. All nine copies in the stock pick-any check compare equal.

FableWin line 61 destroys the local list. Native 0091B9B0 keeps the derived STLport destructor as a five-byte jump to the separate base destructor at 0091B910. Update expands that forwarder, calling the full base destructor. The standard list and base constructors start at 0091B990 and 0091B8F0 respectively, each before its corresponding destructor. The same-TU observable differences distinguish clear, node creation, insert, push_back and the typed CThing::GetTC instantiation. Each is physically bound and has an independent test. The actual non-const STLport iterator at 0091B890 supersedes the old local CListIterator used in a heuristic library binding. The 008FCF60 source is the state-group manager accessor. See the associated respell directories, old self names in REGISTRY_REMOVE.tsv, and the complete physical operand and RTTI tables. The ALARM string and the 8.0f operand have explicit COFF payload proofs. The zero literal and the old script-hearing binder at 0089D340 were independently repaired under rows/006af7d0 and are already in the aggregate ledger.

The standalone /Od fixture includes the submitted source directly and exercises missing perception, unaware, indirect and direct paths. The linked fixture covers 1,024 combinations through the selected object, its actual search specialization, a one-cell map, repeated mapwho nodes, three components, both predicate results, source exclusion, target identity, signed fractional rectangle extents and the order of the animation/action calls. The map and party objects in the fixture use the documented retail offsets. It also links the actual 008FCF60 object. Helper fixtures exercise 64 state-group/brain/manager combinations, 110 iterator subranges and callback combinations, and 17 destructor cases covering deletion order, sentinel relinking and deallocation. All twelve submitted objects have individually verified map selection and standalone and linked run receipts.

Replay from pass32 after sourcing ../wine/env.sh and exporting FABLE_COMPILER_RUNNER=/tmp/pass32-wibo:

```sh
python trial.py 0091b570 rows/0091b570/0091b570.cpp
for address in 008fcf60 0091b860 0091b890 0091b8d0 0091b8f0 0091b910 0091b950 0091b990 0091b9b0 0091b9c0 0091b9f0
do
    python trial.py "$address" "respell/$address/$address.cpp"
    python fast_fixture.py "$address" --group respell --prove-object
done
python fast_fixture.py 0091b570 --prove-object --extra-object respell/008fcf60/008fcf60.obj
python rows/0091b570/verify_perception.py
```
