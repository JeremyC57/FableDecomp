# dd.sh STAGE ROW.. : difference of a trial text to the head
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; T=$1; shift
for a in "$@"; do f=$(cd w/$T; ls rebuild/src/compiled/*/*/*_$a.cpp); echo "######## $f"; diff -U1 --strip-trailing-cr $S/lanes/ED2/snap/$f w/$T/$f | tail -n +3 | cut -c1-330; done
