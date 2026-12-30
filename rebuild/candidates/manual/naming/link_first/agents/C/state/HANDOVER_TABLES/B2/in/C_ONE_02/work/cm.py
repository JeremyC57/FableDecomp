import sys
sys.path.insert(0,'.')
from prove import *
def src(a): return 'rebuild/src/compiled/'+ent[a]['Source']
for a in sys.argv[1:]:
    t=text('w/C_ONE_02/'+src(a)).replace('\r','')
    print('##',a); print('\n'.join(l[:330] for l in t.split('\n') if re.search(r'//',l)))
