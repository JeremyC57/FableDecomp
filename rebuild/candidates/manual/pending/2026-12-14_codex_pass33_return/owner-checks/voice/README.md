# OpenAL voice group

Include 00c72d00 and 00c733d0, plus the four replacements at 00c72a40,
00c4d740, 00c72e00 and 00c72af0. No new production header is needed.
The results use private staging. Keep EDIT_SCOPE.tsv, CATALOG.tsv,
REGISTRY_REMOVE.tsv and each replacement's BINDINGS.tsv together.

## Why these names

* Both CODAApi.lib and CODAApiDbg.lib from GameCODA 2.10 provide the
  exact protected SetBuffer member taking CSalBuffer by reference,
  CalcParams taking a const CCoda2DSource pointer and unsigned int,
  and g_OpenAL with class CSalOpenAL. The public SetBuffer overload
  takes a const CCodaSource pointer. The field at 00c72d00 +af targets
  the protected overload. The 00c72e00 +1c4 call selects the 2D method.
* Preserve the existing pitch owners. The two pitch calls in 00c72e00
  and one at 00c72af0 take SPitchProperties. The old float pointer
  was an address of its first field. The tracker stores a single witness
  for the two SetPitchProperties fields. Each object was checked.
* The independent 00c71870 record already spells g_OpenAL that way.
  The 00c4d740 resolver retains its name. Its old strong object must
  retire in favor of the identical inline copy in the submission.
  The historical global alias at 00c57460 and resolver alias at
  00c55980 remain outside this unit. Neither is a new edge and the
  canonical resolver owner did not change name. Do not replace a
  loader signature merely because it also takes a bool. The retail
  00c565f0 returns bool and the SDK LoadDLL symbol returns void.

## Evidence

BEFORE_LEAVES.tsv records the seven earlier label warnings after owner
and caller changes. CATALOG.tsv records each individual label decision.
Only names changed in the private comparison, with retail extents and
bytes held fixed. Both SDK archives supplied the exact symbols before
the comparison. LEAVES.tsv then passed all six strict leaf and identity
checks. The checker reported no conflicts, no extra strong definitions,
no differing registered copy and no reachable copy of unknown address.
The inspected objects emit no tables. The nine checks in the public
SetBuffer DISPATCH.tsv cover slots 2, 3 and 19 across three retail tables.
The 14 overlapping test functions for the two assignments are selectable.

PHYSICAL.tsv and FIELDS.tsv cover eight links, 28 selected production
bodies and 458 fields. The 358 catalog fields resolve to their expected
providers. All 84 string and 16 float fields match their contents.
The checks include a startup run in both orders with the real initializer,
dispatcher, 2D method and resolver. Each passes 6,144 cases, half on
startup. The resolver is selected from a different object in each order.
Device callbacks, pitch and gain services are fixtures. The test GUID
is a sentinel for address identity. No audio device is required.

For the two extra initializer checks compile 00c72af0_test.cpp with
FABLE_TEST_WITH_OPENAL_RESOLVER and link with 00c72af0 and 00c4d740,
in both orders. The ordinary test needs no extra define or object.
All three pass 8,192 cases including 4,096 lazy lookups.
For the startup replay compile chain/chain.cpp with /Od /W3 and
/D_USE_ANSI_CPP. Link 00c3c830, 00c3c370, 00c4d740, 00c72af0, 00c72e00
and 00c733d0 forward and reversed, followed by the test. LNK4078
for the existing .rdata sections remains. The result is local to this
group and requires all four replacements.
