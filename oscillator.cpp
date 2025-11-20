//
// oscillator.cpp
//

#include "oscillator.h"
#include "sdload.h"

const float s_KeyFrequency[128] =
{
	8.17580, 8.66196, 9.17702, 9.72272, 10.3009, 10.9134, 11.5623, 12.2499, 12.9783, 13.7500,
	14.5676, 15.4339, 16.3516, 17.3239, 18.3540, 19.4454, 20.6017, 21.8268, 23.1247, 24.4997,
	25.9565, 27.5000, 29.1352, 30.8677, 32.7032, 34.6478, 36.7081, 38.8909, 41.2034, 43.6535,
	46.2493, 48.9994, 51.9131, 55.0000, 58.2705, 61.7354, 65.4064, 69.2957, 73.4162, 77.7817,
	82.4069, 87.3071, 92.4986, 97.9989, 103.826, 110.000, 116.541, 123.471, 130.813, 138.591,
	146.832, 155.563, 164.814, 174.614, 184.997, 195.998, 207.652, 220.000, 233.082, 246.942,
	261.626, 277.183, 293.665, 311.127, 329.628, 349.228, 369.994, 391.995, 415.305, 440.000,
	466.164, 493.883, 523.251, 554.365, 587.330, 622.254, 659.255, 698.456, 739.989, 783.991,
	830.609, 880.000, 932.328, 987.767, 1046.50, 1108.73, 1174.66, 1244.51, 1318.51, 1396.91,
	1479.98, 1567.98, 1661.22, 1760.00, 1864.66, 1975.53, 2093.00, 2217.46, 2349.32, 2489.02,
	2637.02, 2793.83, 2959.96, 3135.96, 3322.44, 3520.00, 3729.31, 3951.07, 4186.01, 4434.92,
	4698.64, 4978.03, 5274.04, 5587.65, 5919.91, 6271.93, 6644.88, 7040.00, 7458.62, 7902.13,
	8372.02, 8869.84, 9397.27, 9956.06, 10548.1, 11175.3, 11839.8, 12543.9
};

static inline float KeyToFreq(unsigned key)
{
	return s_KeyFrequency[key];
}


COscillator::COscillator()
: m_phase(0.0f),
  m_phaseInc(0.0f),
  m_phaseOffset(0.0f),
  m_pulseWidth(0.5f),
  m_frequency(0.0f),
  m_currentFrequency(0.0f),
  m_targetFrequency(0.0f),
  m_glideTime(1.0f),
  m_tableIndex(0),
  m_tableFrac(0.0f),
  m_osc2Kbd(1),
  m_osc2Low(0),
  m_sync(false)
{
}

void COscillator::Reset()
{
	m_phase = 0.0f;
	m_sync = false;
}

void COscillator::SetGlideTime(float time) 
{
	time = (time<0.0f) ? 0.0f : (time>1.0f) ? 1.0f : time;
	
	if (!time)
		m_glideTime = 1.0f;
	else
		m_glideTime = (1.0f - time) * 0.003f + 0.0001f; // 0.003f->fast 0.0001f->slow
}

// --- Frequency to Table mapping ---
void COscillator::SetFrequency(unsigned key, float transpose, float fine, float lfo, float polyMod, unsigned sampleRate)
{
	m_note = key;
	
	if (!m_osc2Kbd && !m_osc2Low)
		m_currentFrequency = 440.0f + transpose * 35.0f;
	
	if (!m_osc2Kbd && m_osc2Low)
		m_currentFrequency = 12.1f + transpose;
	
	if (m_osc2Kbd && !m_osc2Low)
	{
		m_note += transpose;
		m_currentFrequency = KeyToFreq(m_note);
	}
	
	if (m_osc2Kbd && m_osc2Low)
		m_currentFrequency = KeyToFreq(m_note)/100.0f + 12.1f + transpose;
		
		
	float f = fine * 0.11892621789f - 0.05946309436f;
	f = f * m_currentFrequency;
	m_currentFrequency += f;

	float mod = (lfo + polyMod) * m_currentFrequency;
	m_currentFrequency += mod;
	
	if (m_currentFrequency < 0.0f) 
		m_currentFrequency = 0.0f;	
			
	m_targetFrequency = m_currentFrequency;
	m_frequency += (m_targetFrequency - m_frequency) * m_glideTime;
	
    float tableIndex = m_note * 0.5f;
    m_tableIndex = (unsigned)tableIndex;
    m_tableFrac  = tableIndex - m_tableIndex;

	m_phaseInc = (m_frequency * TABLE_SIZE) / (float)sampleRate;
}

