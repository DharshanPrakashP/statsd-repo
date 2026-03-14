#ifndef REPORT_FORMATTER_H
#define REPORT_FORMATTER_H

#include "metrics/aggregator.h"

typedef enum {
    FMT_PLAIN = 0,
    FMT_JSON
} OutputFormat;

const char *fmt_type_str(MetricType t);
void        fmt_print_plain(const AggResult *results, int count);
void        fmt_print_json(const AggResult *results, int count);
void        fmt_print(const AggResult *results, int count,
                      OutputFormat fmt);

#endif /* REPORT_FORMATTER_H */
