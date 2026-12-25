# gslot.py OBJDIR ROW...: every ??_G copy (weak ??_E followed): home by name, else by slot of the class table's home in Fable.exe; EQ/DIFF, used by a class table or not
import sys; from neqx import *
t,u=bind(); D=sys.argv[1]
for a in sys.argv[2:]:
    o=D+'/%s.obj'%a
    if not os.path.exists(o): print(a,'NOOBJ'); continue
    S,Y=read(o)
    for nm,v,s,c in Y:
        if s<=0 or c!=2 or nm[:4]!='??_G': continue
        h=set(t.get(nm,[])); use=[]
        for y in Y:
            if y[2]>0 and y[2]!=s and y[3]==2:
                for k,sn,ty in S[y[2]][2]:
                    if ty!=11 and sn in(nm,'??_E'+nm[4:]):
                        use.append(y[0][:60])
                        if y[0][:4]=='??_7':
                            for q in t.get(y[0],[]): h.add('%08x'%struct.unpack('<I',rd(int(q,16)+k-y[1],4))[0])
        b=bytearray(S[s][1][v:]); res=[]
        for hh in sorted(h):
            e=bytearray(rd(int(hh,16),len(b))); bb=bytearray(b)
            tg=[]
            for k,sn,ty in S[s][2]:
                x=struct.unpack_from('<I',e,k-v)[0]; x=(x+int(hh,16)+k-v+4)&0xffffffff if ty==20 else x
                tg.append('%s=%08x%s'%(sn[:40],x,'' if '%08x'%x in t.get(sn,[]) else '?')); bb[k-v:k-v+4]=e[k-v:k-v+4]=b'\0'*4
            res.append(hh+(':EQ ' if bb==e else ':DIFF ')+' '.join(tg))
        print(a,nm[:70],len(b),'USED '+use[0] if use else 'unused',res or 'NOHOME')
