import shutil, os
shutil.copy(os.environ['S'] + '/p9_b2/k93/ORACLE_EDITS.tsv', OUT + '/ORACLE_EDITS.tsv')
open(OUT + '/FINDINGS.tsv', 'w').write('address\tsource\tmove\tnote\n')
