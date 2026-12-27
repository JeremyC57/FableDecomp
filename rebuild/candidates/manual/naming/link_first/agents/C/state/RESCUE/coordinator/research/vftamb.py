import struct,os,re,bisect
E=open(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',E,60)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; o=pe+24+struct.unpack_from('<H',E,pe+20)[0]
sec=[]
for i in range(n):
    nm=E[o+40*i:o+40*i+8].rstrip(b'\0').decode(); vs,v,rs,p=struct.unpack_from('<IIII',E,o+40*i+8); sec.append((nm,v+0x400000,vs,p,rs))
    print(sec[-1][0],hex(sec[-1][1]),hex(vs))
def f2va(f):
    for nm,v,vs,p,rs in sec:
        if p<=f<p+rs: return v+f-p
    return 0
T=[s for s in sec if s[0]=='.text'][0]; T0,T1=T[1],T[1]+T[2]
# all dwords by value
idx={}
for off in (0,1,2,3):
    pass
tds=[m.start() for m in re.finditer(rb'\.\?A[VU][^\0]{1,400}\0',E)]
want={f2va(p)-8 for p in tds}
# COLs: aligned scan
col={}
for f in range(0,len(E)-12,4):
    if struct.unpack_from('<I',E,f+12)[0] in want if f+16<=len(E) else False:
        a,b=struct.unpack_from('<II',E,f)
        if a==0 and b==0: col[f2va(f)]=struct.unpack_from('<I',E,f+12)[0]
tab={}
for f in range(0,len(E)-8,4):
    v=struct.unpack_from('<I',E,f)[0]
    if v in col:
        va=f2va(f)
        if va and not T0<=va<T1: tab.setdefault(col[v],[]).append((va+4,struct.unpack_from('<I',E,f+4)[0]))
print('classes with a table at 0',len(tab))
amb={k:v for k,v in tab.items() if len(v)>1}
print('more than one',len(amb),[(hex(k),[(hex(a),hex(s)) for a,s in v]) for k,v in amb.items()])
bad=[(hex(k),hex(a),hex(s)) for k,v in tab.items() for a,s in v if not T0<=s<T1]
print('slot 0 outside .text',bad)
