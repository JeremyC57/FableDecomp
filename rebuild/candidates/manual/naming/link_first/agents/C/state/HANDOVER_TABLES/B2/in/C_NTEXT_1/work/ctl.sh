# ctl.sh OBJDIR LOG [ROWS] : tests with error control, eight rows at a time, the place goes back between
cd SCRATCH/lanes/CB3/nx1; O=$1; G=$2; shift 2; [ $# = 0 ] && set -- $(ls ../in/C_NTEXT_1/tests | cut -c1-8 | grep -v 0057a5a5); : > $G
while [ $# -gt 0 ]; do bash rt.sh $O "${@:1:8}" >> $G 2>&1; [ $# -gt 8 ] && shift 8 || shift $#; done; echo CTLDONE >> $G
