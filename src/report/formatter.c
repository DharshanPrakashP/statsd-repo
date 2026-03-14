#include "report/formatter.h"
#include <stdio.h>
#include <string.h>

const char *fmt_type_str(MetricType t)
{
    switch (t) {
    case METRIC_COUNTER: return "counter";
    case METRIC_GAUGE:   return "gauge";
    case METRIC_TIMER:   return "timer";
    default:             return "unknown";
    }
}

void fmt_print_plain(const AggResult *results, int count)
{
    if (count == 0) { printf("(no metrics)\n"); return; }
    printf("%-32s  %-8s  %6s  %12s  %10s  %10s\n",
           "name","type","count","sum","mean","rate/s");
    printf("%-32s  %-8s  %6s  %12s  %10s  %10s\n",
           "--------------------------------","--------",
           "------","------------","----------","----------");
    for (int i = 0; i < count; i++) {
        const AggResult *a = &results[i];
        printf("%-32s  %-8s  %6d  %12.4f  %10.4f  %10.4f\n",
               a->name, fmt_type_str(a->type),
               a->count, a->sum, a->mean, a->rate);
    }
}

void fmt_print_json(const AggResult *results, int count)
{
    /* TASK-3: Not implemented. Must print a JSON array.
     * Each object: "name","type","count","sum","mean","rate"
     * No trailing comma on the last object. */
    (void)results;
    (void)count;
    printf("[]\n");   /* stub — replace this entire body */
}

void fmt_print(const AggResult *results, int count, OutputFormat fmt)
{
    switch (fmt) {
    case FMT_JSON:  fmt_print_json(results, count);  break;
    default:        fmt_print_plain(results, count); break;
    }
}
