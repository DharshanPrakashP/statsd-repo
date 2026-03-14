#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#define CFG_MAX_KEY      96
#define CFG_MAX_VAL     256
#define CFG_MAX_ENTRIES 128

typedef struct {
    char key[CFG_MAX_KEY];
    char val[CFG_MAX_VAL];
    int  lineno;
} CfgEntry;

typedef struct {
    CfgEntry entries[CFG_MAX_ENTRIES];
    int      count;
    int      error;
    char     errmsg[128];
} CfgResult;

CfgResult   cfg_parse(const char *path);
const char *cfg_get(const CfgResult *r, const char *key);
void        cfg_free(CfgResult *r);

#endif /* CONFIG_PARSER_H */
