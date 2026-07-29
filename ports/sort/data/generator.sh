#!/usr/bin/env bash

. ../../../testdata_tools/gen.sh

use_solution solver.cpp

samplegroup
sample 1

group group1 6
limits maxn=10 maxq=10 disjoint=1
tg_manual ../data_source/group1
tc_manual ../data_source/shared/t051.in
tc_manual ../data_source/shared/t052.in
tc_manual ../data_source/shared/t054.in

group group2 5
limits maxn=10 maxq=10
include_group group1
tc 1
tg_manual ../data_source/group2
tc_manual ../data_source/shared/t053.in

group group3 7
limits disjoint=1
include_group group1
tg_manual ../data_source/group3
tc_manual ../data_source/shared/t057.in

group group4 14
limits maxx=2
tc t052
tc t054
tc t057
tg_manual ../data_source/group4

group group5 23
limits maxn=5000 maxq=5000 permutation=1
tc t051
tc t052
tc t053
tg_manual ../data_source/group5

group group6 12
limits maxn=5000 maxq=5000
include_group group2 group5
tg_manual ../data_source/group6

group group7 33
include_group group3 group4 group6
tg_manual ../data_source/group7
