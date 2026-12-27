#include "deps/fossil/common/common_macros.h"
#include "deps/fossil/common/platform.h"

#define FSL_MATH_INCLUDE_ALL
#include "deps/fossil/math/math.h"
#include "deps/fossil/math/noise.h"
#include "deps/fossil/math/vector.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshift-count-overflow"

v3f32 random_2d(i32 x, i32 y, u64 seed)
{
	const u64 S = 64;
	u64 a = x + seed + FSL_SUFFIX_CONCAT(94580993, FSL_PLATFORM_SUFFIX_U64);
	u64 b = y - seed - FSL_SUFFIX_CONCAT(35786975, FSL_PLATFORM_SUFFIX_U64);
	f64 land_final = 0.0;
	v3f32 result = {0};

	a *= FSL_SUFFIX_CONCAT(3284157443, FSL_PLATFORM_SUFFIX_U64);
	b ^= a << S | a >> S;
	b *= FSL_SUFFIX_CONCAT(1911520717, FSL_PLATFORM_SUFFIX_U64);
	a ^= b << S | b >> S;
	a *= FSL_SUFFIX_CONCAT(2048419325, FSL_PLATFORM_SUFFIX_U64);
	land_final = (f64)a * FSL_RAND_SCALE;
	result.x = sin(land_final);
	result.y = sin(land_final + FSL_HALF_PI);
	result.z = sin(land_final + FSL_PI);
	return result;
}

v3f32 random_3d(i32 x, i32 y, i32 z, u64 seed)
{
	const u64 S = 64;
	u64 a = x + seed + FSL_SUFFIX_CONCAT(7467244, FSL_PLATFORM_SUFFIX_U64);
	u64 b = y - seed - FSL_SUFFIX_CONCAT(4909393, FSL_PLATFORM_SUFFIX_U64);
	u64 c = z + seed + FSL_SUFFIX_CONCAT(2500462, FSL_PLATFORM_SUFFIX_U64);
	f64 land_final = 0.0;
	v3f32 result = {0};

	a *= FSL_SUFFIX_CONCAT(3284157443, FSL_PLATFORM_SUFFIX_U64);
	b ^= a << S | a >> S;
	b *= FSL_SUFFIX_CONCAT(1911520717, FSL_PLATFORM_SUFFIX_U64);
	a ^= b << S | b >> S;
	a *= FSL_SUFFIX_CONCAT(2048419325, FSL_PLATFORM_SUFFIX_U64);
	c ^= a << S | b >> S;
	c *= FSL_SUFFIX_CONCAT(3567382653, FSL_PLATFORM_SUFFIX_U64);
	land_final = (f64)c * FSL_RAND_SCALE;
	result.x = sin(land_final);
	result.y = sin(land_final + FSL_HALF_PI);
	result.z = sin(land_final + FSL_PI);
	return result;
}

#pragma GCC diagnostic pop /* ignored "-Wshift-count-overflow" */
