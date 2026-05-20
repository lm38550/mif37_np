#ifndef CREATURE_H
#define CREATURE_H

#include "Box2D/Box2D.h"
#include "PDController.h"
#include "Motion.h"

class Creature {

public:
	Creature (b2World* world);               // Constructeur
	virtual	~Creature();                     // Destructeur

	void update(bool balanceControl, bool motionTracking, bool fightMode, const b2Vec2& duelTargetLeft, const b2Vec2& duelTargetRight, const float& duelForceBalance);  // Mise a jour de la creature (controleur)
	bool hasFallen();					                    // Vrai si la creature est tombee
	void applyJump(float strength, float duelForceBalance);
	void setDuelForce(float f);

	b2Vec2 getCOM() {return m_positionCOM;}	            // Retourne la position du CdM

protected:

	enum {PIED,JAMBE,TRONC_D,TRONC_G,BRAS_DD,BRAS_DG,BRAS_GG,MAIN_DD,MAIN_DG,MAIN_GG,TETE_G,TETE_D,NB_CORPS};           // Segments de la creature
	enum {CHEVILLE,HANCHE_D,HANCHE_G,EPAULE_DD,EPAULE_DG,EPAULE_GG,POIGNET_DD,POIGNET_DG,POIGNET_GG,COU_D,COU_G,NB_ARTICULATIONS};    // Articulations de la creature

	b2World             *	m_world;		    		        // Le monde physique
	b2Body			    *	m_bodies[NB_CORPS];                 // Le tableau de corps rigides
	b2RevoluteJoint     *	m_joints[NB_ARTICULATIONS];		    // Le tableau d'articulations
	float                   m_motorTarget[NB_ARTICULATIONS];    // Le tableau de moments articulaires a appliquer
	PDController		*	m_PDControllers[NB_ARTICULATIONS];	// Le tableau de regulateurs PD (un par articulation)

	bool	    m_hasFallen;            // Vrai si la creature est tombee
	bool        m_isTracking;           // Vrai si le suivi est active
	Motion  *   m_motion;               // Le mouvement a suivre
	b2Vec2      m_positionCOM;          // La position du CdM
	float m_duelForce;

	b2Vec2 computeCenterOfMass();                               // Calcule la position du CdM de la creature dans le repere du monde
	void balanceController();                                   // Calcule et met a jour les moments articulaires pour equilibrer la creature
	void motionTracker();                                       // Calcule et met a jour les moments articulaires pour suivre le mouvement de reference
	void duelController(const b2Vec2& duelTargetLeft, const b2Vec2& duelTargetRight, const float& duelForceBalance); // Controle des bras pour toucher les cibles
	float jacobianTranspose(b2Vec3,b2Vec3,b2Vec3,int,b2Vec3);   // Calcule les moments necessaires a simuler les effets de la force (en 3D)

};

#endif
