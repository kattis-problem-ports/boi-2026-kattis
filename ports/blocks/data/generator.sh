#!/usr/bin/env bash

. ../../../testdata_tools/gen.sh

use_solution antti_full.cpp

samplegroup
sample_manual 1

group group1 4
limits maxn=3
tg_manual ../data_source/group1

group group2 13
limits maxn=15
include_group group1
tc 1
tg_manual ../data_source/group2

group group3 18
limits at_most_one_odd=1
tc t01
tc t03
tc t04
tc t05
tc t07
tc t08
tc t09
tc t12
tc t16
tc t48
tg_manual ../data_source/group3

group group4 23
limits all_equal_count=1
tc t01
tc t02
tc t03
tc t04
tc t06
tc t07
tc t09
tc t10
tc t12
tc t15
tc t16
tc t19
tc t20
tc t21
tc t22
tc t25
tc t29
tg_manual ../data_source/group4

group group5 15
limits maxk=15
include_group group2
tc t21
tc t22
tc t25
tc t27
tc t29
tg_manual ../data_source/group5

group group6 27
include_group group3 group4 group5
tg_manual ../data_source/group6