void COscillator::SetWaveform(unsigned wave)
{
	switch(wave)
	{
		case 0: m_waveform = WaveformMode::Saw; break;
		case 1: m_waveform = WaveformMode::Square; break;
		case 2: m_waveform = WaveformMode::Tri; break;
		case 3: m_waveform = WaveformMode::SawSquare; break;
		case 4: m_waveform = WaveformMode::SawTri; break;
		case 5: m_waveform = WaveformMode::SquareTri; break;
		case 6: m_waveform = WaveformMode::SawSquareTri; break;
		default:m_waveform = WaveformMode::Saw; break;
	}
}

void COscillator::SetPulseWidth(float pw)
{
	m_pulseWidth = pw;
	m_pulseWidth = (m_pulseWidth<0.1f) ? 0.1f : (m_pulseWidth>0.9f) ? 0.9f : m_pulseWidth;
	m_phaseOffset = TABLE_SIZE * m_pulseWidth;
}


float COscillator::GetSample(void)
{
	float sample = 0;
	
    if (m_currentFrequency <= 0.0f || m_phaseInc == 0.0f)
        return 0.0f;

    float* pTable = CSDLoad::GetBuffer();
    unsigned tableSize = TABLE_SIZE;

    unsigned base1 = m_tableIndex * tableSize;
    unsigned base2 = (m_tableIndex + 1) * tableSize;
    
    const unsigned tableTriOffset = 64 * 512; // tri offset
	unsigned base3 = m_tableIndex * tableSize + tableTriOffset;
    unsigned base4 = (m_tableIndex + 1) * tableSize + tableTriOffset;

    unsigned idx0 = (unsigned)m_phase;
    unsigned idx1 = (idx0 + 1) % tableSize;
    float frac = m_phase - (float)idx0;

    // ----- Interpolate between two neighboring band-limited saw tables -----
    float w1a = pTable[base1 + idx0];
    float w1b = pTable[base1 + idx1];
    float s1  = w1a + (w1b - w1a) * frac;

    float w2a = pTable[base2 + idx0];
    float w2b = pTable[base2 + idx1];
    float s2  = w2a + (w2b - w2a) * frac;

    float sawSample = s1 + (s2 - s1) * m_tableFrac;
    
    // ----- Generate band-limited square waveform from saw -----
	unsigned idx2 = (idx0 + (unsigned)m_phaseOffset) % tableSize;
	unsigned idx3 = (idx2 + 1) % tableSize;

	float w1a2 = pTable[base1 + idx2];
	float w1b2 = pTable[base1 + idx3];
	float s1b  = w1a2 + (w1b2 - w1a2) * frac;

	float w2a2 = pTable[base2 + idx2];
	float w2b2 = pTable[base2 + idx3];
	float s2b  = w2a2 + (w2b2 - w2a2) * frac;

	float sawShifted = s1b + (s2b - s1b) * m_tableFrac;
	float squareSample = 0.5f * (sawSample - sawShifted);
	
    // ----- Interpolate between two neighboring band-limited tri tables -----
    float t1a = pTable[base3 + idx0];
    float t1b = pTable[base3 + idx1];
    float s3  = t1a + (t1b - t1a) * frac;

    float t2a = pTable[base4 + idx0];
    float t2b = pTable[base4 + idx1];
    float s4  = t2a + (t2b - t2a) * frac;

    float triSample = s3 + (s4 - s3) * m_tableFrac;
    //triSample *= 0.9f; // scaling

    // ----------------------------------------------------------------------
    // Waveform selection
    // ----------------------------------------------------------------------
    switch (m_waveform)
    {
		case WaveformMode::Saw: sample = sawSample; break;
		case WaveformMode::Square: sample = squareSample; break;
		case WaveformMode::Tri: sample = triSample; break;
		case WaveformMode::SawSquare: sample = sawSample + squareSample; break;
		case WaveformMode::SawTri: sample = sawSample + triSample; break;
		case WaveformMode::SquareTri: sample = squareSample + triSample; break;
		case WaveformMode::SawSquareTri: sample = sawSample + squareSample + triSample; break;
    }

    // ----- Advance phase -----
    m_phase += m_phaseInc;
    if (m_phase >= tableSize)
    {
        m_phase -= tableSize;
        m_sync = true;
    }

    return sample;
}
