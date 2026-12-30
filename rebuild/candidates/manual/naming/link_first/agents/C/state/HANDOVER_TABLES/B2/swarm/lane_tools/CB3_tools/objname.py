# objname.py OBJ PREFIX: function names in OBJ that start with PREFIX, one per line
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; import decl_check as DC
sc,sy=DC.read(sys.argv[1]); print('\n'.join(sorted(str(k[2]) for k in DC._key(sc) if str(k[2]).startswith(sys.argv[2]))))
