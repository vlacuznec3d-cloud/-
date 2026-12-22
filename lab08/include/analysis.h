#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include <stddef.h>
#include "inverter.h"

void analysis_filter_low_efficiency(const Inverter *db, size_t count);
void analysis_generation_shares(const Inverter *db, size_t count);

#endif /* LAB08_ANALYSIS_H */
