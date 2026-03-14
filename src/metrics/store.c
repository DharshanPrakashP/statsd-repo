#include "metrics/store.h"
#include <string.h>
#include <time.h>

void store_init(MetricStore *s)
{
    memset(s, 0, sizeof(*s));
}

int store_update(MetricStore *s, const char *name,
                 MetricType type, double value)
{
    if (!name || strlen(name) == 0 || strlen(name) >= STORE_NAME_MAX)
        return -1;

    for (int i = 0; i < s->size; i++) {
        if (strcmp(s->entries[i].name, name) == 0) {
            Metric *m = &s->entries[i];
            switch (type) {
            case METRIC_COUNTER: m->value += value; break;
            case METRIC_GAUGE:   m->value  = value; break;
            case METRIC_TIMER:   m->value  = value; break;
            }
            m->count++;
            m->last_update = time(NULL);
            return 0;
        }
    }

    if (s->size >= STORE_MAX_METRICS)
        return -1;

    Metric *m = &s->entries[s->size];
    strncpy(m->name, name, STORE_NAME_MAX - 1);
    m->name[STORE_NAME_MAX - 1] = '\0';
    m->type        = type;
    m->value       = value;
    m->count       = 1;
    m->last_update = time(NULL);
    s->size++;
    return 0;
}

const Metric *store_find(const MetricStore *s, const char *name)
{
    for (int i = 0; i < s->size; i++)
        if (strcmp(s->entries[i].name, name) == 0)
            return &s->entries[i];
    return NULL;
}

int store_count(const MetricStore *s)
{
    return s->size;
}
