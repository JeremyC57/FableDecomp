import subprocess,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
t=open(L+'bak/k2.draft.md').read()
def R(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
R('67 landed rows','70 landed rows'); R('**Rows (67)**','**Rows (70)**'); R('All 67 rows','All 70 rows'); R('land: 67 rows','land: 70 rows')
R('1. **Ten rows go','1. **Fourteen rows go')
R('| 0x006D4B40 | engine/CMemoryDataInputStream.h |\n','| 0x006D4B40 | engine/CMemoryDataInputStream.h |\n| 0x006D75C0, 0x006D7640, 0x006D7F20, 0x006D80E0 | stlport/fable_map.h (item 6) |\n')
R('protected as in Ego_d.pdb.\n','''protected as in Ego_d.pdb.

6. **Two functions of an anonymous namespace get the full type of their map.** 0x006D75C0 `GetSoundCriteriaStringFromMap` and 0x006D7640 `PlayCombatMultiplierSound` had a `map` without `less` and `allocator`, so their names differed from both PDBs:
- `?GetSoundCriteriaStringFromMap@?A0x95990025@@YI_NABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@JAAVCCharString@@@Z` (Ego_r.pdb 0x00588880, FableWin.pdb 0x01EED940)
- `?PlayCombatMultiplierSound@?A0x95990025@@YIXAAVCThing@@ABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@J@Z` (Ego_r.pdb 0x00589100, FableWin.pdb 0x01EEDA70)

   The number after `?A0x` belongs to the source file, so it is another one here. 0x006D7F20 and 0x006D80E0 called 0x006D7640 as a global function with a class `CComboMultiplierSounds`; now they declare it inside `namespace { }`, with the map. The compiler makes such a name for each file, so a link cannot bind the calls between these rows; that is so in every landed row of that kind.
''')
R('**Own functions.**','''**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. These differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `allocator<T>::allocate(n, const void*)` 0x00578BDE and 0x005C0436; `vector<T>::erase` with plain pointers 0x006249E0 and 0x0059310D; `list<T>::push_back(const T&)` 0x00655EB4; `list<T>::erase` with STLport's iterator 0x00655EEA and 0x006C2BA0.

**Own functions.**''')
R('**Tests.**','''**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. The pre-check showed lines where the prediction was wrong; each was corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Tests.**''')
R('It did not bind them at HEAD either.','It did not bind them at HEAD either. It is a row of C_R3HDR_0. 0x00640050 `CDisplayViewManager::SetView` calls 0x006400B0 under a name of its own; engine/CDisplayViewManager.h does not declare `SetView`, and four callers follow with it, so it goes to a later header kit.')
R('Ten rows move to shared headers','Fourteen rows move to shared headers')
rt=subprocess.run(['python3',L+'tools/mkrt.py','C_R3PLAIN_2'],capture_output=True,text=True).stdout
new={l[4:12]:l for l in rt.splitlines() if l.startswith('| 0x')}
old={l[4:12]:l for l in t[t.index('**Rows (70)**'):].splitlines() if re.match(r'\| 0x[0-9A-F]{8} \| [`(]',l)}
assert len(new)==70,len(new)
W={'006D75C0','006D7640','006D7F20','006D80E0'}
diff=[r for r in new if r not in W and r in old and new[r]!=old[r]]; print('rows whose line differs from the hand draft',diff)
i=t.index('| Row | Name at HEAD'); j=t.index('\n\n',i)
t=t[:i]+'| Row | Name at HEAD | Name now | Source |\n|---|---|---|---|\n'+'\n'.join(new[r] if r in W or r not in old else old[r] for r in new)+t[j:]
open(L+'r/k2.draft.md','w').write(t)
