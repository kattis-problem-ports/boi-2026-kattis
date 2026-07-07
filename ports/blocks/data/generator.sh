#!/usr/bin/env bash

PPATH=$(realpath ..)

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
tg_manual ../data_source/group3

group group4 23
limits all_equal_count=1
tg_manual ../data_source/group4

group group5 15
limits maxk=15
include_group group2
tg_manual ../data_source/group5

group group6 27
include_group group3 group4 group5
tg_manual ../data_source/group6
