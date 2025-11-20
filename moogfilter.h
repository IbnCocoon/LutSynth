//
// moogFilter.h
//

#ifndef _moogfilter_h
#define _moogfilter_h


class CMoogFilter
{
public:
    CMoogFilter(float sampleRate);

	void SetCutoff(float c);
	void SetResonance(float r);
	
	float Process(float sample);
    
    // Reset the filter state
    void Reset();
    
private:
	float m_sampleRate;
	float m_cutoff;
	float m_resonance;
    
    // Filter state variables
    float y1, y2, y3, y4;
    float oldx;
    float oldy1, oldy2, oldy3;
    
    // Calculated coefficients
    float p, k;
    
    void calculateCoefficients();
};
#endif
