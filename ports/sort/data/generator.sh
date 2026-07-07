#!/usr/bin/env bash

PPATH=$(realpath ..)

. ../../../testdata_tools/gen.sh

use_solution solver.cpp

samplegroup
sample 1

group group1 6
limits maxn=10 maxq=10 disjoint=1
tg_manual ../data_source/group1

group group2 5
limits maxn=10 maxq=10
tc 1
tg_manual ../data_source/group2

group group3 7
limits disjoint=1
tg_manual ../data_source/group3

group group4 14
limits maxx=2
tg_manual ../data_source/group4

group group5 23
limits maxn=5000 maxq=5000 permutation=1
tg_manual ../data_source/group5

group group6 12
limits maxn=5000 maxq=5000
tc 1
tg_manual ../data_source/group6

group group7 33
tc 1
tg_manual ../data_source/group7
