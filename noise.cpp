//
// noise.cpp
//

#include "noise.h"

CNoise::CNoise(void)
: m_state(0x12345678)  // default seed
{
}

void CNoise::SetSeed(u32 seed)
{
    if (seed == 0)
        seed = 0x12345678;
    m_state = seed;
}

// Simple Linear Congruential Generator (LCG) for reproducible pseudo-random
float CNoise::GetSample(void)
{
    m_state = 1664525 * m_state + 1013904223;

	union
	{
		u32 i;
		float f;
	}u;

	u.i = (m_state >> 9) | 0x3F800000;
	return (u.f - 1.0f) * 2.0f - 1.0f;
}
