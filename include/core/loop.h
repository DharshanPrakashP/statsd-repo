#ifndef CORE_LOOP_H
#define CORE_LOOP_H

#include "metrics/store.h"
#include "report/formatter.h"

typedef struct {
    int          flush_interval;
    int          max_ticks;
    OutputFormat fmt;
    int          port;
    char         host[64];
} LoopConfig;

int loop_run(MetricStore *store, const LoopConfig *cfg);
int loop_parse_line(const char *line,
                    char *name_out, int name_cap,
                    double *value_out,
                    MetricType *type_out);

#endif /* CORE_LOOP_H */
