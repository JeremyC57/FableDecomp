import re,glob,mmap,os
S='SCRATCH/'; W='CSoundSystem CSoundPlayer CSoundEventManager CInstanceManager PKCTRRedblackMap PKCTRRedblack PKCDefaultFileManager PKCAutoDelete CAudioFormat CWaveEntryMap CVirtualPlayer CSampleHeader PKCBufferedReader COggVorbisStream PKCThreadProc PKCThreadManager PKCDeferredBank CStreamBuffer HasBankSegments SetRolloffCurve CSoundEventSet libpk PKC'.split()
F=sorted(glob.glob(S+'pdb/*/*.pdb')); print(*[os.path.basename(f) for f in F])
for w in W:
    o=[]
    for f in F:
        with open(f,'rb') as h:
            m=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ); x=[m[z.start():z.start()+90].split(b'\0')[0][:80] for z in re.finditer(rb'(?<![A-Za-z0-9_])'+w.encode()+(b'' if w in('PKC','libpk','PKCTRRedblack') else rb'(?![A-Za-z0-9_])'),m)]; o.append((len(x),sorted(set(x))[:3]))
    print(w,o)
