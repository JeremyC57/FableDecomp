# WH4A-CSTRING notes (2026-12-01)
- One unit, `UNITS/CS1` (README.md there has every gate): engine/CString.h opt-in FABLE_RETAIL_CSTRING_MAKELOWER + rows 0x00C0C930 / 0x00C0C950. RESULTS ACCEPT x2.
- Probes used: 1. No ruling needed.
- `work/rsroot` (sandbox catalog copy) was relabelled for the two rows AFTER every gate; do not regrade HEAD from it (run tools/setup489.sh on a fresh work dir).
- Tools: `tools/` is ANIMFILTER's set re-pointed at this folder; mine are job1.sh, job2.sh, job3.sh. gates2.sh / job_gates.sh / census569.sh / trkdry*.sh were not used.
- work/ keeps one tracker dump (work/trk/dry, about 100 MB) and the sandbox; compile dirs are cleaned. UNITS/CEN holds only the sample rows.txt.
- The includer sample run dir is work/CEN (moved out of UNITS/ so UNITS/ holds only CS1).
- No sleep, no git, no rm; nothing written outside this folder (locks aside).
