#!/bin/bash
# vtkit.sh KIT N : compiles N rows of a kit (ROWS="..." picks them), reads their class tables in Fable.exe, and accepts a slot when the kit's own source gives that address the name in the table
S=/tmp/claude-0/s/912842151751/scratchpad; export S; cd $S/wt_coord; K=$S/codex_review/kits/$1; KEEP=1 bash $S/research/stagecheck.sh $1 ${2:-12} 2>&1 | sed -E "s/random rows ([0-9]+) \[.*\] not/\1 rows, not/" | cut -c1-230
export FABLE_ROOT=$S/wt_coord W=$S/wt_coord L=$S/research/gs CENSUS_CACHE=$S/census/cache FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; R=$(ls $L/stage_$1/*.obj | sed 's#.*/##;s#\.obj##'); OWNERS=$K/OWNERS.tsv timeout 200 python3 $S/research/vtown.py $L/stage_$1 $R > $L/vt_$1.txt 2>&1; rm -rf $L/stage_$1*
python3 - $K $L/vt_$1.txt <<'E'
import re,sys,glob,ast
kit={}
for f in glob.glob(sys.argv[1]+'/stage/rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'^// Leaf: *(\S+)',open(f,errors='replace').read(),re.M)
    if m: kit[int(f[-12:-4],16)]=m.group(1)
good=0; bad=[]
for l in open(sys.argv[2]):
    m=re.search(r' BAD (\[.*\]) unknown',l)
    if not m: continue
    for slot,name,adr,old in ast.literal_eval(m.group(1)):
        if not isinstance(adr,str): bad.append((l.split()[0],l.split()[1][:60],slot,str(name)[:90],str(adr),str((old or [''])[0])[:70],'NOADR')); continue
        H=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s or '-')   # an unnamed namespace's hash is each object's own (as in A's vtbetter.py)
        if H(kit.get(int(adr,16)))==H(name): good+=1
        else: bad.append((l.split()[0],l.split()[1][:60],slot,name[:90],adr,(old or [''])[0][:70],(kit.get(int(adr,16)) or '-')[:90]))
print('slots named by the kit itself',good,'| still different',len(bad)); [print('  ',*b) for b in bad[:int(__import__('os').environ.get('SHOWBAD','14'))]]
E
tail -2 $L/vt_$1.txt | cut -c1-300; grep "BYTES DIFFER" $L/vt_$1.txt | cut -c1-200 | head -5; rm -f $L/vt_$1.txt
