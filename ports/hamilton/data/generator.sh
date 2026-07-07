#!/usr/bin/env bash

PPATH=$(realpath ..)

# The sample uses n=5, which doesn't match any subtask's n constraint, so it
# cannot be reused in any secret group.
REQUIRE_SAMPLE_REUSE=0

. ../../../testdata_tools/gen.sh

# Interactive problem: the .ans file is not used by the validator, so override
# `solve` to just produce an empty .ans file. This avoids running the actual
# (interactive) solution non-interactively, which would hang.
solve() {
    : > "$1.ans"
}

use_solution roope_circle.cpp

samplegroup
sample_manual 1

group group1 1
limits maxn=4 minn=4 subtask=1
tg_manual ../data_source/group1

group group2 2
limits maxn=50 minn=50 subtask=2
tg_manual ../data_source/group2

group group3 3
limits maxn=50 minn=50 subtask=3
tg_manual ../data_source/group3

group group4 76
limits maxn=500 minn=500 subtask=4
tg_manual ../data_source/group4
