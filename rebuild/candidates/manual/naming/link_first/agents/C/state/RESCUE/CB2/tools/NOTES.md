# Notes on my tools
- Thin rows: a thin row includes "../src/compiled/.." of its home file. From r/KIT/e/ that is r/KIT/src/, so r/trn.sh lays the kit's own texts there first; without them the row is built from HEAD's text of the home file (C_WEATHER_1, 2026-12-28: 13 rows DIFF, 18 of 18 EQUAL with them). One-row compiles by hand (cc.py, objs.sh) need the same folder.
- hdreqd.sh is the reader check that counts for a header change; no list of readers by hand.
- go.sh runs from a copy in tmp/run; never edit a script in place while it runs. gosteps.py KIT REF compares the steps of a GO with those of a finished one.
- extra/KIT/ goes into the kit as it is: no working copies there (r/KIT/save).
- /alternatename in a test: a left name that starts with `??$` (a template function) is not taken by link 7.10, the symbol stays unresolved (2026-12-28, short name tried too). As the right name it works. Stand-in for a template member: include the shared header and write `template<> template<> void std::X<..>::f(..)` in the test.
