#!/usr/bin/env bash
for filename in Data/*.dat; do
    ./BackProp "$filename"
done
