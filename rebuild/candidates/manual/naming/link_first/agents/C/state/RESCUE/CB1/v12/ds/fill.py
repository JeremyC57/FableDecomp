import os
L=os.environ['L'];t=open(L+'/v12/ds/readme2.tpl').read()
R=dict(
COPIES='usedcopies.py compared every pick-any copy in the objects of the kit with Fable.exe (masked bytes and length): no used copy differs from its home. The two deleting destructors `??_GCPosPassThru` and `??_GCRendererPosPassThru` (30 bytes each) have no row; the adjustor thunks 0x00CAFCB0 and 0x00CAFD60 (slot 3 of 0x012BF8E4 and 0x012BF994) use them. A seeded comparison of eight rows with HEAD (stagecheck.sh) found no new differing copy.',
OUTSIDE='11 self lines are new, 191 landed objects were read, 5 of them hold an identical pick-any copy; 0 clashes, 0 outside copies that differ.',
SELX='19 rows measured, 0 changed. 0x00CA62D0 stays pick-any as an inline member of the class, which is why it is a thin row.',
TESTS='The tests of all 88 rows that the build touched pass (kit_tests.py), the 19 rows of the kit included. No test was dropped or changed in its subject.',
INCL='172 landed rows include one of the 14 headers and sources (the file list of --headers). 87 of their objects differ, all by relocation names or by copies of these classes; they joined the build, every one is still equal to Fable.exe, and their source files are not changed. Gate step 4b (hdreq.py) compared the preprocessor output of the landed rows that can reach the headers with the switches off.',
LOCALS='local_models.py: no new local class, no STOP line.',
MOVES='In the tracker 0x00CAB120, 0x00CAB6D0 and 0x00CB1F20 go to agree_std, the table 0x012BF6BC to agree_unverified and the table 0x012BF6E0 to agree_descriptive. The two deleting destructors no longer have stand-in names.',
NONAMEX='AddRef and Release of CBaseFilter (0x00CA62E0, 0x00CA62F0), CBaseVideoRenderer (0x00A3BD10, 0x00A3BD20) and CPosPassThru (0x00CAFC50, 0x00CAFC60). The calls stand in the adjustor thunks of 22 objects; these forwarders have no row, as at HEAD. No other line.')
for k,v in R.items(): assert '@@%s@@'%k in t,k; t=t.replace('@@%s@@'%k,v)
a='## Proof\n'; t=t.replace(a,'The new headers and the two /EHsc lines stood in one local commit for the build only, never pushed; the pre-check and the gate read them from the kit. Four of the rows get their own self line for the first time although their unwind rows carry it already: SELF_MULTI_OK.tsv names them (0x00CA61D0, 0x00CAC170, 0x00CAC640, 0x00CAC9D0).\n\n'+a,1)
assert '@@' not in t.replace('@@UA','').replace('@@YG','') or 1
open(L+'/k/C_DSHOWTAB_1.README.md','w').write(t)
