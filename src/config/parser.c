#include "config/parser.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static void trim(char *s)
{
    int start = 0;
    while (s[start] && isspace((unsigned char)s[start]))
        start++;
    if (start > 0)
        memmove(s, s + start, strlen(s) - start + 1);
    int end = (int)strlen(s) - 1;
    while (end >= 0 && isspace((unsigned char)s[end]))
        s[end--] = '\0';
}

CfgResult cfg_parse(const char *path)
{
    CfgResult r;
    memset(&r, 0, sizeof(r));

    FILE *f = fopen(path, "r");
    if (!f) {
        r.error = 1;
        snprintf(r.errmsg, sizeof(r.errmsg), "cannot open '%s'", path);
        return r;
    }

    char line[512];
    /* BUG task-2: lineno initialised to 0, should be 1.
     * First data line is reported as line 0 in error messages. */
    int lineno = 0;

    while (fgets(line, sizeof(line), f)) {
        lineno++;
        line[strcspn(line, "\n")] = '\0';

        char *p = line;
        while (*p && isspace((unsigned char)*p))
            p++;
        if (*p == '\0' || *p == '#')
            continue;

        char *eq = strchr(p, '=');
        if (!eq) {
            r.error = 1;
            snprintf(r.errmsg, sizeof(r.errmsg),
                     "line %d: missing '=' in '%s'", lineno, p);
            /* BUG task-10: fclose(f) missing here */
            return r;
        }

        *eq = '\0';
        char *key = p;
        char *val = eq + 1;
        trim(key);
        trim(val);

        if (strlen(key) == 0) {
            r.error = 1;
            snprintf(r.errmsg, sizeof(r.errmsg),
                     "line %d: empty key", lineno);
            /* BUG task-10: fclose(f) missing here */
            return r;
        }

        if (r.count >= CFG_MAX_ENTRIES) {
            r.error = 1;
            snprintf(r.errmsg, sizeof(r.errmsg),
                     "too many entries (max %d)", CFG_MAX_ENTRIES);
            /* BUG task-10: fclose(f) missing here */
            return r;
        }

        CfgEntry *e = &r.entries[r.count];
        strncpy(e->key, key, CFG_MAX_KEY - 1);
        strncpy(e->val, val, CFG_MAX_VAL - 1);
        e->lineno = lineno;
        r.count++;
    }

    fclose(f);
    return r;
}

const char *cfg_get(const CfgResult *r, const char *key)
{
    for (int i = 0; i < r->count; i++) {
        if (strcmp(r->entries[i].key, key) == 0)
            return r->entries[i].val;
    }
    return NULL;
}

void cfg_free(CfgResult *r)
{
    (void)r;
}
