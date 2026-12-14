# Mission compiler comparisons

Use ../king-finish63 for the selected row. BUILDS.tsv compares isolated 3077 objects against the earlier exact primary, including the field identity, type and addend at every expected offset. The last comparison column before the five helper lengths ignores field offsets to separate wrong destinations from layout changes. A dash means the object emits no copy. Earlier controls are evidence of the failure modes only.

## Why the original approach fell short

INLINE.tsv records decisions observed with read-only debugger breakpoints while running the unmodified compiler. Base is the earlier declaration-only source. Plain adds the counted destructor definition, wrap moves the movie into a one-member scope, nest also limits nested expansion to depth three, and split constrains the implicit destructor separately. The weight tuple contains adjusted cost, small-call cutoff and initial cost. The score tuple contains weighted cost, threshold and estimated frequency in units of 100,000,000. A missing decision means that this particular heuristic did not report a result. The final object is authoritative.

In base the movie destructor cost 19 at a cutoff of 20. With the complete counted release visible in plain, it scored 85 against 74 at the first site. The nested form instead called ReleaseData at +44c and +d4b. The two function names have different retail targets, even though the release and destructor bodies both have length 53. No reassignment is justified.

## What changed under the volume budget

The ordinary inline actor assignment consumes enough budget in the isolated spawn expression to leave both actor temporary destructors as calls. The local control emitted an unnecessary function. A typed template helper resolved this in extspawn2. The trial had all 216 names in order but a 168-byte frame. Its catalog-only check found twelve equal helpers. Do not use that check to accept the row. The full checker's leaf-derived destinations were invalid at shifted offsets, as recorded in the corresponding copies tables.

The first movie and the two introductory scripted handles need a common lifetime boundary. Restoring that boundary in same0_0 reduced the frame to 164 bytes but expanded both scripted handle destructors. Haex2 restored the destructor calls using typed one-member owners. The existing script resource constructor expansion opt-in then restored the calls to CBaseObject and left fh0 with just 32 incorrect stack displacements. Keeping separate cancellation paths during and after the timer removed those differences in fh4. Merged is the cleaned source with the merged headers, all 13 return notifications and no additional script symbol. Only the merged result is selected.
