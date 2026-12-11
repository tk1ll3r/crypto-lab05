// nt_hash.cpp -- Thư viện hash SHA-2/SHA-3/SHAKE dùng OpenSSL 3 (build ra .so / .dll)

// Macro export hàm ra ngoài thư viện, extern "C" giữ nguyên tên hàm
#if defined(_WIN32)
  #define NT_API extern "C" __declspec(dllexport)
#else
  #define NT_API extern "C" __attribute__((visibility("default")))
#endif

#include <openssl/opensslv.h>
#include <openssl/evp.h>
#include <openssl/crypto.h>
#include <cstddef>
#include <cstdio>

#if OPENSSL_VERSION_MAJOR < 3
  #error "Cần OpenSSL 3.0 trở lên"
#endif

// Lấy kết quả: SHAKE (XOF) theo độ dài yêu cầu, SHA-2/SHA-3 độ dài cố định
static int finish(EVP_MD_CTX *ctx, const EVP_MD *md, unsigned char *out, size_t *outlen) {
    if (EVP_MD_get_flags(md) & EVP_MD_FLAG_XOF)
        return EVP_DigestFinalXOF(ctx, out, *outlen);
    unsigned int n = 0;
    int ok = EVP_DigestFinal_ex(ctx, out, &n);
    *outlen = n;
    return ok;
}

// Hash một chuỗi byte. Trả về 1 nếu thành công, 0 nếu lỗi
NT_API int nt_digest(const char *alg, const unsigned char *msg, size_t len,
                     unsigned char *out, size_t *outlen) {
    EVP_MD *md = EVP_MD_fetch(nullptr, alg, nullptr);   // tìm thuật toán theo tên
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    int ok = md && ctx
          && EVP_DigestInit_ex(ctx, md, nullptr)        // Init
          && EVP_DigestUpdate(ctx, msg, len)            // Update
          && finish(ctx, md, out, outlen);              // Final
    EVP_MD_CTX_free(ctx);
    EVP_MD_free(md);
    return ok;
}

// Hash một file, đọc từng khối 64 KB
NT_API int nt_digest_file(const char *alg, const char *path,
                          unsigned char *out, size_t *outlen) {
    FILE *f = std::fopen(path, "rb");
    if (!f) return 0;
    EVP_MD *md = EVP_MD_fetch(nullptr, alg, nullptr);
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    int ok = md && ctx && EVP_DigestInit_ex(ctx, md, nullptr);
    static thread_local unsigned char buf[1 << 16];
    size_t n;
    while (ok && (n = std::fread(buf, 1, sizeof buf, f)) > 0)
        ok = EVP_DigestUpdate(ctx, buf, n);
    ok = ok && !std::ferror(f) && finish(ctx, md, out, outlen);
    std::fclose(f);
    EVP_MD_CTX_free(ctx);
    EVP_MD_free(md);
    return ok;
}

// Phiên bản OpenSSL đang dùng
NT_API const char *nt_openssl_version(void) { return OpenSSL_version(OPENSSL_VERSION); }
