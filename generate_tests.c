#include <stdio.h>
#include <string.h>
#include <limits.h>

struct Record {
    char tag[4];
    int length;
    int count;
    char payload[12];
};

static int write_records(const char *name, int length, int count, int number) {
    FILE *fp = fopen(name, "wb");
    if (!fp) { perror(name); return 1; }
    struct Record r = {{'T','E','S','T'}, 0, 0,
                       {'H','e','l','l','o','!','0','1','2','3','4','5'}};
    r.length = length;
    r.count = count;
    int failed = 0;
    for (int i = 0; i < number; ++i) {
        if (fwrite(&r, sizeof r, 1, fp) != 1) {
            perror("write"); failed = 1; break;
        }
    }
    if (fclose(fp) == EOF) { perror("close"); failed = 1; }
    return failed;
}

static int write_partial(void) {
    FILE *fp = fopen("partial.bin", "wb");
    if (!fp) { perror("partial.bin"); return 1; }
    const unsigned char bytes[] = {0x54, 0x45, 0x53};
    int failed = fwrite(bytes, 1, sizeof bytes, fp) != sizeof bytes;
    if (fclose(fp) == EOF) failed = 1;
    return failed;
}

int main(void) {
    int failed = 0;
    failed |= write_records("valid.bin", 5, 2, 1);
    failed |= write_records("length_zero.bin", 0, 1, 1);
    failed |= write_records("length_max.bin", 12, 12, 1);
    failed |= write_records("length_negative.bin", -1, 1, 1);
    failed |= write_records("length_too_large.bin", 13, 1, 1);
    failed |= write_records("count_zero.bin", 5, 0, 1);
    failed |= write_records("count_negative.bin", 5, -1, 1);
    failed |= write_records("count_too_large.bin", 5, 13, 1);
    failed |= write_records("extreme_int.bin", INT_MIN, -1, 1);
    failed |= write_records("two_records.bin", 5, 2, 2);
    failed |= write_records("hundred_records.bin", 5, 2, 100);
    failed |= write_records("empty.bin", 5, 2, 0);
    failed |= write_partial();
    if (!failed) puts("Generated 13 binary test files successfully.");
    return failed ? 1 : 0;
}
