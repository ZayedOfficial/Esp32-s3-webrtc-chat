#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "mbedtls/pk.h"
#include "mbedtls/md.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/x509write_crt.h"

const unsigned char server_cert_pem[] = "";
const unsigned int server_cert_pem_len = 0;
const unsigned char server_key_pem[] = "";
const unsigned int server_key_pem_len = 0;

static unsigned char *rt_cert = NULL;
static unsigned int rt_cert_len = 0;
static unsigned char *rt_key = NULL;
static unsigned int rt_key_len = 0;

int generate_runtime_cert(const unsigned char **cert, unsigned int *cert_len, const unsigned char **key, unsigned int *key_len) {
    int ret = 0;
    mbedtls_pk_context pk;
    mbedtls_x509write_cert crt;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    mbedtls_pk_init(&pk);
    mbedtls_x509write_crt_init(&crt);
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);
    const char *pers = "cert";
    if ((ret = mbedtls_ctr_drbg_seed(&ctr_drbg, mbedtls_entropy_func, &entropy, (const unsigned char *)pers, strlen(pers))) != 0) goto cleanup;
    if ((ret = mbedtls_pk_setup(&pk, mbedtls_pk_info_from_type(MBEDTLS_PK_RSA))) != 0) goto cleanup;
    if ((ret = mbedtls_rsa_gen_key(mbedtls_pk_rsa(pk), mbedtls_ctr_drbg_random, &ctr_drbg, 2048, 65537)) != 0) goto cleanup;
    mbedtls_x509write_crt_set_md_alg(&crt, MBEDTLS_MD_SHA256);
    mbedtls_x509write_crt_set_subject_key(&crt, &pk);
    mbedtls_x509write_crt_set_issuer_key(&crt, &pk);
    mbedtls_x509write_crt_set_subject_name(&crt, "CN=ESP32S3-RTC");
    mbedtls_x509write_crt_set_issuer_name(&crt, "CN=ESP32S3-RTC");
    mbedtls_x509write_crt_set_version(&crt, MBEDTLS_X509_CRT_VERSION_3);
    mbedtls_x509write_crt_set_basic_constraints(&crt, 1, -1);
    mbedtls_x509write_crt_set_key_usage(&crt, MBEDTLS_X509_KU_KEY_ENCIPHERMENT | MBEDTLS_X509_KU_DIGITAL_SIGNATURE);
    const char *san = "DNS:ESP32S3-RTC,IP:192.168.4.1";
    mbedtls_x509write_crt_set_subject_alt_names(&crt, san);
    unsigned char out_cert[4096];
    unsigned char out_key[4096];
    if ((ret = mbedtls_pk_write_key_pem(&pk, out_key, sizeof(out_key))) != 0) goto cleanup;
    if ((ret = mbedtls_x509write_crt_pem(&crt, out_cert, sizeof(out_cert), mbedtls_ctr_drbg_random, &ctr_drbg)) != 0) goto cleanup;
    rt_key_len = strlen((char *)out_key);
    rt_cert_len = strlen((char *)out_cert);
    rt_key = (unsigned char *)malloc(rt_key_len + 1);
    rt_cert = (unsigned char *)malloc(rt_cert_len + 1);
    memcpy(rt_key, out_key, rt_key_len + 1);
    memcpy(rt_cert, out_cert, rt_cert_len + 1);
    *key = rt_key;
    *key_len = rt_key_len;
    *cert = rt_cert;
    *cert_len = rt_cert_len;
    ret = 0;
cleanup:
    mbedtls_x509write_crt_free(&crt);
    mbedtls_pk_free(&pk);
    mbedtls_ctr_drbg_free(&ctr_drbg);
    mbedtls_entropy_free(&entropy);
    return ret;
}