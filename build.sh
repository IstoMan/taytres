#!/usr/bin/env bash
# Build taytres (C++23 + raylib)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="${ROOT}/src"
BUILD_DIR="${ROOT}/build"
BIN="${BUILD_DIR}/taytres"
PROJECT_NAME="taytres"

# Prefer clang++ when available; override with CXX=...
if [[ -z "${CXX:-}" ]]; then
  if command -v clang++ &>/dev/null; then
    CXX="clang++"
  else
    CXX="g++"
  fi
fi

BUILD_TYPE="${BUILD_TYPE:-debug}"

usage() {
  cat <<EOF
Usage: $0 [debug|release|clean]

  (no args)  Build debug and run ${BIN#"${ROOT}/"}
  debug      Build with symbols only (no run)
  release    Optimized build (-O3, LTO) only (no run)
  clean      Remove ${BUILD_DIR}/
EOF
}

raylib_cflags() {
  if pkg-config --exists raylib 2>/dev/null; then
    pkg-config --cflags raylib
  else
    echo "-I/usr/include"
  fi
}

raylib_libs() {
  if pkg-config --exists raylib 2>/dev/null; then
    pkg-config --libs raylib
  else
    echo "-lraylib"
  fi
}

# --- warning / language flags (shared by compile & link for LTO) ---
WARN_CXXFLAGS=(
  -std=c++23
  -Wall
  -Wextra
  -Wpedantic
  -Wshadow
  -Wformat=2
  -Wnull-dereference
  -Wdouble-promotion
  -Wimplicit-fallthrough
  -Wno-unused-parameter
  -fdiagnostics-color=always
  -fno-omit-frame-pointer
)

INCLUDE_CXXFLAGS=(
  -I"${SRC_DIR}"
  -I./include
)

# Raylib (system package)
mapfile -t RAYLIB_CFLAGS < <(raylib_cflags)
mapfile -t RAYLIB_LIBS < <(raylib_libs)

# Linux: raylib often pulls these at link time
PLATFORM_LIBS=(-lm -lpthread -ldl)

optflags_for_build_type() {
  case "$BUILD_TYPE" in
    debug)
      OPT_CXXFLAGS=(-Og -g3 -DDEBUG)
      OPT_LDFLAGS=(-g3)
      ;;
    release)
      OPT_CXXFLAGS=(-O3 -DNDEBUG -march=native -flto)
      OPT_LDFLAGS=(-O3 -march=native -flto)
      ;;
    *)
      echo "Unknown BUILD_TYPE: $BUILD_TYPE" >&2
      exit 1
      ;;
  esac
}

do_clean() {
  rm -rf "${BUILD_DIR}"
  echo "clean: removed ${BUILD_DIR}/"
}

do_build() {
  optflags_for_build_type

  mkdir -p "${BUILD_DIR}"

  mapfile -t SOURCES < <(find "${SRC_DIR}" -name '*.cpp' | sort)
  if [[ ${#SOURCES[@]} -eq 0 ]]; then
    echo "error: no .cpp files under ${SRC_DIR}/" >&2
    exit 1
  fi

  OBJECTS=()
  for src in "${SOURCES[@]}"; do
    base="$(basename "${src}" .cpp)"
    obj="${BUILD_DIR}/${base}.o"
    OBJECTS+=("${obj}")

    echo "  CXX ${src#"${ROOT}/"}"
    "${CXX}" \
      "${WARN_CXXFLAGS[@]}" \
      "${INCLUDE_CXXFLAGS[@]}" \
      "${RAYLIB_CFLAGS[@]}" \
      "${OPT_CXXFLAGS[@]}" \
      -MMD -MP \
      -c "${src}" \
      -o "${obj}"
  done

  echo "  LINK ${BIN#"${ROOT}/"}"
  "${CXX}" \
    "${WARN_CXXFLAGS[@]}" \
    "${OPT_LDFLAGS[@]}" \
    "${OBJECTS[@]}" \
    -o "${BIN}" \
    "${RAYLIB_LIBS[@]}" \
    "${PLATFORM_LIBS[@]}"

  echo ""
  echo "${PROJECT_NAME} (${BUILD_TYPE}) -> ${BIN#"${ROOT}/"}"
}

do_run() {
  echo "  RUN ${BIN#"${ROOT}/"}"
  exec "${BIN}" "$@"
}

if [[ $# -eq 0 ]]; then
  BUILD_TYPE=debug
  do_build
  do_run
fi

CMD="$1"
shift

case "${CMD}" in
  -h | --help | help)
    usage
    exit 0
    ;;
  clean)
    do_clean
    ;;
  debug)
    BUILD_TYPE=debug
    do_build
    ;;
  release)
    BUILD_TYPE=release
    do_build
    ;;
  *)
    echo "error: unknown command '${CMD}'" >&2
    usage >&2
    exit 1
    ;;
esac
