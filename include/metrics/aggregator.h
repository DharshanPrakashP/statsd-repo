#ifndef METRICS_AGGREGATOR_H
#define METRICS_AGGREGATOR_H

#include "metrics/store.h"

typedef struct {
    char       name[STORE_NAME_MAX];
    MetricType type;
    double     sum;
    double     mean;
    double     rate;
    double     min;
    double     max;
    int        count;
} AggResult;

int    aggregator_compute(const MetricStore *s, double window_sec,
                          AggResult *out);
double aggregator_counter_inc(MetricStore *s, const char *name,
                              double delta);
double aggregator_gauge_set(MetricStore *s, const char *name,
                            double value);
int    aggregator_timer_record(MetricStore *s, const char *name,
                               double ms);

#endif /* METRICS_AGGREGATOR_H */
