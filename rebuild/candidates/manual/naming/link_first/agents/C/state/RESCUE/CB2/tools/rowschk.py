"""rowschk.py KIT : (main, 2026-12-26) the built kit's rows.txt against the row list the kit was drafted and claimed with (r/KIT/in.txt), and hdreq.py's differing rows against that list
too, since hdreq.py takes rows.txt as the kit: the build may have taken in rows whose text a header changed (C_MAPTAB_1: 83 rows instead of 13). Extra rows must be explained."""
import sys,os,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'
for K in sys.argv[1:]:
    X=S+'/codex_review/kits/'+K; r=lambda p:set(open(p).read().split())
    want=r(f'{L}/r/{K}/in.txt'); have=r(X+'/rows.txt')
    st={f[-12:-4] for d,_,fs in os.walk(X+'/stage/rebuild/src') for f in fs}
    d=set()
    for e in glob.glob(f'{S}/research/eq/{K}/E*.tsv'): d|={l.split('\t')[0].lower() for l in open(e) if re.match(r'[0-9a-fA-F]{8}\t',l)}
    ex=sorted(have-want); mi=sorted(want-have); so=sorted(st-want); hd=sorted(d-want)
    print(f"ROWSCHK {K} drafted {len(want)} built {len(have)} extra {len(ex)} {' '.join(ex[:12])} missing {len(mi)} {' '.join(mi)} staged sources outside {len(so)} {' '.join(so[:8])} header text outside {len(hd)} {' '.join(hd[:8])} -> {'OK' if not (ex or mi or so or hd) else 'STOP'}")
