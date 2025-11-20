//
// mixer.cpp
//

#include "mixer.h"
#include "lutsynth.h"
#include <circle/util.h>

CMixer::CMixer(CVoiceHandler *pVoices)
: m_pVoices(pVoices)
{
}

CMixer::~CMixer()
{
}

void CMixer::Render(float *pOutBuffer, unsigned nFrames, unsigned nChannels)
{
	// Clear output (interleaved)
	memset(pOutBuffer, 0, sizeof(float) * nFrames * nChannels);

	if (!m_pVoices)
		return;

	float voiceBuf[CHUNK_SIZE];

	// Sum each voice
	for (unsigned v = 0; v < m_pVoices->GetVoiceCount(); ++v)
	{
		if (!m_pVoices->IsVoiceActive(v))
			continue;
		
		memset(voiceBuf, 0, sizeof(float) * nFrames);
		
		m_pVoices->RenderVoice(v, voiceBuf, nFrames);

		// Add to out buffer (duplicate to all channels)
		for (unsigned i = 0; i < nFrames; ++i)
		{
			float s = voiceBuf[i] * 0.1f; // simple scaling
			for (unsigned ch = 0; ch < nChannels; ++ch)
			{
				pOutBuffer[i * nChannels + ch] += s;
			}
		}
	}

}
