//========= Copyright © 1996-2002, Valve LLC, All rights reserved. ============
//
// Purpose: 
//
// $NoKeywords: $
//=============================================================================

#ifndef ELIGHTS_H
#define ELIGHTS_H

#include "dlight.h"

// GoldSrc supports a max of 128 elights, however this should suffice for a
// client.
#define MAX_ELIGHTS	64

//==========================
// CELightManager
//
//==========================
class CELightManager
{
public:
	struct elight_t
	{
		dlight_t* pelight;
		cl_entity_t* pentity;
	};

public:
	CELightManager( void );
	~CELightManager( void );

public:
	void Init( void );
	void VidInit( void );

	void Think( void );

private:
	// Array of env_elights
	elight_t m_elightsArray[MAX_ELIGHTS];
	// Nb of active lights
	int m_nbActiveELights;

	// Toggles debug messages
	cvar_t* m_pCvarELightsDebug;
};

extern CELightManager gELightManager;

#endif //ELIGHTS_H
