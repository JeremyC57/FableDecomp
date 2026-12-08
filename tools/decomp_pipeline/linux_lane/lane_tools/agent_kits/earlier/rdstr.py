# rdstr.py <va>...: the NUL-terminated string at each VA of Fable.exe
import sys,struct,os
S=os.environ.get("S","/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad")
exe=open(f"{S}/dl/game/Fable The Lost Chapters/Fable.exe","rb").read()
pe=struct.unpack_from("<I",exe,0x3c)[0]; nsec=struct.unpack_from("<H",exe,pe+6)[0]; opt=struct.unpack_from("<H",exe,pe+20)[0]
secs=[struct.unpack_from("<8sIIII",exe,pe+24+opt+40*i) for i in range(nsec)]
for a in sys.argv[1:]:
    va=int(a,16)-0x400000
    for n,vs,vaddr,rs,ro in secs:
        if vaddr<=va<vaddr+max(vs,rs):
            o=ro+va-vaddr; e=exe.index(b"\0",o); print(a, repr(exe[o:e].decode("latin1"))); break
