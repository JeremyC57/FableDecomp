# post_build.sh: 0x0055C560 as a hand-staged owner (DATA_ADDEND); runs in the clean tree W after the build, before finish.py
K=$L/k/C_UITABLES_3/hown; O=$L/out/C_UITABLES_3; mkdir -p $K/_work; cp $O/_work/head_pairs.json $K/_work/; cd $W && python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/CX1/handown.py $K $O && while IFS= read -r l; do grep -qF "$(echo "$l" | cut -f1-3)" $O/TABLE_CHANGES.tsv || printf '%s\n' "$l" >> $O/TABLE_CHANGES.tsv; done < $K/TABLE_ADD.tsv
cat $K/RESIDUAL.add >> $O/RESIDUAL_OK.tsv
