#include "metrics/aggregator.h"
#include <string.h>

int aggregator_compute(const MetricStore *s, double window_sec,
                       AggResult *out)
{
    int n = store_count(s);
    for (int i = 0; i < n; i++) {
        const Metric *m = &s->entries[i];
        AggResult    *a = &out[i];
        strncpy(a->name, m->name, STORE_NAME_MAX - 1);
        a->name[STORE_NAME_MAX - 1] = '\0';
        a->type  = m->type;
        a->sum   = m->value;
        a->count = m->count;
        a->min   = m->value;
        a->max   = m->value;
        a->mean  = (m->count > 0) ? m->value / m->count : 0.0;
        a->rate  = (window_sec > 0.0) ? m->value / window_sec : 0.0;
    }
    return n;
}

double aggregator_counter_inc(MetricStore *s, const char *name,
                              double delta)
{
    if (delta < 0.0)
        delta = 0.0;
    if (store_update(s, name, METRIC_COUNTER, delta) != 0)
        return -1.0;
    const Metric *m = store_find(s, name);
    return m ? m->value : -1.0;
}

double aggregator_gauge_set(MetricStore *s, const char *name,
                            double value)
{
    /* BUG task-6: negative values must be clamped to 0.0 — clamp missing */
    if (store_update(s, name, METRIC_GAUGE, value) != 0)
        return -1.0;
    const Metric *m = store_find(s, name);
    return m ? m->value : -1.0;
}

int aggregator_timer_record(MetricStore *s, const char *name,
                            double ms)
{
    if (ms < 0.0) ms = 0.0;
    return store_update(s, name, METRIC_TIMER, ms);
}
