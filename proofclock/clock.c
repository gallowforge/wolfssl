#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t t = time(NULL);
    char   b[64];

    strftime(b, sizeof(b), "%Y-%m-%d %H:%M:%S UTC", gmtime(&t));
    printf("time() = %ld = %s\n", (long)t, b);
    return 0;
}
