#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config/parser.h"
#include "config/validator.h"
#include "metrics/store.h"
#include "core/loop.h"
#include "report/formatter.h"

#ifndef APP_VERSION
#  error "APP_VERSION must be defined at compile time"
#endif
#define XSTR(x) #x
#define STR(x)  XSTR(x)

static void usage(const char *prog)
{
    fprintf(stderr,
            "statsd v%s\n"
            "usage: %s <config-file> [--json]\n",
            STR(APP_VERSION), prog);
}

int main(int argc, char *argv[])
{
    if (argc < 2) { usage(argv[0]); return 1; }

    const char  *config_path = NULL;
    OutputFormat fmt          = FMT_PLAIN;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--json") == 0)
            fmt = FMT_JSON;
        else if (strcmp(argv[i], "--help") == 0 ||
                 strcmp(argv[i], "-h") == 0) {
            usage(argv[0]); return 0;
        } else if (!config_path)
            config_path = argv[i];
        else {
            fprintf(stderr, "unexpected argument: %s\n", argv[i]);
            usage(argv[0]); return 1;
        }
    }

    if (!config_path) { usage(argv[0]); return 1; }

    CfgResult cfg = cfg_parse(config_path);
    if (cfg.error) {
        fprintf(stderr, "config error: %s\n", cfg.errmsg);
        cfg_free(&cfg); return 1;
    }

    char errbuf[128];
    if (cfg_validate(&cfg, errbuf, sizeof(errbuf)) != 0) {
        fprintf(stderr, "config validation failed: %s\n", errbuf);
        cfg_free(&cfg); return 1;
    }

    LoopConfig lc;
    memset(&lc, 0, sizeof(lc));
    lc.flush_interval = atoi(cfg_get(&cfg, "flush_interval"));
    lc.port           = atoi(cfg_get(&cfg, "port"));
    strncpy(lc.host, cfg_get(&cfg, "host"), sizeof(lc.host) - 1);
    lc.fmt            = fmt;
    lc.max_ticks      = 0;
    cfg_free(&cfg);

    MetricStore store;
    store_init(&store);
    return loop_run(&store, &lc);
}
