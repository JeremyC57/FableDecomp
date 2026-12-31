# source e.sh : environment of ED6's scripts (names1 pack in lanes/ED2/n1)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
export W=${ED6W:-$S/wt_ed2} N=$S/lanes/ED2/n1 PYTHONDONTWRITEBYTECODE=1
. $N/env1.sh
export N=$S/lanes/ED2/n1; cd $N
