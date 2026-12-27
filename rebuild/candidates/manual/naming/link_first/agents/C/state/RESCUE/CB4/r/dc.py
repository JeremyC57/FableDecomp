import sys,os
src=open(os.environ['L']+'/tools/q.py').read(); exec(src[:src.index('P=pickle')]); T=''
exec(src[src.index('def secs'):src.index('import census_pairs')])
for o in sys.argv[2:]:
    for k,v in secs(o).items():
        if sys.argv[1] in k[1]: print(o[-20:],v[0].hex() if isinstance(v[0],(bytes,bytearray)) else v[0],v[1][:2])
