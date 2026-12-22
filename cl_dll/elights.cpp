//========= Copyright © 1996-2002, Valve LLC, All rights reserved. ============
//
// Purpose: 
//
// $NoKeywords: $
//=============================================================================

#include "hud.h"
#include "cl_util.h"
#include "elights.h"
#include "r_efx.h"

// object declaration
CELightManager gELightManager;

/*
===================
CElightManager constructor

===================
*/
CELightManager::CELightManager( void ):
	m_nbActiveELights(0),
	m_pCvarELightsDebug(NULL)
{
	// Reset everything
	VidInit();
}

/*
===================
CElightManager destructor

===================
*/
CELightManager::~CELightManager( void )
{
}

/*
===================
Initializes class on DLL load

===================
*/
void CELightManager::Init( void )
{
	m_pCvarELightsDebug = gEngfuncs.pfnRegisterVariable("r_elights_debug", "0", FCVAR_CLIENTDLL);
}

/*
===================
Resets class on reload

===================
*/
void CELightManager::VidInit( void )
{
	memset(&m_elightsArray, 0, sizeof(m_elightsArray));
	m_nbActiveELights = 0;
}

/*
===================
Manages maintennance of elights

===================
*/
void CELightManager::Think( void )
{
	float curtime = gEngfuncs.GetClientTime();
	cl_entity_t* pplayer = gEngfuncs.GetLocalPlayer();

	// See if any elights can be retired
	for(int i = 0; i < MAX_ELIGHTS; i++)
	{
		elight_t& el = m_elightsArray[i];
		if(!el.pelight || !el.pentity)
			continue;

		if(el.pentity->curstate.messagenum != pplayer->curstate.messagenum)
		{
			if(m_pCvarELightsDebug->value > 0)
				gEngfuncs.Con_Printf("Retiring elight for entity %d at %.0f %.0f %.0f.\n", el.pentity->index, el.pentity->origin[0], el.pentity->origin[1], el.pentity->origin[2]);

			// Mark this elight as dead
			el.pelight->die = 0;
			el.pelight->key = 0;
			el.pelight->radius = 0;
			el.pelight->decay = 0;
			el.pelight->origin = Vector(0, 0, 0);
			el.pelight->color.r = 0;
			el.pelight->color.g = 0;
			el.pelight->color.b = 0;

			el.pelight = NULL;
			el.pentity = NULL;
			m_nbActiveELights--;
		}
	}

	// Don't try to add new ones if we exceeded the max lights
	if(m_nbActiveELights >= MAX_ELIGHTS)
		return;

	// See if we have any new env_elight entities on the packet
	int i = 1;
	while(true)
	{
		cl_entity_t* pentity = gEngfuncs.GetEntityByIndex(i);
		i++;

		// Reached end of array
		if(!pentity)
			break;

		// Not in PVS
		if(pentity->curstate.messagenum != pplayer->curstate.messagenum)
			continue;

		// Not an elight
		if(!(pentity->curstate.effects & EF_ENVELIGHT))
			continue;

		// See if it's already active
		int j = 0;
		for(; j < MAX_ELIGHTS; j++)
		{
			elight_t& el = m_elightsArray[j];
			if(!el.pelight || !el.pentity)
				continue;

			if(el.pentity == pentity)
				break;
		}

		// env_elight is not managed, add it
		if(j == MAX_ELIGHTS)
		{
			dlight_t* dl = gEngfuncs.pEfxAPI->CL_AllocElight(pentity->index);

			dl->color.r = pentity->curstate.rendercolor.r;
			dl->color.g = pentity->curstate.rendercolor.g;
			dl->color.b = pentity->curstate.rendercolor.b;

			VectorCopy(pentity->curstate.origin, dl->origin);
			dl->radius = pentity->curstate.renderamt;
			dl->die = curtime + 1E6;

			if(m_pCvarELightsDebug->value > 0)
				gEngfuncs.Con_Printf("Adding elight for entity %d at %.0f %.0f %.0f.\n", pentity->index, pentity->origin[0], pentity->origin[1], pentity->origin[2]);

			// Look for a free elight
			j = 0;
			for(; j < MAX_ELIGHTS; j++)
			{
				elight_t& el = m_elightsArray[j];
				if(!el.pelight || !el.pentity)
					break;
			}

			// record it
			elight_t& el = m_elightsArray[j];
			el.pelight = dl;
			el.pentity = pentity;

			m_nbActiveELights++;
		}
	}

	if(m_pCvarELightsDebug->value > 1)
		gEngfuncs.Con_Printf("%d active elights.\n", m_nbActiveELights);
}
