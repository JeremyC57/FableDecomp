A=$PWD; cd ../tree; INCW=$PWD python3 $L/tools/inctest.py $A/out/eg /dev/null $A/out/inc_eg.txt; wc -l < $A/out/inc_eg.txt
python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $PWD/rebuild/include $A/t/rebuild/include $A/out/eq3.tsv $A/out/inc_eg.txt | tail -1 | cut -c1-200; echo "rows that differ: $(cut -f1 $A/out/eq3.tsv | sort -u | tr '\n' ' ')"
