S=SCRATCH; L=$S/lanes/CD2; X=$L/nm24; I=$L/in/C_NMIX_24; T=$X/ov/t; N=$X/ov/n; K=C_NMIX_24; H=64b927956b1ee45ed73c6df2d13f38c6c71a8bd4
source $S/wine/env.sh >/dev/null 2>&1; export S L X I T N K H FABLE_EXE PYTHONDONTWRITEBYTECODE=1 W=$T FABLE_ROOT=$T FABLE_REPO=$T CENSUS_CACHE=$X/cs/census/cache CENSUS=$X/cs/census/cache LT=$T/tools/decomp_pipeline/linux_lane/lane_tools
