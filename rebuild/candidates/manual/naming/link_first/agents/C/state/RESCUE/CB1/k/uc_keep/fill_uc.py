# fill_uc.py: the texts of C_COMPDELETE_1's README that no tool fills; the numbers are those of the build of 2026-12-28 10:33 (head 515dbdbbd7) and are read again after the next build
import os
L=os.environ['L']; p=L+'/k/C_COMPDELETE_1.README.md'; t=open(p).read()
A={'@@HDR@@':'The preprocessed text of the 18,060 landed rows that can reach one of the two headers (18,057 of them outside the kit) was compared before and after (hdreq.py, the comparison of gate step 4b): 0 differ.',
'@@OUTSIDE@@':'READ AGAIN AFTER THE BUILD',
'@@CALLS@@':'386 references read, 0 to a wrong address or value.','@@ROWDATA@@':'19 rows read, 49 constants, strings and tables compared, 0 differ.','@@SIG@@':'0 names with another signature than in the PDBs.'}
for a,b in A.items():
    assert t.count(a)==1,a; t=t.replace(a,b)
open(p,'w').write(t); print('open markers','@@' in t.replace('@@Q','').replace('@@A','') and [l[:80] for l in t.split('\n') if '@@' in l])
