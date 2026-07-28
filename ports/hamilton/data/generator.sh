#!/usr/bin/env bash

REQUIRE_SAMPLE_REUSE=0

. ../../../testdata_tools/gen.sh

use_solution ../print_nothing.py

samplegroup
sample_manual 1

group group1 5
limits maxn=4 minn=4 subtask=1
tg_manual ../data_source/group1

group group2 7
limits maxn=50 minn=50 subtask=2
tg_manual ../data_source/group2

group group3 12
limits maxn=50 minn=50 subtask=3
tg_manual ../data_source/group3

group group4 76
limits maxn=500 minn=500 subtask=4
tg_manual ../data_source/group4
