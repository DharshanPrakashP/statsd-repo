#include "core/loop.h"
#include "net/listener.h"
#include "metrics/aggregator.h"
#include "report/formatter.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int loop_parse_line(const char *line,
                    char *name_out, int name_cap,
                    double *value_out, MetricType *type_out)
{
    if (!line || !name_out || !value_out || !type_out) return -1;
    const char *colon = strchr(line, ':');
    if (!colon) return -1;
    int nlen = (int)(colon - line);
    if (nlen <= 0 || nlen >= name_cap) return -1;
    strncpy(name_out, line, nlen);
    name_out[nlen] = '\0';
    const char *pipe = strchr(colon + 1, '|');
    if (!pipe) return -1;
    char vbuf[64];
    int  vlen = (int)(pipe - (colon + 1));
    if (vlen <= 0 || vlen >= (int)sizeof(vbuf)) return -1;
    strncpy(vbuf, colon + 1, vlen);
    vbuf[vlen] = '\0';
    char *end;
    *value_out = strtod(vbuf, &end);
    if (*end != '\0') return -1;
    const char *t = pipe + 1;
    if      (strcmp(t, "c")  == 0) *type_out = METRIC_COUNTER;
    else if (strcmp(t, "g")  == 0) *type_out = METRIC_GAUGE;
    else if (strcmp(t, "ms") == 0) *type_out = METRIC_TIMER;
    else return -1;
    return 0;
}

int loop_run(MetricStore *store, const LoopConfig *cfg)
{
    UdpListener l;
    listener_init(&l, cfg->host, cfg->port);
    if (listener_bind(&l) != 0) { perror("listener_bind"); return -1; }

    char buf[LISTENER_BUF_SIZE];
    char name[STORE_NAME_MAX];
    double val; MetricType mt;
    time_t last_flush = time(NULL);
    int ticks = 0;

    while (cfg->max_ticks == 0 || ticks < cfg->max_ticks) {
        if (listener_recv(&l, buf) < 0) break;
        buf[strcspn(buf, "\n")] = '\0';
        if (loop_parse_line(buf, name, sizeof(name), &val, &mt) == 0)
            store_update(store, name, mt, val);
        time_t now = time(NULL);
        if (now - last_flush >= cfg->flush_interval) {
            int cnt = store_count(store);
            AggResult *agg = calloc(cnt > 0 ? cnt : 1, sizeof(AggResult));
            if (!agg) break;
            fmt_print(agg, aggregator_compute(store, cfg->flush_interval, agg),
                      cfg->fmt);
            free(agg);
            last_flush = now;
            ticks++;
        }
    }
    listener_close(&l);
    return 0;
}
