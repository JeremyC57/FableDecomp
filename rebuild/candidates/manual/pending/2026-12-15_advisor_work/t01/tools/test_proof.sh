#!/bin/bash
# test_proof.sh : the proof gate's planted controls (run from the repo root at BASE, lane env not needed). Both must FAIL the proof:
#   neg1  one add's target moved by 4 (the witness does not bind it; the witness row would gain a RELOC_CONFLICT warning)
#   neg2  `??1A@@QAE@XZ` added at 0x0099EAE0 only: the row 0x00B6D4B0 binds it at 0x00AC1EE0 and would gain a warning
# and the kit itself must PASS. Prints TEST_PROOF_OK.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")/.." && pwd); TG="python3 $N/tools/tablegate.py"; C=${CENSUS_CACHE:-$S/census/cache}; T=$(mktemp -d -p $S)
$TG proof $N $C > $T/pos.txt || { cat $T/pos.txt; echo "TEST_PROOF_FAIL the kit itself does not pass"; exit 1; }
cp $N/WITNESS_PROOF.tsv $T/; python3 -c "import sys;L=open(sys.argv[1]).read().split('\n');q=L[1].split('\t');q[2]='%08x'%(int(q[2],16)+4);L[1]='\t'.join(q);open(sys.argv[2],'w').write('\n'.join(L))" $N/TABLE_CHANGES.tsv $T/TABLE_CHANGES.tsv
$TG proof $T $C > $T/neg1.txt && { echo "TEST_PROOF_FAIL neg1 passed"; exit 1; }; grep -q "does not bind it" $T/neg1.txt || { echo "TEST_PROOF_FAIL neg1 reason"; exit 1; }
cp $N/TABLE_CHANGES.tsv $T/; printf 'add\t??1A@@QAE@XZ\t0099eae0\t00564870\tneg control\n' >> $T/TABLE_CHANGES.tsv
src=$(python3 -c "import re;ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read();print(re.search(r\"Address = '00564870'.*?Source = '([^']+)'\",ps,re.S).group(1))")
printf '00564870\t%s\tRELOCATION_MATCH\n' $(sha1sum rebuild/src/compiled/$src | cut -c1-40) >> $T/WITNESS_PROOF.tsv
$TG proof $T $C > $T/neg2.txt && { echo "TEST_PROOF_FAIL neg2 passed"; exit 1; }; grep -q "gained 1" $T/neg2.txt || { echo "TEST_PROOF_FAIL neg2 reason"; exit 1; }
head -1 $T/pos.txt; grep BAD $T/neg1.txt $T/neg2.txt | cut -c1-200; rm -rf $T; echo TEST_PROOF_OK
