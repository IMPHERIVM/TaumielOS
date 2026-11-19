#ifndef FMATH_FLAG
#define FMATH_FLAG //Guard
#include "boot.h"

// Unsigned floats
typedef struct {
    UINT16 Raw;
} UFLOAT_16;

typedef struct {
    UINT32 Raw;
} UFLOAT_32;

typedef struct {
    UINT64 Raw;
} UFLOAT_64;

typedef struct {
    UINT64 Raw[2];
} UFLOAT_128;

typedef struct {
    UINT64 Raw[4];
} UFLOAT_256;


// Signed floats
typedef struct {
    UINT16 Raw;
} FLOAT_16;

typedef struct {
    UINT32 Raw;
    
} FLOAT_32;

typedef struct {
    UINT64 Raw;
} FLOAT_64;

typedef struct {
    UINT64 Raw[2];
} FLOAT_128;

typedef struct {
    UINT64 Raw[4];
} FLOAT_256;

#define INFINITY        ((UFLOAT_256){ .Raw = {0, 0, 0, 0x7FFFF00000000000ULL}})
#define NEG_INFINITY    ((FLOAT_256){  .Raw = {0, 0, 0, 0xFFFFF00000000000ULL}})
#define POS_INFINITY    ((FLOAT_256){  .Raw = {0, 0, 0, 0x7FFFF00000000000ULL}})
#define SUBNORMAL       (~INFINITY)
#endif