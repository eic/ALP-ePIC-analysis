#!/bin/bash
if [[ "$#" -ne 4 && "$#" -ne 5 ]]; then
    echo "Usage: bash run_analysis.sh <event_type> <input_file_index> <input_file_list> <output_file>"
    echo "Usage: bash run_analysis.sh <event_type> <input_file_index> <input_file_list> <output_file> <tree_file>"
    exit 1
fi

event_type=$1
infile=$(tail -n +$2 $3 | head -n 1)
outfile=$4
treefile=$5

BASE_DIR=$(cd $(dirname ${BASH_SOURCE[0]})/.. && pwd)
LIB_DIR="${BASE_DIR}/lib"
MACRO_DIR="${BASE_DIR}/macros"
INC_DIR="${BASE_DIR}/MyAnalysis"

export LD_LIBRARY_PATH="${LIB_DIR}:${LD_LIBRARY_PATH}"
export ROOT_INCLUDE_PATH="${INC_DIR}:${ROOT_INCLUDE_PATH}"


root -l -b -q -e 'gSystem->Load("libMyAnalysis.so");' "${MACRO_DIR}/analysis.C(${event_type},\"${infile}\",\"${outfile}\",\"${treefile}\")"
