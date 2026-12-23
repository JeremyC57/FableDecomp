# pp.sh FILE : (no compile) gcc preprocessor with the shared headers; shows #error lines (wine cl hangs on them)
. $S/lanes/ED1.env; cpp -P -D_MSC_VER=1310 -D_M_IX86=600 -D_WIN32 -D__cplusplus=199711L ${INC:+-I$INC} -I$W/rebuild/include "$1" 2>&1 >/dev/null | grep "error" | cut -c1-260 | head
