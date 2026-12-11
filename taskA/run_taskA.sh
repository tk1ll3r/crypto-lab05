#!/usr/bin/env bash
# run_taskA.sh -- build and run every Task A step (A1..A5, Checkpoint A); logs go to taskA/
set -u
cd "$(dirname "$0")/.."            # lab05/
L=taskA; B=bin/hashcli
hr(){ printf '\n========== %s ==========\n' "$*"; }

{
hr "Environment"; uname -srm; g++ --version | head -1; cmake --version | head -1; openssl version
openssl list -digest-algorithms | grep -iE 'sha2|sha3|shake' | head
} 2>&1 | tee $L/A0_env.txt

{
hr "A1 - openssl dgst warm-up"
printf abc > $L/abc.txt; xxd $L/abc.txt
openssl dgst -sha256     $L/abc.txt
openssl dgst -sha3-256   $L/abc.txt
openssl dgst -sha512-256 $L/abc.txt
openssl dgst -shake128   $L/abc.txt      # OpenSSL 3.0: default 16-byte output (-xoflen needs >= 3.2)
openssl dgst -shake256   $L/abc.txt      # default 32-byte output
sha256sum $L/abc.txt
} 2>&1 | tee $L/A1_openssl_cli.txt

{
hr "A4 - CMake configure + build"
rm -rf build bin
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -- VERBOSE=1
hr "build/bin"; ls -l build/bin
hr "exported symbols (nm -D --defined-only | grep nt_)"; nm -D --defined-only bin/libnt_hash.so | grep nt_
hr "ldd hashcli"; ldd bin/hashcli | grep -E 'nt_hash|crypto'
hr "ldd libnt_hash.so"; ldd bin/libnt_hash.so | grep crypto
hr "file"; file bin/*
} 2>&1 | tee $L/A2_build.txt

{
hr "A5 - test vectors (input \"abc\")"
for a in SHA224 SHA256 SHA384 SHA512 SHA512-256 SHA3-224 SHA3-256 SHA3-384 SHA3-512; do printf '%-11s ' $a; $B $a -s abc; done
printf '%-11s ' SHAKE128; $B SHAKE128 -s abc -l 16
printf '%-11s ' SHAKE256; $B SHAKE256 -s abc -l 64
hr "empty string"
for a in SHA256 SHA3-256; do printf '%-11s ' $a; $B $a -s ""; done
hr "file mode vs openssl dgst"
$B SHA3-256 -f $L/abc.txt ; openssl dgst -sha3-256 $L/abc.txt
$B SHA256   -f $L/abc.txt ; openssl dgst -sha256   $L/abc.txt
hr "one-million-a message (FIPS examples)"
python3 -c "print('a'*10**6,end='')" > $L/m.txt; ls -l $L/m.txt
printf '%-9s ' SHA256;   $B SHA256   -f $L/m.txt
echo "   FIPS:  cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"
printf '%-9s ' SHA3-256; $B SHA3-256 -f $L/m.txt
echo "   FIPS:  5c8875ae474a3634ba4fd55ec85bffd661f32aca75c6d699d0cdcb6c115891c1"
hr "error cases"
$B MD99 -s x ; echo "exit status $?"
$B SHA256 -f /nonexistent ; echo "exit status $?"
$B ; echo "exit status $?"
} 2>&1 | tee $L/A3_hashcli.txt

{
hr "A5 - speed (64 MiB buffer), 3 runs each"
for a in SHA256 SHA512 SHA512-256 SHA3-256 SHA3-512 SHAKE128 SHAKE256; do
  for r in 1 2 3; do $B $a --bench | cut -c1-30; done
done
hr "CPU SHA extensions?"; grep -o -m1 -w 'sha_ni' /proc/cpuinfo || echo "no sha_ni flag"
grep -m1 'model name' /proc/cpuinfo
} 2>&1 | tee $L/A3_speed.txt

{
hr "Checkpoint A(3) - avalanche"
bin/avalanche $L/abc.txt SHA3-256
bin/avalanche $L/abc.txt SHA256
} 2>&1 | tee $L/A4_avalanche.txt
