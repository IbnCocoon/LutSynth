//
// moogfilter.cpp
//


#include "moogfilter.h"


CMoogFilter::CMoogFilter (float sampleRate)
: m_sampleRate(sampleRate),
  m_cutoff(0.9f),
  m_resonance(0)
{
	Reset();
}

void CMoogFilter::SetCutoff(float cut)
{
	m_cutoff = cut + 0.01f;
	m_cutoff = (m_cutoff >  1.0f) ? 1.0f : m_cutoff;
	m_cutoff = (m_cutoff <  0.0f) ? 0.0f : m_cutoff;
    calculateCoefficients();
}


void CMoogFilter::SetResonance(float res)
{
	m_resonance = res * 0.11f;
	m_resonance = (m_resonance >  1.0f) ? 1.0f : m_resonance;
	m_resonance = (m_resonance <  0.0f) ? 0.0f : m_resonance;
    calculateCoefficients();
}

void CMoogFilter::Reset()
{
	m_cutoff = 0.9f;
	m_resonance = 0.0f;
    y1 = y2 = y3 = y4 = 0.0f;
    oldx = oldy1 = oldy2 = oldy3 = 0.0f;
    calculateCoefficients();
}

void CMoogFilter::calculateCoefficients()
{
    p = m_cutoff; // 0.01f < p < 0.99f - 100hz < freq < 8khz
    k = m_resonance; // 0 < k < 0.11
}

float CMoogFilter::Process(float sample)
{
    sample *= 0.1f;
    
    // Main filter processing
    float x = sample - k * y4;
    
    // Four cascaded integrators
    y1 = p * (x + oldx) + (1.0f - p) * y1;
    y2 = p * (y1 + oldy1) + (1.0f - p) * y2;
    y3 = p * (y2 + oldy2) + (1.0f - p) * y3;
    y4 = p * (y3 + oldy3) + (1.0f - p) * y4;
    
    // Update state
    oldx = x;
    oldy1 = y1;
    oldy2 = y2;
    oldy3 = y3;
    
    return y4;
}
