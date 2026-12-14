# Bowerstone guard and the two outstanding cast callers

Use respell/00d246c0 for the 896-byte guard and the six projections listed in projections/LEAVES.tsv as a group. Use the two additive selectors in the merged headers. The corresponding production and driver files under this directory and respell/00d246c0 agree. These sources supersede owner-checks/bandit-movie/guard, including the staged 46-byte scalar deleting destructor reported there. Keep its PUBLIC.tsv and CHILD_CALLS.tsv for debug evidence.

## Why change the old names

NAMES.tsv gives all 59 guard operands. Sixteen substitutions affect eight targets. The constructor 00cdbf70, destructor 00cdbfb0 and index 00cd3d2e take a real map from CCharString to CScriptGameResourceObjectScriptedThingBase. The old CCutsceneCastMap names obscured those shared functions. Use the scripted handle destructor at 007e74d0 in place of Destroy. The resource base table at 0126008c and protected CBaseObject destructor at 0099a430 are shared with the other scripts. Counted actor assignment 008ab1e0 and movie pointer destruction 006e7ab0 have matching emitted methods. The PDB public records do not supply a spelling for every template instance. Retain the type and physical method evidence.

The map changes also cover Prison (00ddd430) and Granny (00e8d2d0). REPLACEMENTS.tsv at the owner-checks root verifies the constructor at +da and the destructor at +161 and +356. In all four cast images these resolve to the actual map objects. Keep the map pair retirements in the Prison proposal. This change removes the remaining Bowerstone caller collision. Global catalog edits remain staged.

## Source inference and controls

The counted release uses the same type and lifetime pattern as the scripted handle. The precise assertion text, the local SpeechMovie scope and the original compiler tuning are inferred. EDITOR_CALLS.tsv retains the original and rebuilt debug calls. Of 63 calls, 61 agree directly. The generated SpeechMovie constructor and destructor each make exactly one call to the corresponding movie method, so all 63 agree after following those two calls. No extra wrapper function survives in the production path.

VC 7.1 RTM /O2 /Oy /W3 /Og- /d2vol9 restores global optimization within this unit. Inline depth 3 on the scoped release left a 46-byte scalar deleting destructor. At 4 it reaches the required 87 bytes and the primary still calls the 53-byte counted destructor. At 5 the primary expands the wrong cleanup and grows to 932 bytes. The selected change is confined to FABLE_RETAIL_SCOPED_MOVIE_PASS33 and the Bowerstone registration opt-in. STOCK.json and FROZEN.tsv retain the unmodified gate results for the guard and projections.

## Physical checks and test boundaries

SUMMARY.tsv covers direct, movie, cast, projected movie and projected cast in both orders. All ten builds pass 7,296 scenarios including 256 movie callbacks per build. Each has 54 checked virtual slots and six literal payloads. The 198 live methods and 952 operands across these images were checked using the linked destinations. Reverse order changes the deleting provider to the movie owner or a projected guard. Every winner is 87 bytes. The projected builds exercise OnPersist and OnPredicateFail as well as factory dispatch, Init, Main, GetParentScript and deletion.

The tests provide game services and string and actor lookups. They check actor keys and assignment, and the cast builds use real map construction and destruction. These checks do not cover normal map insertion or every external virtual service. LNK4078 is the existing mixed .rdata attribute warning. No duplicate definition was permitted.

Each of the six projected drivers also passed independently against its own production unit. See projections/INDIVIDUAL.tsv for the resulting hashes. Every one of those six extra images has 19 checked methods, 94 operands and 54 checked slots.
