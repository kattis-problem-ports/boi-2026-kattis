#!/usr/bin/env bash

. ../../../testdata_tools/gen.sh

ulimit -s unlimited
use_solution veikko_full.cpp

samplegroup
sample 1

group group1 10
limits max_n=200 max_q=200
include_group sample
tg_manual ../data_source/group1

group group2 6
limits contiguous_rows=1 contiguous_cols=1
tc test01
tc test05
tc test06
tg_manual ../data_source/group2

group group3 16
limits no_2x2_land=1
tc test01
tc test04
tc test09
tc test10
tc test12
tg_manual ../data_source/group3

group group4 28
limits contiguous_rows=1
include_group group2
tc test09
tc test11
tc test12
tc test13
tc test26
tc test27
tg_manual ../data_source/group4

group group5 40
include_group sample group1 group2 group3 group4
tg_manual ../data_source/group5
