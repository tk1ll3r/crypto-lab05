# Lab 05 – Task A: SHA-2 / SHA-3 với OpenSSL

Thư viện hash `libnt_hash.so` (Windows: `nt_hash.dll`) viết bằng C++ trên OpenSSL 3 EVP, kèm chương trình dòng lệnh `hashcli`.
Hỗ trợ SHA-224/256/384/512, SHA-512/256, SHA3-224/256/384/512, SHAKE128/256.

## Cấu trúc
```
src/nt_hash.cpp     thư viện (export nt_digest, nt_digest_file, nt_openssl_version)
src/hashcli.cpp     chương trình dòng lệnh
src/avalanche.cpp   thí nghiệm avalanche
CMakeLists.txt
taskA/              script chạy toàn bộ Task A + log kết quả
```

## Build (Linux)
Cần `g++`, `cmake >= 3.16`, `libssl-dev` (OpenSSL 3.x).
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build          # -> bin/libnt_hash.so, bin/hashcli
```
Windows: thêm `-DOPENSSL_ROOT_DIR="C:/Program Files/OpenSSL-Win64"` khi configure.

## Sử dụng
```bash
bin/hashcli SHA256   -s abc
bin/hashcli SHA3-256 -f file.txt
bin/hashcli SHAKE128 -s abc -l 16
bin/hashcli SHA256   --bench
```

## Kết quả
| Input "abc" | Digest | MB/s* |
|---|---|---|
| SHA-256 | `ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad` | ~1700–2100 |
| SHA-512/256 | `53048e2681941ef99b2e29b76b4c7dabe4c2d0c634fc6d46e0e2f13107e7af23` | ~930 |
| SHA3-256 | `3a985da74fe225b2045c172d6bd390bd855f086e3e9d525b46bfe24511431532` | ~635 |
| SHAKE128 (16 B) | `5881092dd818bf5cf8a3ddb793fbcba7` | ~770 |

\* Ubuntu 24.04, OpenSSL 3.0.13, Intel Core 5 210H (có SHA-NI).

Tất cả khớp test vector FIPS 180-4 / FIPS 202. Avalanche: lật 1 bit input làm thay đổi trung bình ~128/256 bit output.

Chạy lại toàn bộ và ghi log: `./taskA/run_taskA.sh`
