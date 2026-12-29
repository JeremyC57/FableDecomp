# pre.sh KIT : the unchanged land_check.sh of the head as pre-check (LAND_PRE=1: files, policy, tables, tracker; nothing is compiled) on the kit folder that sim.py made
K=$1; S=@S@; A=$S/lanes/ahead; T=$A/t; cd $T; source $S/wine/env.sh >/dev/null 2>&1; git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest ghidra_out tools
export S FABLE_ROOT=$T W=$T FABLE_REPO=$T CENSUS_CACHE=$S/census/cache GATE_JOBS=1 LAND_PRE=1; O=$A/run/$K; mkdir -p $A/run
nice -n 19 bash rebuild/candidates/manual/naming/link_first/agents/C/kits/$K/land_check.sh $O > $A/log/$K.pre.txt 2>&1
rm -rf $O/base.json $O/after.json $O/oldinc $O/hdr_snap.json $O/reloc_bindings_head.tsv $O/multi_head_rb.tsv $O/self_symbols_head.tsv $O/trk0 $O/trk1
git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest ghidra_out tools; tail -3 $A/log/$K.pre.txt | cut -c1-300
