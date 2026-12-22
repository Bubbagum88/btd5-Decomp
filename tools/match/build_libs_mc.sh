#!/bin/sh
# Build Monkey City's third-party code the way the game's copies were built, then
# name it with libfind.py. Needs MC_NDK (android-ndk-r13b), MC_SO, and in $1 the
# unpacked openssl-1.0.2n, boost_1_63_0 and libpng-1.6.17/zlib-1.2.8 sources, and ticpp
# (TinyXML++, the ticpp/tinyxml/tinystr files in Ubuntu's wxformbuilder 3.1.59 source).
#   openssl  GCC 4.9, flags from the "compiler:" string in the binary
#   boost    clang 3.8 -O2      libpng, ticpp  clang 3.8 -O3
set -e
SRC=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); N=$MC_NDK; OUT=${2:-/tmp/mclibs}
GCCROOT=$N/toolchains/aarch64-linux-android-4.9/prebuilt/linux-x86_64
SYS=$N/platforms/android-21/arch-arm64; STL=$N/sources/cxx-stl
CC="$N/toolchains/llvm/prebuilt/linux-x86_64/bin/clang -target aarch64-none-linux-android -gcc-toolchain $GCCROOT --sysroot=$SYS -fpic -ffunction-sections -funwind-tables -fstack-protector -DNDEBUG -fno-strict-aliasing -w"
CXX="-isystem $STL/llvm-libc++/include -isystem $STL/llvm-libc++abi/include -isystem $N/sources/android/support/include -std=c++11 -fvisibility=hidden -I$SRC/boost_1_63_0"
mkdir -p "$OUT/cxx" "$OUT/abi" "$OUT/gcc" "$OUT/boost" "$OUT/png" "$OUT/inst" "$OUT/ticpp"
AR=$GCCROOT/bin/aarch64-linux-android-ar
(cd "$OUT/cxx" && "$AR" x "$STL/llvm-libc++/libs/arm64-v8a/libc++_static.a")
(cd "$OUT/abi" && "$AR" x "$STL/llvm-libc++/libs/arm64-v8a/libc++abi.a")
(cd "$OUT/gcc" && "$AR" x "$(find "$GCCROOT/lib" -name libgcc.a | head -1)")
[ -f "$SRC/libpng-1.6.17/pnglibconf.h" ] || cp "$SRC/libpng-1.6.17/scripts/pnglibconf.h.prebuilt" "$SRC/libpng-1.6.17/pnglibconf.h"
{
  for f in "$SRC"/boost_1_63_0/libs/system/src/*.cpp "$SRC"/boost_1_63_0/libs/chrono/src/*.cpp \
           "$SRC"/boost_1_63_0/libs/date_time/src/gregorian/*.cpp "$SRC"/boost_1_63_0/libs/regex/src/*.cpp \
           "$SRC"/boost_1_63_0/libs/filesystem/src/*.cpp "$SRC"/boost_1_63_0/libs/thread/src/*.cpp \
           "$SRC"/boost_1_63_0/libs/thread/src/pthread/*.cpp; do
    echo "$CC $CXX -O2 -DBOOST_THREAD_BUILD_LIB=1 -c $f -o $OUT/boost/$(echo "${f#$SRC/}" | tr / _).o"
  done
  for f in "$SRC"/libpng-1.6.17/*.c; do
    echo "$CC -O3 -I$SRC/zlib-1.2.8 -DPNG_ARM_NEON_OPT=0 -c $f -o $OUT/png/$(basename "$f").o"
  done
  for f in "$SRC"/ticpp/*.cpp; do
    echo "$CC $CXX -O3 -DTIXML_USE_TICPP -I$SRC/ticpp -c $f -o $OUT/ticpp/$(basename "$f").o"
  done
  echo "$CC $CXX -O3 -c $HERE/mc/lib/instances.cpp -o $OUT/inst/O3.o"
} | xargs -P4 -d '\n' -n1 sh -c 2>"$OUT/errors.log" || true   # example mains do not build
if [ ! -f "$SRC/openssl-1.0.2n/libssl.a" ]; then
  (cd "$SRC/openssl-1.0.2n" && export ANDROID_DEV=$SYS/usr PATH=$GCCROOT/bin:$PATH &&
   perl ./Configure android threads no-shared --cross-compile-prefix=aarch64-linux-android- &&
   make -j4 CC="aarch64-linux-android-gcc --sysroot=$SYS" build_crypto build_ssl) >"$OUT/openssl.log" 2>&1 || true
fi
python3 "$HERE/libfind.py" --game mc --out "$HERE/../../monkey-city/symbols/android-1.13/library.csv" \
  libcxx="$OUT/cxx" libcxxabi="$OUT/abi" libgcc="$OUT/gcc" libcrypto="$SRC/openssl-1.0.2n/crypto" \
  libssl="$SRC/openssl-1.0.2n/ssl" boost="$OUT/boost" libpng="$OUT/png" ticpp="$OUT/ticpp" templates="$OUT/inst"
