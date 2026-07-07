#!/usr/bin/env bash

PPATH=$(realpath ..)
. ../../../testdata_tools/gen.sh

ulimit -s unlimited
use_solution claude_model.cpp opt

samplegroup
sample 1

group group1 10
limits max_n=200 max_q=200
include_group sample
tg_manual ../data_source/group1

group group2 6
limits contiguous_rows=1 contiguous_cols=1
tg_manual ../data_source/group2

group group3 16
limits no_2x2_land=1
tg_manual ../data_source/group3

group group4 28
limits contiguous_rows=1
include_group group2
tg_manual ../data_source/group4

group group5 40
include_group sample group1 group2 group3 group4
tg_manual ../data_source/group5
