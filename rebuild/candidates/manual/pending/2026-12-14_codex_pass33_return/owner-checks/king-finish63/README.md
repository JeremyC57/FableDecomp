# BanditKingMissionProcess at 00d109f0

Use the production and test pair here with the combined hdr/PATCHES.json. PATCHES.json in this folder is a delta against the previous mission preview. Do not apply it twice. The original production opt-in remains available to reproduce the old evidence. The new actor switch is off by default. Both switches are required for the new thread body. The assignment definition in CScriptThing.h changes only the inline hint.

## Source and names

The original method, class, parameter types and local names follow the two debug builds. See ../bandit-movie/mission for the five lexical blocks, 21 local records, source lines and original debug calls. See ../mission-scope-nav63 for the comparison of both cancellation paths. Each notifies TRetVoid before leaving the timer scope. Only normal completion invokes seh_king.Release(). The cancelling branches both destroy the timer before the scripted handle. Their distinct exit sites matter to 3077 even though both paths return.

BanditIntroActor, CreateBanditKing and the local SpeechMovie wrappers are inferred C++ scaffolding for inline decisions and cleanup order. The two new labels distinguish cancellation during the timer from cancellation immediately after it. These names make no claim about donor identifiers. No new helper is emitted under those names. The six-byte BanditKingMissionEntry is the existing anonymous reference used to keep the original inline thread. No named external strong function accompanies the mission. The registered Main reference still targets the same method. There are no catalog renames, new aliases or new address assignments for this fix.

Keep the staged corrections in respell/004aaaf0, respell/00cb7940, respell/00cdbf70 and respell/00cdbfb0. These name the actor virtual, the thread termination check and the typed cast map constructor and destructor. The baseline and updated mission reference the same destinations. CATALOG_EVIDENCE.tsv records all three PDBs for the mission itself.

## Reproduction

Compile 00d109f0.cpp with cl 13.10.3077 RTM /O2 /Oy /W3 /Og- /d2vol9 /D_USE_ANSI_CPP. The guarded optimization pragma enables global optimization after the command line has selected the compiler's volume-based inlining behavior. This emulates the observed decisions. The original build options are unknown. Use /Od /W3 for 00d109f0_test.cpp. Link the two objects with the standard lane libraries. Use the merged include directory and no private include overlays.

STRICT.tsv and STOCK.json record the exact decorated leaf, 3,890 bytes, 216 fields, 178 checked transfers, purity, and zero branch errors or warnings. FIELDS.tsv compares each operand with the former selection. All 216 names, types, addends and offsets are unchanged. Both release sites still call the counted destructor at 006e7ab0. The original 25-byte and 46-byte competing copies are gone. COPIES.tsv records all twelve equal pick-any functions and the unreferenced anonymous entry. The 53-byte counted destructor and 87-byte movie scalar deleting destructor match directly. This object no longer emits the movie complete destructor. The live links use its actual 66-byte owner at 006e7b80.

The new standalone fixture uses a concrete test actor and the existing test-only novtable switch. It leaves production functions to the production object, including the real movie counted destructor. The original empty-handle assertion moved to movie start. See ../king-links63 for the order checks, slot counts, wiring, test totals and fixture limitations. The inherited LNK4078 warning about .rdata section attributes remains. Earlier evidence under ../bandit-movie/mission/selected and the other control folders belongs to superseded builds.
