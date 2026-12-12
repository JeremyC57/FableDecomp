# build_zip.sh: builds the Codex pass 33 zip into $S/codex33/ (S = scratch root). Run from the repo root after pack33.py.
set -eu
: "${S:?set S}"; D=rebuild/candidates/manual/pending/2026-12-12_codex_pass33; P=rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return
N=fabledecomp_codex_pass33_2026-12-12; O=$S/codex33/$N; rm -rf $O; mkdir -p $O/pass33 $O/codex32 $O/tree $O/landed $O/docs
cp $D/README_CODEX.md $D/PROMPT_CODEX.md $D/ROWS.tsv $D/pack33.py $O/pass33/; git rev-parse HEAD > $O/BASE_COMMIT
awk -F'\t' 'NR>1 && $14!="-"{print $14}' $D/ROWS.tsv | sed 's#^codex32/##' | while read d; do mkdir -p $O/codex32/$(dirname $d); cp -r $P/$d $O/codex32/$d; done
cp -r rebuild/include $O/include
cp rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv rebuild/oracles/descriptive_names.tsv rebuild/manifest/functions.tsv $O/tree/
for a in $(awk -F'\t' '$4=="C32_FIX"||$4=="C32_BAKED"{print $1}' $D/ROWS.tsv) 00aeb990 00aeb2d0 0049d000; do
  find rebuild/src/compiled rebuild/tests -name "*_${a}.cpp" -o -name "*_${a}_test.cpp" | while read f; do cp $f $O/landed/; done; done
cp tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md docs/pipeline/ASM_RULES.md $O/docs/
cp rebuild/candidates/manual/pending/2026-12-10_codex_pass32/README_CODEX.md $O/docs/PASS32_README_CODEX.md
cp rebuild/candidates/manual/pending/2026-12-10_codex_pass32/NAMING_AND_HEADERS.md rebuild/candidates/manual/pending/2026-12-10_codex_pass32/NAMING_FIRST_TIME.md $O/docs/
cp -r rebuild/candidates/manual/pending/2026-12-10_codex_pass32/tools $O/tools; find $O -name __pycache__ -prune -exec rm -rf {} +
(cd $S/codex33 && rm -f $N.zip && zip -qr $N.zip $N); ls -la $S/codex33/$N.zip; du -sh $O
