S=SCRATCH; L=$S/lanes/CD2; X=$L/nt1; I=$L/in/C_NTEXT_1; T=$X/ov/t; N=$X/ov/n; K=C_NTEXT_1; H=5bb03460913c673fbb0a1ad2c65d064de8d99fa4
source $S/wine/env.sh >/dev/null 2>&1; export S L X I T N K H FABLE_EXE PYTHONDONTWRITEBYTECODE=1 W=$T FABLE_ROOT=$T FABLE_REPO=$T CENSUS_CACHE=$X/cs/census/cache CENSUS=$X/cs/census/cache LT=$T/tools/decomp_pipeline/linux_lane/lane_tools
