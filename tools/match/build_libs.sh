#!/bin/bash
# Build the third-party code of BTD5 (Android 4.8) the way the game's copies were built, then name it with libfind.py.
#   build_libs.sh SRC [OUT]
# SRC holds the unpacked public sources: openssl-OpenSSL_1_0_2n, curl-curl-7_57_0, lua-5.3.2, zlib-1.2.8, zlib-1.2.3 (its minizip),
# libpng-1.6.17, libjpeg-libjpeg-9a (IJG 9a), boost_1_63_0 and ticpp (from wxformbuilder 3.1.59, patched by ticpp_mc.py).
# Needs BTD5_NDK (r25b), MC_NDK (r13b), BTD5_SO, autoconf and libtool. What the binary shows of each build:
#   openssl                   r25b clang, the game's flags without -fvisibility=hidden (it is also in the binary's compiler string)
#   curl                      r25b clang -Os, without -fomit-frame-pointer
#   libpng, ticpp, minizip    r25b clang, the game's flags
#   lua                       GCC 4.9 (r13b) -O2, POSIX, compat 5.2
#   zlib, libjpeg             GCC 4.9 -O0
#   boost                     r13b clang 3.8 -O2; thread, filesystem and system without -fvisibility=hidden
#   libc++, libc++abi, libunwind, builtins    prebuilt in r25b
set -e
S=$(cd "$1" && pwd); O=${2:-/tmp/btd5libs}; HERE=$(cd "$(dirname "$0")" && pwd)
T=$BTD5_NDK/toolchains/llvm/prebuilt/linux-x86_64; N=$MC_NDK; G=$N/toolchains/aarch64-linux-android-4.9/prebuilt/linux-x86_64
COMMON="-g -fPIC -ffunction-sections -fdata-sections -fvisibility=hidden -fno-strict-aliasing -fstack-protector -funwind-tables -w"
GAME="$T/bin/clang --target=aarch64-none-linux-android21 -O3 -fomit-frame-pointer $COMMON -DNDEBUG"
GAMEXX="$GAME -std=c++11 -isystem $S/boost_1_63_0 -I$S/ticpp -DTIXML_USE_TICPP"
GCC="$G/bin/aarch64-linux-android-gcc --sysroot=$N/platforms/android-21/arch-arm64 -fpic -w"
STL=$N/sources/cxx-stl
OLD="$N/toolchains/llvm/prebuilt/linux-x86_64/bin/clang -target aarch64-none-linux-android -gcc-toolchain $G --sysroot=$N/platforms/android-21/arch-arm64 -fpic -ffunction-sections -funwind-tables -fstack-protector -DNDEBUG -fno-strict-aliasing -w -isystem $STL/llvm-libc++/include -isystem $STL/llvm-libc++abi/include -isystem $N/sources/android/support/include -std=c++11 -I$S/boost_1_63_0 -O2 -DBOOST_THREAD_BUILD_LIB=1"
job() { mkdir -p "$O/$1"; for f in $3; do [ -f "$f" ] && echo "$2 -c $f -o $O/$1/$(echo "${f#$S/}" | tr / _).o"; done; }

[ -f "$S/libpng-1.6.17/pnglibconf.h" ] || cp "$S/libpng-1.6.17/scripts/pnglibconf.h.prebuilt" "$S/libpng-1.6.17/pnglibconf.h"
[ -f "$S/libjpeg-libjpeg-9a/jconfig.h" ] || cp "$S/libjpeg-libjpeg-9a/jconfig.txt" "$S/libjpeg-libjpeg-9a/jconfig.h"
B=$S/boost_1_63_0/libs
{
  job lua "$GCC -O2 -DLUA_USE_POSIX -DLUA_COMPAT_5_2" "$S/lua-5.3.2/*.c"
  job zlib "$GCC -O0" "$S/zlib-1.2.8/*.c"
  job jpeg "$GCC -O0" "$(ls "$S"/libjpeg-libjpeg-9a/j*.c | grep -v 'jmem\(dos\|mac\|ansi\|name\)')"
  job png "$GAME -I$S/zlib-1.2.8 -DPNG_ARM_NEON_OPT=0" "$S/libpng-1.6.17/png*.c"
  job minizip "$GAME -I$S/zlib-1.2.8" "$(echo "$S"/zlib-1.2.3/contrib/minizip/{ioapi,unzip,zip}.c)"
  job ticpp "$GAMEXX" "$S/ticpp/*.cpp"
  job boost "$OLD -fvisibility=hidden" "$(echo "$B"/{system,chrono,date_time,regex,filesystem,thread}/src/*.cpp "$B"/date_time/src/gregorian/*.cpp "$B"/thread/src/pthread/*.cpp)"
  job boost_visible "$OLD" "$(echo "$B"/{system,chrono,filesystem,thread}/src/*.cpp "$B"/thread/src/pthread/*.cpp)"
  job boost_game "$GAMEXX" "$(echo "$B"/{system,chrono,date_time,regex,filesystem,thread}/src/*.cpp "$B"/date_time/src/gregorian/*.cpp "$B"/thread/src/pthread/*.cpp)"
} > "$O.jobs"
xargs -P8 -d '\n' -n1 sh -c < "$O.jobs" 2>"$O.log" || true

export PATH=$T/bin:$PATH ANDROID_DEV=
AT="CC=aarch64-linux-android21-clang RANLIB=llvm-ranlib"; X=$S/openssl-OpenSSL_1_0_2n
if [ ! -f "$X/libssl.a" ]; then
  (cd "$X" && sed -i 's/gcc:-mandroid -I/gcc:-I/' Configure && perl ./Configure android threads no-shared &&
   sed -i "s/^\(CFLAG= .*-Wall\).*/\1 ${COMMON/-fvisibility=hidden /}/" Makefile &&
   make -j8 $AT AR="llvm-ar r" build_crypto build_ssl build_engines) > "$O.openssl.log" 2>&1
fi
C=$S/curl-curl-7_57_0
if [ ! -f "$C/lib/.libs/libcurl.a" ]; then
  (cd "$C" && sed -i 's/-DEV//' include/curl/curlver.h && ./buildconf &&
   ./configure --host=aarch64-unknown-linux-android $AT AR=llvm-ar CFLAGS="-Os $COMMON" CPPFLAGS="-I$X/include" LDFLAGS="-L$X" \
     LIBS=-ldl --with-ssl --disable-shared --enable-static && make -C lib -j8) > "$O.curl.log" 2>&1
fi
P=$T/sysroot/usr/lib/aarch64-linux-android
for x in "cxx $P/libc++_static.a" "abi $P/libc++abi.a" "unwind $(find "$T/lib64/clang" -path '*aarch64/libunwind.a')" \
         "builtins $(find "$T/lib64/clang" -name libclang_rt.builtins-aarch64-android.a)"; do
  set -- $x; mkdir -p "$O/$1"; (cd "$O/$1" && llvm-ar x "$2")
done
python3 "$HERE/libfind.py" --game btd5 --out "$HERE/../../btd5/symbols/android-4.8/library.csv" libcrypto="$X/crypto" libssl="$X/ssl" \
  engines="$X/engines" libcurl="$C/lib" libcxx="$O/cxx" libcxxabi="$O/abi" libunwind="$O/unwind" builtins="$O/builtins" lua="$O/lua" \
  zlib="$O/zlib" libjpeg="$O/jpeg" libpng="$O/png" minizip="$O/minizip" ticpp="$O/ticpp" \
  boost="$O/boost" boost="$O/boost_visible" boost="$O/boost_game"
