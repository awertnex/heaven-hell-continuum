#ifndef HHC_SERIALIZATION_H
#define HHC_SERIALIZATION_H

#include "deps/fossil/common/types.h"

#define HHC_FORMAT_HEAD_HASH_LEN 24 /* in bytes */

struct serialization_format_head
{
    u32 magic;      /* format identifying magic number */
    u32 version;    /* format version */
    u64 mtime;      /* file modification time, in milliseconds */
    u64 file_len;   /* length of entire file, including head, in bytes */
    u64 hash;       /* FNV-1a hash of `magic`, `version` and `mtime` */
}; /* serialization_format_head */

#endif /* HHC_SERIALIZATION_H */
