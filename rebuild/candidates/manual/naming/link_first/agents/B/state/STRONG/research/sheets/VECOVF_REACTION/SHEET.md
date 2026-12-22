# VECOVF_REACTION: vector<pair<EReactionSpeechType,long>> growth (home 00680E60, right at HEAD)
Nothing was compiled. 2 rows edited.
- 00680A40 CSimVoice::Add: `EReactionSpeechType` is a `long` typedef there, so the pair is <long,long> and the row's own name says J. With engine/EReactionSpeechType.h and engine/CSimVoice.h the callee and the self both come right. New self: rows.tsv.
- 006811C0 CVectorMap<EReactionSpeechType,long>::Insert: right name, own growth body that differs. One-line instantiation on engine/CVectorMap.h (landed form 009B7A50).
- 00680F70 (_M_fill_insert): right, no edit.
## Recipe
As in sheet VECOVF_POD, steps 1 to 4 (remove the local vector, growth stub and tag; shared header; `_OVERFLOW_OUTOFLINE`, or `_OVERFLOW_DECL_ONLY` if the bytes hold, which needs no compare). The per-row form is in rows.tsv.

STATUS: READY TO TRY (compile 00680A40 and 006811C0; copies against 00680E60)
