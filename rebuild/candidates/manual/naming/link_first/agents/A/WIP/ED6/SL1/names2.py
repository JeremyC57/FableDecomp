"""names2.py OUT : every data reference of every landed object whose function has an address (own rows and equal-named copies): address in Fable.exe -> names used for it"""
import sys; OUT=sys.argv[1]; sys.argv=['x','y']
exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0])
DA=collections.defaultdict(lambda:collections.defaultdict(set)); n=0
def skip(nm): return nm.startswith(('__except_list','__imp_','??_C@','$SG','__real@','.')) or nm in('___security_cookie','__fltused')
for a in sorted(UN):
    if not os.path.exists(UN[a]): continue
    o=Obj(UN[a]); n+=1
    for r in [q for q in [a]+THIN.get(a,[]) if not 0x1200000<=int(q,16)<0x1221000 or q==a]:          # not the funclets
        for f in [x for x in BY.get(r,()) if x in o.fn]:
            d,R,sc,v=o.code(f); h=int(r,16)
            for off,sy,t in R:
                nm,sv,ss,cl=sy
                if t!=6 or off<0 or off+4>len(d) or skip(nm): continue
                if ss>0 and o.sec[ss][0].startswith('.text'): continue
                if ah(nm) in o.fn: continue
                x=(struct.unpack('<I',rd(h+off,4))[0]-struct.unpack_from('<I',d,off)[0])&0xffffffff
                if 0x401000<=x<0x122b000: continue            # code
                DA[x][(nm,cl)].add(a)
pickle.dump({x:{k:sorted(v) for k,v in D.items()} for x,D in DA.items()},open(OUT+'.pkl','wb')); print('objects',n,'addresses',len(DA),'with more than one name',sum(len({k[0] for k in D})>1 for D in DA.values()))
