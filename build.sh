#!/usr/bin/env bash

set -euo pipefail

configuration="${1:-Debug}"
clean="${2:-}"

case "$configuration" in
  Debug|Release|RelWithDebInfo|MinSizeRel) ;;
  *)
    echo "Invalid configuration: $configuration"
    echo "Usage: ./build.sh [Debug|Release|RelWithDebInfo|MinSizeRel] [--clean]"
    exit 1
    ;;
esac

script_dir="$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
platform="$(uname -s)"
generator=""
generator_folder="default"

if command -v ninja >/dev/null 2>&1; then
  generator='Ninja'
  generator_folder='ninja'
fi

case "$platform" in
  Darwin)
    platform="macos"
    ;;
  Linux)
    platform="linux"
    ;;
esac

build_dir="$script_dir/build/$platform/$generator_folder/$configuration"
cache_file="$build_dir/CMakeCache.txt"

configure_args=()
if [[ -n "$generator" ]]; then
  configure_args=(-G "$generator")
fi

if [[ "$clean" == "--clean" ]]; then
  rm -rf "$build_dir"
fi

command -v cmake >/dev/null 2>&1 || {
  echo 'cmake was not found on PATH.'
  exit 1
}

mkdir -p "$build_dir"

if [[ ! -f "$cache_file" ]]; then
  echo "Configuring with ${generator:-default} generator in $build_dir"

  cmake "${configure_args[@]}" -S "$script_dir" -B "$build_dir" \
    -DCMAKE_BUILD_TYPE="$configuration"
else
  echo "Using cached configuration in $build_dir"
fi

echo "Building $configuration"

cmake --build "$build_dir" --config "$configuration" --parallel