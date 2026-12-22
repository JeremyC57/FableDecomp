# ATEXIT_2: NSpeechGainManager statics and their atexit thunks (012294F0, 01229510, 01229530)
Nothing was compiled. 9 rows edited (3 thunks, 3 initializers, clear home 006E4B90, callers 006E3EC0 and 006E31E0) and one header.
## Names (two sources each)
| datum | name | initializer / thunk |
|---|---|---|
| 013BAB94 | `?LayerCount@NSpeechGainManager@@3V?$vector@G...` | 0121E3E0 / 012294F0 |
| 013BABA0 | `?ActiveDialogue@NSpeechGainManager@@3V?$list@VCActiveDialogueInfo@...` | 0121E3F0 / 01229510 |
| 013BABA4 | `?LayerResponseTimes@NSpeechGainManager@@3V?$vector@VCResponseTimes@...` | 0121E410 / 01229530 |
| 013BAB8C | `?LastUpdateFrame@NSpeechGainManager@@3JA` | no initializer |
- Read: Ego_d has the four exact spellings; Ego_r has the dynamic initializers LayerCount, ActiveDialogue, LayerResponseTimes in this order, the order of retail 0121E3E0, 0121E3F0, 0121E410 and of the data addresses.
- Read: retail 006E3EC0 (Initialise) resizes a vector<unsigned short>, clears the list and resizes the response table at these addresses. The thunks take `_$E2`.
- The header's present names (g_LayerSpeakerCounts, g_ActiveDialogue, g_ResponseTimes, g_LastUpdateFrame) are marked descriptive there; the PDB names replace them.
- 006E4B90: element class is NSpeechGainManager::CActiveDialogueInfo (PDB); the row has it outside the namespace, so its self differs from the call in 006E3EC0 already.
## Edits
1. engine/NSpeechGainManager.h: rename the four externs (lines 108-111) and the comment at 12-16. All users of the header must be regraded: `grep -l NSpeechGainManager.h rebuild/src`.
2. 0121E3E0 / 0121E3F0 / 0121E410: define the real static. The list needs FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO (complete element, node 0x20 = the malloc size of retail) and FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE (the thunk calls 006E4B90 out of line and must not carry a copy).
3. The thunks: Option S thin rows. 4. 006E4B90, 006E3EC0, 006E31E0: letters only.
## Decisions
- 006E37D0, 006E3440, 006E2B70 have local container models (vector<short>, list without allocator). Renaming their globals alone does not give the right spelling, so they are not in this kit; they stay unresolved as at HEAD. Port them to the header later.
- 006E4D10 / 006E4E60 (list destructor twins that call 006E4B90) are open names of their own. By the LF21 order the lower is ~_List_base, the higher ~list of the same element. Not in this kit.
- 013BAB90 (MIN_SPEECH_FRAMES) is right already.

STATUS: READY TO TRY (compile the three initializers; `_$E1` equal and `_$E2` = 17, 27, 17 bytes)
