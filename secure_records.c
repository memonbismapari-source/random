#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>

struct Record { char tag[4]; int length; int count; char payload[12]; };

static void print_hex(const unsigned char *data, size_t n) {
    for (size_t i = 0; i < n; ++i) printf("%02X", (unsigned)data[i]);
}

static int ProcessFile(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("Cannot open file"); return 1; }
    struct Record rec;
    size_t record_no = 0;
    int status = 0;
    for (;;) {
        size_t n = fread(&rec, 1, sizeof rec, fp);
        if (n == 0) {
            if (ferror(fp)) { perror("File read error"); status = 1; }
            break;
        }
        if (n != sizeof rec) {
            fprintf(stderr, "Incomplete record after %zu complete record(s)\n", record_no);
            status = 1;
            break;
        }
        ++record_no;
        if (rec.length < 0 || rec.length > (int)sizeof rec.payload ||
            rec.count <= 0 || rec.count > (int)sizeof rec.payload) {
            fprintf(stderr, "Record %zu: invalid length or count\n", record_no);
            status = 1;
            break;
        }
        int64_t size1 = (int64_t)rec.length + rec.count;
        int64_t size2 = (int64_t)rec.length - rec.count + 50;
        int64_t size3 = rec.length / rec.count;
        printf("Record %zu tag=", record_no);
        print_hex((const unsigned char *)rec.tag, sizeof rec.tag);
        printf(" length=%d count=%d payload=", rec.length, rec.count);
        print_hex((const unsigned char *)rec.payload, (size_t)rec.length);
        printf(" size1=%" PRId64 " size2=%" PRId64 " size3=%" PRId64 "\n",
               size1, size2, size3);
    }
    if (fclose(fp) == EOF) { perror("File close error"); status = 1; }
    return status;
}

int main(int argc, char **argv) {
    if (argc != 2 || !argv[1] || !argv[1][0]) {
        fprintf(stderr, "Usage: %s <binary-record-file>\n", argv[0]);
        return 2;
    }
    return ProcessFile(argv[1]);
}
