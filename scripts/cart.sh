#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/.."
cmake -S . -B build -DBUILD_EXAMPLES=ON
cmake --build build --target cart
mkdir -p results
./build/cart >results/cart.csv
MPLBACKEND=Agg python3 python/plot_cart.py
