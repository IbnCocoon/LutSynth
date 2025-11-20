//
// noise.h
//


#ifndef _NOISE_H
#define _NOISE_H

#include <circle/types.h>

class CNoise
{
public:
    CNoise(void);

    // Returns next white noise sample in range [-1.0f, 1.0f]
    float GetSample(void);

    // Optional: re-seed generator
    void SetSeed(u32 seed);

private:
    u32 m_state; // internal LCG state
};

#endif
