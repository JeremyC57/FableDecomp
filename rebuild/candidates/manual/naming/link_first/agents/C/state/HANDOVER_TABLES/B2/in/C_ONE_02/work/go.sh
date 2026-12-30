# go.sh ROWS : own headers, minimal headers in the stage, chk
source ./e2.sh; python3 -B ownhdr.py && python3 -B hdrmin.py w/$K t/own && python3 -B $W/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py $W/rebuild/include w/$K/rebuild/include $(cd w/$K/rebuild/include; ls engine/*.h) | tail -1 && python3 -B chk.py w/$K "$@" 2>&1 | cut -c1-700
