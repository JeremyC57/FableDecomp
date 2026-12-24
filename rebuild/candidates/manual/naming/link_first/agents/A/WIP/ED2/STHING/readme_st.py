import os,sys,re
sys.path.insert(0,os.environ['KEEP']); import readme_lib as RL
K=sys.argv[1]; N=RL.nums(K); D=N['D']; X={l.split('\t')[0]:l.split('\t') for l in open(os.environ['L']+'/cure/ST2.tsv')}; R=N['rows']
gp=[a for a in R if a in X and '004aaa60 bytes' in X[a][4]]; al=[a for a in R if a in X and '004ab130 bytes' in X[a][4]]; f=lambda q:' '.join('0x'+a.upper() for a in q)
rest=[a for a in open(os.environ['L']+'/cure/st.lst').read().split() if a not in R]
t='''# %s: one text for CScriptThing::GetPThing and IsAlive

Account A kit (editor ED2). %d rows, 1 header with two add-only opt-ins; no name, flag or test changes. Built with `respell_batch.py prep / build --model --headers` at %s; every check below ran on that commit. Research list RS4 (used copies that differ from Fable.exe), means "text" of the cure table.

## 1. What changes, and why

**Problem.** The script rows define `CScriptThing::GetPThing` or `CScriptThing::IsAlive` inline themselves, in spellings of their own. The object keeps a pick-any copy of it, and the bytes differ from the landed home. The linker may keep any of these copies.

**Edit, header.** `engine/CScriptThing.h` gets two switches, off by default, one per member:
- `FABLE_RETAIL_CSCRIPTTHING_INLINE_GETPTHING`: the text of the landed home 0x004AAA60, moved here from its row.
- `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE`: gives the 28 bytes of the home 0x004AB130.

The header already has three blocks with a body of IsAlive. None fits alone: `FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30` also defines the destructor, `FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31` and `FABLE_RETAIL_SPEECH_THING_FUNCTIONS_PASS31` more members. Their text, `!PImp.IsNull() && PImp->IsAlive()`, also leaves new copies of `CCountedPointer<CScriptThing>::IsNull` and `operator->` in 31 of the 41 IsAlive rows tried. `const CScriptThing* imp = PImp.Data; return imp != 0 && imp->IsAlive();` gives the same bytes without them. The three blocks and their rows stay as they are.

**Edit, rows.** The row's own body goes, the switch stands before the include of the header.
- GetPThing, home row: 0x004AAA60 takes its text from the header; bytes as at HEAD.
- GetPThing, %d rows: %s
- IsAlive, %d rows: %s

In every row the own function, the class tables and all other functions of the object have the bytes and relocation names of HEAD. Only the one copy changes, and it equals Fable.exe at its home now.

## 2. Copies in the kit's objects

Right copies %s -> %s, wrong copies %s -> %s.

%s

## 3. Checks

%s
## 4. Not done, not checked

- The full gate and the whole link were not run by the editor.
- %d more free rows with these two texts follow in the next kit: %s
- 17 rows of account C have the same cure (cure table, means "text").

## Landing
- Queue subject: `land: one shared text for CScriptThing::GetPThing and IsAlive in %d rows (%s)`
- Body: `Name-risk work, research list RS4. %d script rows wrote CScriptThing::GetPThing (home 0x004AAA60) or IsAlive (home 0x004AB130) inline in spellings of their own, so their objects held pick-any copies with bytes that Fable.exe does not have. Both bodies stand behind one switch each in engine/CScriptThing.h now, and the copies equal their homes. No own function changes its bytes. Built at %s.`
'''%(K,len(R),N['commit'],len(gp),f(gp),len(al),f(al),*N['right'],*N['wrong'],N['copies'],N['checks'],len(rest),f(rest),len(R),K,len(R)-1,N['commit'])
open(D+'/README.md','w').write(t); print(len(gp),len(al),len(rest),len(t))
