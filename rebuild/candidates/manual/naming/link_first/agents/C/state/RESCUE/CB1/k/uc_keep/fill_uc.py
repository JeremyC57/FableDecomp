# fill_uc.py: the texts of C_COMPDELETE_1's README that no tool fills; the numbers are those of the build of 2026-12-28 10:33 (head 515dbdbbd7) and are read again after the next build
import os
L=os.environ['L']; p=L+'/k/C_COMPDELETE_1.README.md'; t=open(p).read()
A={'@@HDR@@':'The preprocessed text of the 18,060 landed rows that can reach one of the two headers (18,057 of them outside the kit) was compared before and after (hdreq.py, the comparison of gate step 4b): 0 differ.',
'@@OUTSIDE@@':"5 clashes, all with 0x005FB7E0's copy of GetDef<CUIMiscThingsDef>: four landed rows define it strongly and 0x00605570 writes a pick-any copy that differs (see on top). The gate stops on them until C_GETSUBDEF_3 has landed. One more differing copy of that name, in 0x005FF190, stands in the list as it is at HEAD; nothing refers to it. 159 landed objects outside the kit hold a copy of a name that the kit gives, each identical to the home.",
'@@CALLS@@':'386 references read, 0 to a wrong address or value.','@@ROWDATA@@':'19 rows read, 49 constants, strings and tables compared, 0 differ.','@@SIG@@':'0 names with another signature than in the PDBs.'}
for a,b in A.items():
    assert t.count(a)==1,a; t=t.replace(a,b)
open(p,'w').write(t); print('open markers','@@' in t.replace('@@Q','').replace('@@A','') and [l[:80] for l in t.split('\n') if '@@' in l])
