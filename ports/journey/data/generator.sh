#!/usr/bin/env bash

PPATH=$(realpath ..)

. ../../../testdata_tools/gen.sh

use_solution solver.cpp

samplegroup
sample 1
sample 2

group group1 7
limits maxn=10 maxk=10
tc 1
tc 2
tg_manual ../data_source/group1

group group2 8
limits maxn=100 maxk=100
include_group group1
tg_manual ../data_source/group2

group group3 11
limits tree=1
tg_manual ../data_source/group3
tc 2
tc g1_t01
tc g1_t04
tc g2_t01

group group4 29
limits unicyclic=1
include_group group3
tg_manual ../data_source/group4
tc g1_t02
tc g1_t03

group group5 15
limits maxn=1000
include_group group2
tg_manual ../data_source/group5

group group6 30
include_group group4 group5
tg_manual ../data_source/group6
