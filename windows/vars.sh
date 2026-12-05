# This file must be used with "source vars.sh"
if [ "${BASH_SOURCE-}" = "$0" ]; then
  echo "You must 'source' this script: source $0" >&2
  exit 1
fi
if [ "$MKXP_PREFIX" ]; then
  echo "Already done" >&2
  return
fi

MKXP_ENVDIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
MKXP_MSYS="$(echo $MSYSTEM | tr '[:upper:]' '[:lower:]')"

export MKXP_PREFIX="${MKXP_ENVDIR}/build-${MKXP_MSYS}"
export PKG_CONFIG_PATH="${MKXP_PREFIX}/lib/pkgconfig"
export CMAKE_PREFIX_PATH="${MKXP_PREFIX}"

if [ $MKXP_MSYS = "mingw64" ]; then
  MKXP_RUBY_PREFIX="x64-msvcrt"
elif [ $MKXP_MSYS = "mingw32" ]; then
  MKXP_RUBY_PREFIX="msvcrt"
elif [ $MKXP_MSYS = "ucrt64" ]; then
  MKXP_RUBY_PREFIX="x64-ucrt"
elif [ $MKXP_MSYS = "clang64" ]; then
  MKXP_RUBY_PREFIX="x64-ucrt"
elif [ $MKXP_MSYS = "clang32" ]; then
  MKXP_RUBY_PREFIX="ucrt"
elif [ $MKXP_MSYS = "clangarm64" ]; then
  MKXP_RUBY_PREFIX="x64-ucrt"
fi
export MKXP_RUBY_PREFIX
