#include "config/validator.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static const char *required_keys[] = {
    "host", "port", "flush_interval", "max_metrics", NULL
};

int cfg_validate(const CfgResult *r, char *errbuf, int buflen)
{
    if (r->error) {
        snprintf(errbuf, buflen, "config has parse errors: %s", r->errmsg);
        return -1;
    }
    for (int i = 0; required_keys[i] != NULL; i++) {
        if (cfg_get(r, required_keys[i]) == NULL) {
            snprintf(errbuf, buflen, "missing required key '%s'",
                     required_keys[i]);
            return -1;
        }
    }
    const char *port_str = cfg_get(r, "port");
    if (port_str && !cfg_is_positive_int(port_str)) {
        snprintf(errbuf, buflen,
                 "'port' must be a positive integer, got '%s'", port_str);
        return -1;
    }
    const char *fi = cfg_get(r, "flush_interval");
    if (fi && !cfg_is_positive_int(fi)) {
        snprintf(errbuf, buflen,
                 "'flush_interval' must be a positive integer, got '%s'", fi);
        return -1;
    }
    return 0;
}

int cfg_is_positive_int(const char *value)
{
    if (!value || *value == '\0') return 0;
    for (const char *p = value; *p; p++)
        if (!isdigit((unsigned char)*p)) return 0;
    return strcmp(value, "0") != 0;
}
