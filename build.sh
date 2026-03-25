#!/usr/bin/env bash

code=0

#gccflags='-Wfatal-errors'

if [ $code -eq 0 ]
then
    g++ $gccflags -c dbdata.cpp -o dbdata.o -std=c++20
    code=$?
fi;

if [ $code -eq 0 ]
then
    g++ $gccflags -c dbtable.cpp -o dbtable.o -std=c++20
    code=$?
fi;

if [ $code -eq 0 ]
then
    g++ $gccflags -c main.cpp -o main.o -std=c++20
    code=$?
fi;

if [ $code -eq 0 ]
then
    g++ $gccflags -c myformat.cpp -o myformat.o -std=c++20
    code=$?
fi;

if [ $code -eq 0 ]
then
    g++ $gccflags main.o dbdata.o dbtable.o myformat.o -o a.out
    code=$?
fi;
