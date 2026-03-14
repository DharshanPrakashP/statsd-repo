#ifndef CONFIG_VALIDATOR_H
#define CONFIG_VALIDATOR_H

#include "config/parser.h"

int cfg_validate(const CfgResult *r, char *errbuf, int buflen);
int cfg_is_positive_int(const char *value);

#endif /* CONFIG_VALIDATOR_H */
