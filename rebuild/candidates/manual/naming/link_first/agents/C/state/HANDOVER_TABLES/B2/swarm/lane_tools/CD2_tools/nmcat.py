# nmcat.py: the two flag lines of C_SCRIPTNAMES_1/CATALOG_EDITS.tsv into the catalog of the tree (part of the local throwaway commit, route of B)
import os,sys
L=os.environ["L"]; os.chdir(os.environ["W"])
sys.path.insert(0,os.environ['LT']+'/coordinator/kit'); import catalog_edits as CE   # compiler flag of two rows: the catalog in the tree has the new value before the build
p='rebuild/build_candidates.ps1'; b=open(p,'rb').read().decode('utf-8'); open(p,'wb').write(CE.edit(b,CE.rows(L+'/in/C_SCRIPTNAMES_1/CATALOG_EDITS.tsv')).encode('utf-8')); print('catalog edited')
