"""anonfix.py ANON.txt FILE.. : unnamed-namespace digits in table lines (EXTRA_RULES 784-787: the eight digits of Fable.exe's RTTI, else of the PDBs). ANON.txt = one hash for the kit's empty '?A0x@' (as before),
or lines 'NAME HASH': every ?NAME@?A0x........@ takes the HASH of its NAME (C_STATICS_2 has two files)."""
import sys,re
t=open(sys.argv[1]).read().split('\n'); M=[l.split() for l in t if l.strip()]
for f in sys.argv[2:]:
    s=open(f,encoding='latin-1').read(); o=s
    if len(M)==1 and len(M[0])==1: s=s.replace('?A0x@','?A0x%s@'%M[0][0])
    else:
        for n,h in M: s=re.sub(r'(\?%s@\?A0x)[0-9a-f]{0,8}@'%re.escape(n),r'\g<1>%s@'%h,s)
    if s!=o: open(f,'w',encoding='latin-1').write(s)
