//
// kernel.cpp
//

#include "kernel.h"
#include <circle/machineinfo.h>
#include <assert.h>


static const char FromKernel[] = "kernel";

CKernel::CKernel (void)
:	m_Timer (&m_Interrupt),
	m_I2CMaster(CMachineInfo::Get()->GetDevice(DeviceI2CMaster), true),
	m_SDLoader(&m_Interrupt, &m_Timer),
	m_LutSynth(&m_I2CMaster, &m_Interrupt, &m_SDLoader)
{
	m_ActLED.Blink (5);	// show we are alive
}

CKernel::~CKernel (void)
{
}

boolean CKernel::Initialize (void)
{
	boolean bOK = TRUE;

	if (bOK)
	{
		bOK = m_Interrupt.Initialize ();
	}

	if (bOK)
	{
		bOK = m_Timer.Initialize ();
	}
	
	if (bOK)
	{
		bOK = m_I2CMaster.Initialize ();
	}

	if (bOK)
	{
		bOK = m_SDLoader.Initialize();
	}
	if (bOK)
	{
		bOK = m_SDLoader.LoadWavetable();
	}

	if (bOK)
	{
		bOK = m_LutSynth.Initialize ();
	}
	
	if (bOK)
	{
		bOK = m_SDLoader.LoadPatches();
	}
	
	if (bOK)
	{
		bOK = m_LutSynth.InitPatches();
	}

	return bOK;
}

TShutdownMode CKernel::Run (void)
{
	while (TRUE)
	{
		m_LutSynth.Process ();	
	}

	return ShutdownHalt;
}
