#!/bin/bash

 ./rle compress test.txt | tail -n 2 |  ./rle decompress  | tail -n +2 | diff test.txt -
