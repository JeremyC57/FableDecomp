from lib import *
r=cc(src(sys.argv[1]),L+'/v12/cx/%s.obj'%sys.argv[1],flags(sys.argv[1]))
print(r[0]); print('\n'.join(re.sub(r'^Z:.*\\','',l) for l in r[1].split('\n') if 'error' in l)[:4000])
