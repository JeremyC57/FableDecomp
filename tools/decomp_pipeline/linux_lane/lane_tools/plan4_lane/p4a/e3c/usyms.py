# usyms.py OBJ : undefined (external) symbols an object references
import sys
LT='tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
secs,s=coff(sys.argv[1]); print('\n'.join(sorted(set(v['name'] for v in s.values() if v['sec']==0 and not v['name'].startswith('.')))))
