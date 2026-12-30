S=SCRATCH; L=$S/lanes/CD2; X=$L/ne1; I=$L/in/C_NENGINE_1; T=$X/ov/t; N=$X/ov/n; K=C_NENGINE_1; H=970bd72bef4fc0b10cf8febcddc2dab5e41cbd98
source $S/wine/env.sh >/dev/null 2>&1; export S L X I T N K H FABLE_EXE PYTHONDONTWRITEBYTECODE=1 W=$T FABLE_ROOT=$T FABLE_REPO=$T CENSUS_CACHE=$X/cs/census/cache CENSUS=$X/cs/census/cache LT=$T/tools/decomp_pipeline/linux_lane/lane_tools
