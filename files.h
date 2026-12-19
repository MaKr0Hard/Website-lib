#pragma once

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

const char not_found_str[] = "file not found"; //instead of cheching for NULL, check for this
char* not_found = (char *)not_found_str;

long fsize(FILE* fp) {
    if (fseek(fp, 0, SEEK_END) != 0) {
        return -1;
    }
    long size = ftell(fp);
    if (size < 0) return -2;
    if (fseek(fp, 0, SEEK_SET) != 0) return -3;
    return size;
}

char* file_contents(char* file_name) {
    FILE *fp = fopen(file_name, "r");

    if (fp == NULL) {
        perror("fopen");
        return not_found;
    }
    long size = fsize(fp);
    if (size < 0) {
        fclose(fp);
        return not_found;
    }

    char* buf = (char *)malloc((size_t)size + 1);
    if (buf == NULL) {
        perror("malloc");
        fclose(fp);
        return not_found;
    }

    size_t bytes_read = fread(buf, 1, (size_t)size, fp);
    if (bytes_read != (size_t)size) {
        free(buf);
        fclose(fp);
        return not_found;
    }

    buf[bytes_read] = '\0';

    fclose(fp);
    return buf;
}
