# vft.py <Class> [slot]: retail vftable address of Class (RTTI) and, with slot, the slot value
import sys,os,struct,importlib.util
sys.argv=[sys.argv[0]]+sys.argv[1:]
spec=importlib.util.spec_from_file_location('g',os.environ['A']+'/tools/vtgate2.py')
src=open(os.environ['A']+'/tools/vtgate2.py').read().split('bad=0\nfor o in')[0]
g={}; exec(src,g)
C=sys.argv[1]; v=g['retail_vft'](C+'@@')
print(C,' '.join('%08x'%x for x in v), *(['slot',sys.argv[2],'%08x'%struct.unpack('<I',g['rd'](v[0]+4*int(sys.argv[2]),4))[0]] if len(sys.argv)>2 and v else []))
