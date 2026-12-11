// avalanche.cpp -- Lật 1 bit input, đếm số bit output thay đổi
//   avalanche FILE [ALG]   (mặc định SHA3-256)

#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

// Khai báo hàm lấy từ thư viện
#if defined(_WIN32)
  #define NT_IMPORT extern "C" __declspec(dllimport)
#else
  #define NT_IMPORT extern "C"
#endif
NT_IMPORT int nt_digest(const char *alg, const unsigned char *msg, size_t len,
                        unsigned char *out, size_t *outlen);

// Đếm số bit khác nhau giữa hai digest
static int popdiff(const unsigned char *a, const unsigned char *b, size_t n) {
    int c = 0;
    for (size_t i = 0; i < n; i++)
        for (unsigned x = a[i] ^ b[i]; x; x &= x - 1) c++;
    return c;
}

int main(int argc, char **argv) {
    if (argc < 2) { std::fprintf(stderr, "usage: %s FILE [ALG]\n", argv[0]); return 2; }
    const char *alg = argc > 2 ? argv[2] : "SHA3-256";
    std::ifstream in(argv[1], std::ios::binary);
    std::vector<unsigned char> m((std::istreambuf_iterator<char>(in)), {});
    if (m.empty()) { std::fprintf(stderr, "empty or missing file\n"); return 1; }

    unsigned char h0[64], h1[64];
    size_t n0 = 32, n1 = 32;
    if (!nt_digest(alg, m.data(), m.size(), h0, &n0)) { std::fprintf(stderr, "bad alg\n"); return 1; }
    const int bits = (int)n0 * 8;
    auto show = [](const unsigned char *h, size_t n) { for (size_t i = 0; i < n; i++) std::printf("%02x", h[i]); };

    // Lật bit thấp nhất của byte đầu ("abc" -> "`bc")
    std::vector<unsigned char> m1 = m;
    m1[0] ^= 0x01;
    nt_digest(alg, m1.data(), m1.size(), h1, &n1);
    std::printf("%s original  (\"%.*s\"): ", alg, (int)m.size(), (const char *)m.data()); show(h0, n0); std::printf("\n");
    std::printf("%s 1-bit flip(\"%.*s\"): ", alg, (int)m1.size(), (const char *)m1.data()); show(h1, n1); std::printf("\n");
    std::printf("flipped output bits: %d / %d (%.1f%%)\n", popdiff(h0, h1, n0), bits, 100.0 * popdiff(h0, h1, n0) / bits);

    // Lật lần lượt từng bit input, tính trung bình
    int total = 0, mn = bits, mx = 0, trials = 0;
    for (size_t byte = 0; byte < m.size(); byte++)
        for (int bit = 0; bit < 8; bit++) {
            m1 = m; m1[byte] ^= (unsigned char)(1u << bit);
            n1 = n0; nt_digest(alg, m1.data(), m1.size(), h1, &n1);
            int d = popdiff(h0, h1, n0);
            total += d; mn = d < mn ? d : mn; mx = d > mx ? d : mx; trials++;
        }
    std::printf("over all %d single-bit flips: mean %.2f, min %d, max %d (ideal %d)\n",
                trials, (double)total / trials, mn, mx, bits / 2);
    return 0;
}
