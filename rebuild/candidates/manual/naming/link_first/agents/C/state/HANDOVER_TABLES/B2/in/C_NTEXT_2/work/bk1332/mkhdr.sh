# mkhdr.sh: hdrs.txt -> hdr/ (line numbers of the asserts pinned), t/ and the diffs in swarm/hdr/C_NTEXT_2
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; . ./env.sh; python3 hdr.py > /dev/null || exit 1; H=$(cd hdr; find . -name '*.h' | sed 's/^..//' | sort)
python3 $S/wt_cd2/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py $L/tree/rebuild/include $L/nt2/hdr $H > out/pin.txt 2>&1; tail -1 out/pin.txt; grep '!!' out/pin.txt; cp -r hdr/. t/rebuild/include/
D=$S/swarm/hdr/C_NTEXT_2; mkdir -p $D; rm -f $D/*.diff; for h in $H; do diff -u --label a/rebuild/include/$h --label b/rebuild/include/$h $L/tree/rebuild/include/$h hdr/$h > $D/$(basename $h .h).diff; done; ls $D/*.diff | wc -l
