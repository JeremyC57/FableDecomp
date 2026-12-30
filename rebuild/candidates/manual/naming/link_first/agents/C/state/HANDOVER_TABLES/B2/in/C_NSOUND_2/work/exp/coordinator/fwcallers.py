"""fwcallers.py FableWin.exe ghidra_out/fablewin_obj_functions.tsv OBJECT FIRST LAST : which functions of a debug object call its functions FIRST to LAST.
A debug object holds an inline function directly behind its first user; a function that stands before all its users was written in the .cpp file (2026-12-27).
Reads direct calls (E8) of that object only, through the jump thunks of the incremental link.
Not for virtual functions (account C, 2026-12-27): the compiler writes an inline virtual function behind the function that uses the class table, mostly the
constructor, and this script does not see that use. Example: CActionBase in tc_scripted_control.obj, constructor 41, its inline virtuals 42 to 46, first direct
caller of OnActivate 54."""
import sys,struct,bisect,csv
exe,tsv,obj,lo,hi=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4]),int(sys.argv[5])
d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; base=struct.unpack_from('<I',d,pe+52)[0]
S=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(n)]
def off(va):
    for _,vs,rva,rs,rp in S:
        if rva<=va-base<rva+rs: return rp+va-base-rva
F=[]
for l in open(tsv,errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>6 and q[2][:1] in '0123456789abcdef':
        try: F.append((int(q[2],16),int(q[3]),q[0],int(q[1]),q[6]))
        except ValueError: pass
F.sort(); T={f[0]:f for f in F if obj in f[2] and lo<=f[3]<=hi}
def res(t):
    o=off(t)
    if o is not None and d[o]==0xE9: t=(t+5+struct.unpack_from('<i',d,o+1)[0])&0xffffffff
    return t
C={}
for f in F:
    if obj not in f[2]: continue
    o=off(f[0])
    if o is None: continue
    for i in range(f[1]-4):
        if d[o+i] in (0xE8,):
            t=(f[0]+i+5+struct.unpack_from('<i',d,o+i+1)[0])&0xffffffff
            r=res(t) if off(t) is not None else t
            if r in T: C.setdefault(r,[]).append((f[3],f[4][:60]))
for a,f in sorted(T.items()): print(f[3],f[4][:80],'<-',[c for c in sorted(set(C.get(a,[])))][:7])
