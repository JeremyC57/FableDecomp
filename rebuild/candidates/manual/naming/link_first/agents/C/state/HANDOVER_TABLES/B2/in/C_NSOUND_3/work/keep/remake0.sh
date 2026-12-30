# remake.sh: n3/st = st.orig (texts merged on 57bc23204b + C_NSOUND_2) + edit3.py; headers in n3/hdr; then the lane's lists and the trees
S=SCRATCH; L=$S/lanes/CD2; cd $L; rm -rf ${L:?}/n3/st; cp -r n3/st.orig n3/st; for e in n3/edit[3-9].py; do [ -f $e ] || continue; python3 $e || exit 1; done; rm -rf ${L:?}/n3/src ${L:?}/n3/tests
mkdir -p n3/keep; cp n3/names6.py n3/fill.sh n3/fin.sh n3/keep/; [ -f n3/build1.sh ] && cp n3/build1.sh n3/keep/; bash d4/mklane.sh n3 C_NSOUND_3 "the sound system, its events and its Ogg stream stand on shared classes" nsound3 2>&1 | grep ^rows; cp n3/keep/{names6.py,fill.sh,fin.sh,build1.sh} n3/
sed -i 's#^00c0a6b0\t.*#00c0a6b0\t/O2 /Oy /W3 /EHsc#' n3/flags.tsv; python3 n3/gent.py; bash n3/setup.sh
