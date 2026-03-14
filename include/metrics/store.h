#ifndef METRICS_STORE_H
#define METRICS_STORE_H

#include <time.h>

#define STORE_MAX_METRICS 256
#define STORE_NAME_MAX     64

typedef enum {
    METRIC_COUNTER = 0,
    METRIC_GAUGE,
    METRIC_TIMER
} MetricType;

typedef struct {
    char       name[STORE_NAME_MAX];
    MetricType type;
    double     value;
    time_t     last_update;
    int        count;
} Metric;

typedef struct {
    Metric entries[STORE_MAX_METRICS];
    int    size;
} MetricStore;

void          store_init(MetricStore *s);
int           store_update(MetricStore *s, const char *name,
                           MetricType type, double value);
const Metric *store_find(const MetricStore *s, const char *name);
int           store_count(const MetricStore *s);

#endif /* METRICS_STORE_H */
