/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception */
#include "instrument.h"

/* No factory arrangements: the program image needs the space. The browser
 * simulator still calls these and stops at the first NULL name. */
const char *groove_factory_name(unsigned index)
{
    (void)index;
    return NULL;
}
int groove_factory_build(unsigned index, struct groove_project *p)
{
    (void)index; (void)p;
    return GROOVE_PROJECT_INVALID;
}
