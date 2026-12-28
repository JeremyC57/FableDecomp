import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
import sys;sys.path.insert(0,'.')
W0=add2(U,fnA,D4); open('dotxyz.cpp','w').write(W0)
sw9='GetFaceNormal(face).Dot(GetFaceNormal(face2))'; assert sw9 in W0
vs=[('sw9',W0.replace(sw9,'GetFaceNormal(face2).Dot(GetFaceNormal(face))'))]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
