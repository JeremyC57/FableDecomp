from pairs import *
ch=set(subprocess.run(['git','-C',H,'diff','--name-only','f325da2f55','HEAD','--','rebuild/src','rebuild/include','rebuild/tests'],capture_output=True,text=True).stdout.split())
base=lambda f:subprocess.run(['git','-C',H,'show','f325da2f55:'+f],capture_output=True,text=True,errors='replace').stdout
SC=C.defaultdict(list)
for k in ME:
    if k in LANDED or k in IN:continue
    for f in ED[k]&ch:
        t=text(k,f);b=base(f);h=head(f)
        if t is None or h is None:SC[k].append((f,'no text' if t is None else 'gone at HEAD'));continue
        SC[k].append((f,'conflict' if cl(t,b,h).startswith('conflict') else cl(t,b,h)))
if __name__=='__main__':
    print(len(ch))
    for k,v in SC.items():print(k,[(os.path.basename(f),r) for f,r in v])
    for w in('FABLE_RETAIL_CVILLAGER_CRATE','FABLE_RETAIL_VILLAGER_ORIGINAL_MEMBERS'):
        for k in ALL:
            s=[fa(f) or os.path.basename(f) for f in ED[k] if w in (text(k,f) or '')]
            if s:print(w,k,s)
    # umbrella: does each new switch in a row text exist somewhere at HEAD or in own kit's headers?
    sw=set()
    for p in glob.glob(H+'rebuild/include/**/*',recursive=True):
        if os.path.isfile(p):sw|=set(re.findall(r'\bFABLE_\w+',rd(p)))
    from collections import defaultdict
    sup=defaultdict(set)
    for k in ALL:
        if k in LANDED:continue
        for f in ED[k]:
            if ihdr(f):
                for w in set(re.findall(r'\bFABLE_\w+',text(k,f) or ''))-sw:sup[w].add(k)
    miss=C.defaultdict(lambda:C.defaultdict(set))
    for k in ALL:
        if LANE[k] not in '34' or k in LANDED:continue
        for f in ED[k]:
            if isrc(f):
                t=text(k,f) or '';h0=head(f) or ''
                for w in set(re.findall(r'^\s*#\s*define\s+(FABLE_\w+)',t,re.M))-sw:
                    if w not in h0:miss[k][w].add(fa(f))
    print('== switches used by a row, not at HEAD: supplier kit')
    for k in sorted(miss,key=lambda k:POS[k]):
        for w,r in miss[k].items():
            if k not in sup.get(w,()):print(k,w,sorted(r)[:8],'supplier',sorted(sup.get(w,())) or 'none')
    inc=C.defaultdict(list)
    for k in ALL:
        if LANE[k] not in '34' or k in LANDED:continue
        for f in ED[k]:
            if isrc(f):
                for q in INC.findall(text(k,f) or ''):
                    if q.startswith(('engine/','libpk/','stlport/')) and q not in IDX and 'rebuild/include/'+q not in ED[k]:
                        inc[k,q].append(fa(f))
    print('== headers included, not at HEAD, not in own kit')
    for (k,q),v in inc.items():print(k,q,v,[j for j in ALL if 'rebuild/include/'+q in ED[j]])
