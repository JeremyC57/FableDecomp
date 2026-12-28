"""cateditdry.py KIT..: gate step 1b (kit/catalog_edits.py, unchanged) on HEAD's catalog, nothing is written. Says OK or the line that would stop the build."""
import sys,importlib.util
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'
sp=importlib.util.spec_from_file_location('ce',W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/catalog_edits.py'); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
t=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig',newline='').read(); rc=0
for k in sys.argv[1:]:
    L=m.rows(S+'lanes/CB2/extra/%s'%k+'/CATALOG_EDITS.tsv')
    try: m.edit(t,L); print('CATEDIT OK',k,len(L),'lines')
    except AssertionError as e: print('CATEDIT STOP',k,e); rc=1
sys.exit(rc)
