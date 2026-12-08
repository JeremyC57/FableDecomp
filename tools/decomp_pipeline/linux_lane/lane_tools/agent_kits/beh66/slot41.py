# slot41.py <slot> <Class>...: retail vftable (RTTI) slot <slot> address per class
import sys,os,struct
src=open(os.environ['S']+'/w23/tools/vtgate2.py').read().split('bound={}')[0]
sys.argv=[sys.argv[0]]+sys.argv[1:]; args=sys.argv[1:]
exec(src)
slot=int(args[0])
for c in args[1:]:
    v=retail_vft(c+"@@")
    if not v: print(c,'NO VFT'); continue

    print(c,[hex(x) for x in v] if isinstance(v,list) else v)
    v=v[0] if isinstance(v,list) else v
    print(c,hex(v),'slot',slot,hex(struct.unpack('<I',rd(v+4*slot,4))[0]))
