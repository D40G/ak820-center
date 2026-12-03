#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/sleep_packet_test.c -o "$tmp/sleep"
"$tmp/sleep"
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/settings_packet_test.c -o "$tmp/settings"
"$tmp/settings"
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror tests/settings_cpp_test.cpp -o "$tmp/settings-cpp"
"$tmp/settings-cpp"
echo 'C++ encoder smoke test passed.'
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror tests/macro_packet_test.cpp -o "$tmp/macros"
"$tmp/macros"
