#ifndef HHC_TIME_INFO_H
#define HHC_TIME_INFO_H

#include "deps/fossil/common/limits.h"
#include "deps/fossil/common/types.h"

typedef struct hhc_time_info
{
    u64 time;
    u64 hours;
    u64 minutes;
    u64 seconds;
    u64 milliseconds;
    str str_time[FSL_TIME_STRING_MAX];
} hhc_time_info;

#endif /* HHC_TIME_INFO_H */
