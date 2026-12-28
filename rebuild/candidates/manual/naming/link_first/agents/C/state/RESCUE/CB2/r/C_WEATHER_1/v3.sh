S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; P=FABLE_RETAIL_STLP_; i=0
while read -r line; do i=$((i+1)); d=""; for x in $line; do d="$d\n#define $x"; done; sed "0,/^#define FABLE_RETAIL_CENGINECOMPONENT/s//#define FABLE_RETAIL_CENGINECOMPONENT$d/" $R/v2/00b51f60.cpp > $R/v2/q$i.cpp; rm -f $R/v2/q$i.obj
echo "=== $i $line"; python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v2/q$i.cpp $R/v2/q$i.obj -I$R/v2/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep "error" | head -3
[ -f $R/v2/q$i.obj ] && python3 $L/tools/bcmp.py $R/v2/q$i.obj '_M_insert_overflow@.\$vector@VC3DV=0066e370' '.RenderRain@=00b54890' '.RenderSnow@=00b54e30' 'ClipBoxToLand=00b52dd0' 2>&1 | cut -c1-75; done <<'Q'

FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
FABLE_RETAIL_STLP_COPY_NOINLINE FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE FABLE_STLP_OUTOFLINE_UNINIT_COPY
FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE FABLE_STLP_OUTOFLINE_UNINIT_COPY
Q
