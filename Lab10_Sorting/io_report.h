#ifndef IO_REPORT_H
#define IO_REPORT_H

#include "types.h"

int* read_data_from_file(const char *filename, int *n);

void print_and_save_report(const char *report_filename, int n, const SortStats results[], int count);

#endif
