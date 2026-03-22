#!/bin/bash

# to install clang-format : sudo apt-get install clang-format

find . -iname '*.cpp' -o -iname '*.hpp' -o -iname '*.h' | xargs clang-format -i

echo "Formatage terminé."
