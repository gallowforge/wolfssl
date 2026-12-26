/* With a clock after the end date: does a date flag on the load alone help? */
#include <wolfssl/options.h>
#include <wolfssl/ssl.h>
#include <stdio.h>
#include <time.h>

int main(int argc, char** argv)
{
    static unsigned char buf[8192];
    WOLFSSL_CERT_MANAGER* cm;
    FILE*  f = fopen(argc > 1 ? argv[1] : "", "rb");
    long   n;
    time_t t = time(NULL);

    if (f == NULL)
        return 2;
    n = (long)fread(buf, 1, sizeof(buf), f);
    fclose(f);
    wolfSSL_Init();
    printf("time() = %s", asctime(gmtime(&t)));
    cm = wolfSSL_CertManagerNew();
    printf("load, default flags:      %d\n", wolfSSL_CertManagerLoadCABuffer(
        cm, buf, n, WOLFSSL_FILETYPE_ASN1));
    wolfSSL_CertManagerFree(cm);
    cm = wolfSSL_CertManagerNew();
    printf("load, DATE_ERR_OKAY:      %d\n", wolfSSL_CertManagerLoadCABuffer_ex(
        cm, buf, n, WOLFSSL_FILETYPE_ASN1, 0, WOLFSSL_LOAD_FLAG_DATE_ERR_OKAY));
    printf("verify after that load:   %d\n", wolfSSL_CertManagerVerifyBuffer(
        cm, buf, n, WOLFSSL_FILETYPE_ASN1));
    wolfSSL_CertManagerFree(cm);
    wolfSSL_Cleanup();
    return 0;
}
