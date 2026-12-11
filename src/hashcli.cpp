// hashcli.cpp -- Chương trình dòng lệnh gọi thư viện nt_hash
//   hashcli ALG -s "chuỗi" | -f file | --bench   [-l N: số byte cho SHAKE]

#include <cstddef>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

// Khai báo hàm lấy từ thư viện
#if defined(_WIN32)
  #define NT_IMPORT extern "C" __declspec(dllimport)
#else
  #define NT_IMPORT extern "C"
#endif
NT_IMPORT int nt_digest(const char *alg, const unsigned char *msg, size_t len,
                        unsigned char *out, size_t *outlen);
NT_IMPORT int nt_digest_file(const char *alg, const char *path,
                             unsigned char *out, size_t *outlen);

static void hex(const unsigned char *p, size_t n) {
    for (size_t i = 0; i < n; i++) std::printf("%02x", p[i]);
    std::printf("\n");
}

int main(int argc, char **argv) {
    if (argc < 3) {
        std::fprintf(stderr, "usage: %s ALG (-s TEXT | -f FILE | --bench) [-l OUTLEN]\n", argv[0]);
        return 2;
    }
    const char *alg = argv[1];
    size_t outlen = 32;
    for (int i = 2; i + 1 < argc; i++)
        if (!std::strcmp(argv[i], "-l")) outlen = std::strtoul(argv[i + 1], nullptr, 10);
    std::vector<unsigned char> out(outlen > 64 ? outlen : 64);
    int ok = 0;

    if (!std::strcmp(argv[2], "-s") && argc > 3) {              // hash chuỗi
        ok = nt_digest(alg, (const unsigned char *)argv[3], std::strlen(argv[3]), out.data(), &outlen);
    } else if (!std::strcmp(argv[2], "-f") && argc > 3) {       // hash file
        ok = nt_digest_file(alg, argv[3], out.data(), &outlen);
    } else if (!std::strcmp(argv[2], "--bench")) {              // đo tốc độ trên 64 MiB
        std::vector<unsigned char> buf(64u << 20, 0xA5);
        auto t0 = std::chrono::steady_clock::now();
        ok = nt_digest(alg, buf.data(), buf.size(), out.data(), &outlen);
        double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("%-11s %8.1f MB/s   ", alg, 64.0 / s);
    }
    if (!ok) { std::fprintf(stderr, "error: unknown algorithm or I/O failure\n"); return 1; }
    hex(out.data(), outlen);
    return 0;
}
