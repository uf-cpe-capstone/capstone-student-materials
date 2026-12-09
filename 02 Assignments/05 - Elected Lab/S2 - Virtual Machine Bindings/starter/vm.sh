#!/bin/bash

# place in submissions folder

# rm *.pdf
 for f in *.tgz; do mkdir ${f%.*}; tar -xzvf "$f" -C ${f%.*} --strip-components 1; done

# run make and qemu, removing any previous artifacts first
for d in ./*/; do (cd "$d" && make > make.txt && python -m http.server); done