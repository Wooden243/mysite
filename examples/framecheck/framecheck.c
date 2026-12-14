/* AI-assisted reconstruction of the lesson 5 reference, not the learner's original submission. */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

_Static_assert(CHAR_BIT == 8, "8-bit bytes required");
enum { MAX_BODY = 1024 };
enum header_status { HEADER_OK, HEADER_SHORT, HEADER_TOO_LARGE };

enum header_status parse_header(const unsigned char *data, size_t available,
                                size_t capacity, size_t *body_len)
{
    if (available < 2) return HEADER_SHORT;
    uint32_t length = ((uint32_t)data[0] << 8) | (uint32_t)data[1];
    if (length > MAX_BODY || length > capacity) return HEADER_TOO_LARGE;
    *body_len = (size_t)length;
    return HEADER_OK;
}

size_t count_zeros(const unsigned char *data, size_t len)
{
    size_t count = 0;
    for (size_t i = 0; i < len; i++) {
        if (data[i] == 0) count++;
    }
    return count;
}

int inspect_file(FILE *fp, size_t *body_len, size_t *zero_count)
{
    unsigned char header[2], body[MAX_BODY], extra;
    size_t n = fread(header, 1, sizeof header, fp);
    if (ferror(fp)) { fputs("ERR read header\n", stderr); return 1; }
    size_t len = 0;
    enum header_status status = parse_header(header, n, sizeof body, &len);
    if (status == HEADER_SHORT) { fputs("ERR short header\n", stderr); return 1; }
    if (status == HEADER_TOO_LARGE) { fputs("ERR length limit\n", stderr); return 1; }
    n = fread(body, 1, len, fp);
    if (ferror(fp)) { fputs("ERR read body\n", stderr); return 1; }
    if (n != len) { fputs("ERR short body\n", stderr); return 1; }
    n = fread(&extra, 1, 1, fp);
    if (ferror(fp)) { fputs("ERR read tail\n", stderr); return 1; }
    if (n != 0) { fputs("ERR trailing data\n", stderr); return 1; }
    if (!feof(fp)) { fputs("ERR unknown end\n", stderr); return 1; }
    *body_len = len;
    *zero_count = count_zeros(body, len);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) { fputs("ERR usage: framecheck PATH\n", stderr); return 1; }
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) { fputs("ERR open file\n", stderr); return 1; }
    size_t len = 0, zeros = 0;
    int result = inspect_file(fp, &len, &zeros);
    if (fclose(fp) != 0) { fputs("ERR close file\n", stderr); result = 1; }
    if (result != 0) return 1;
    printf("OK %zu %zu\n", len, zeros);
    return 0;
}
