#include "Creature.h"
#include <iostream>
#include <numbers>

#ifdef _WIN32
#include <windows.h>
#else
DWORD GetTickCount() {struct timespec ts;clock_gettime(CLOCK_REALTIME,&ts);return (DWORD)(ts.tv_nsec/1000000 + ts.tv_sec*1000);}
#endif

using namespace std;

Creature::Creature (b2World* world) : m_world (world), m_hasFallen(false), m_isTracking(false) { // Constructeur
		m_duelForce = 0.0f;

		// Creation des corps rigides
		// ==========================

		// Proprietes communes
		b2BodyDef bodyDef;
		bodyDef.fixedRotation = false;
		bodyDef.allowSleep = false;
		bodyDef.awake = true;
		bodyDef.type = b2_dynamicBody;
		bodyDef.linearDamping = 0.01f;
		bodyDef.angularDamping = 0.01f;
        b2PolygonShape shape;
		b2FixtureDef fixture;
		fixture.shape = &shape;

		// PIED
		bodyDef.position.Set(0.0f,1.22f);
		m_bodies[PIED] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(1.0f, 0.2f);
        fixture.density = 7.5f;
        fixture.friction = 10.;
		m_bodies[PIED]->CreateFixture(&fixture);

		// JAMBE
		bodyDef.position.Set(0.0f,2.44f);
		m_bodies[JAMBE] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.3f, 1.0f);
        fixture.density = 3.0f;
		m_bodies[JAMBE]->CreateFixture(&fixture);

		// TRONC_G
		bodyDef.position.Set(-0.8f,4.2f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[TRONC_G] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.2f, 0.9f);
        fixture.density = 4.0f;
		m_bodies[TRONC_G]->CreateFixture(&fixture);

		// BRAS_GD
		bodyDef.position.Set(-0.46f,5.35f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[BRAS_GD] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.7f, 0.1f);
        fixture.density = 2.0f;
		m_bodies[BRAS_GD]->CreateFixture(&fixture);

		// BRAS_GG
		bodyDef.position.Set(-2.0f,4.23f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[BRAS_GG] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.7f, 0.1f);
        fixture.density = 2.0f;
		m_bodies[BRAS_GG]->CreateFixture(&fixture);

		// MAIN_GD
		bodyDef.position.Set(0.34f,5.93f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[MAIN_GD] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.25f, 0.25f);
        fixture.density = 1.0f;
		m_bodies[MAIN_GD]->CreateFixture(&fixture);

		// MAIN_GG
		bodyDef.position.Set(-2.78f,3.63f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[MAIN_GG] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.25f, 0.25f);
        fixture.density = 1.0f;
		m_bodies[MAIN_GG]->CreateFixture(&fixture);

		// TETE_G
		bodyDef.position.Set(-1.55f,5.27f);
		bodyDef.angle = std::numbers::pi_v<float> / 5.0f;
		m_bodies[TETE_G] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.3f, 0.3f);
        fixture.density = 2.0f;
		m_bodies[TETE_G]->CreateFixture(&fixture);

		// TRONC_D
		bodyDef.position.Set(0.75f,4.0f);
		bodyDef.angle = -std::numbers::pi_v<float> / 5.0f;
		m_bodies[TRONC_D] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.2f, 0.7f);
        fixture.density = 4.0f;
		m_bodies[TRONC_D]->CreateFixture(&fixture);

		// TETE_D
		bodyDef.position.Set(1.35f,4.88f);
		bodyDef.angle = -std::numbers::pi_v<float> / 5.0f;
		m_bodies[TETE_D] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.3f, 0.3f);
        fixture.density = 2.0f;
		m_bodies[TETE_D]->CreateFixture(&fixture);

		// BRAS_DD
		bodyDef.position.Set(1.85f,3.93f);
		bodyDef.angle = -std::numbers::pi_v<float> / 5.0f;
		m_bodies[BRAS_DD] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.7f, 0.1f);
        fixture.density = 4.0f;
		m_bodies[BRAS_DD]->CreateFixture(&fixture);

		// MAIN_DD
		bodyDef.position.Set(2.65f,3.35f);
		bodyDef.angle = -std::numbers::pi_v<float> / 5.0f;
		m_bodies[MAIN_DD] = m_world->CreateBody(&bodyDef);
        shape.SetAsBox(0.25f, 0.25f);
        fixture.density = 2.0f;
		m_bodies[MAIN_DD]->CreateFixture(&fixture);
		

		// Creation des articulations
		// ==========================

		// Proprietes communes
		b2RevoluteJointDef jointDef;
		jointDef.lowerAngle = -0.35f * b2_pi;
		jointDef.upperAngle =  0.35f * b2_pi;
		jointDef.enableLimit = true;
		jointDef.enableMotor = true;
		jointDef.maxMotorTorque = 100.0f;

		// CHEVILLE
		jointDef.Initialize(m_bodies[PIED],m_bodies[JAMBE],m_bodies[PIED]->GetWorldCenter()+b2Vec2(0.0f,0.2f));
		m_joints[CHEVILLE] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// HANCHE_G
		jointDef.Initialize(m_bodies[JAMBE],m_bodies[TRONC_G],m_bodies[JAMBE]->GetWorldCenter()+b2Vec2(-0.3f,1.0f));
		m_joints[HANCHE_G] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);
		
		// HANCHE_D
		jointDef.Initialize(m_bodies[JAMBE],m_bodies[TRONC_D],m_bodies[JAMBE]->GetWorldCenter()+b2Vec2(0.3f,1.0f));
		m_joints[HANCHE_D] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// EPAULE_GD
		jointDef.Initialize(m_bodies[TRONC_G],m_bodies[BRAS_GD],m_bodies[TRONC_G]->GetWorldCenter()+b2Vec2(-0.31f,0.73f));
		m_joints[EPAULE_GD] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// EPAULE_GG
		jointDef.Initialize(m_bodies[TRONC_G],m_bodies[BRAS_GG],m_bodies[TRONC_G]->GetWorldCenter()+b2Vec2(-0.58f,0.52f));
		m_joints[EPAULE_GG] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// EPAULE_DD
		jointDef.Initialize(m_bodies[TRONC_D],m_bodies[BRAS_DD],m_bodies[TRONC_D]->GetWorldCenter()+b2Vec2(0.53f,0.40f));
		m_joints[EPAULE_DD] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// POIGNET_GD
		jointDef.Initialize(m_bodies[BRAS_GD],m_bodies[MAIN_GD],m_bodies[BRAS_GD]->GetWorldCenter()+b2Vec2(0.60f,0.4f));
		m_joints[POIGNET_GD] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// POIGNET_GG
		jointDef.Initialize(m_bodies[BRAS_GG],m_bodies[MAIN_GG],m_bodies[BRAS_GG]->GetWorldCenter()+b2Vec2(-0.6f,-0.4f));
		m_joints[POIGNET_GG] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// POIGNET_DD
		jointDef.Initialize(m_bodies[BRAS_DD],m_bodies[MAIN_DD],m_bodies[BRAS_DD]->GetWorldCenter()+b2Vec2(0.6f,-0.4f));
		m_joints[POIGNET_DD] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// COU_D
		jointDef.Initialize(m_bodies[TRONC_G],m_bodies[TETE_G],m_bodies[TRONC_G]->GetWorldCenter()+b2Vec2(-0.55f,0.72f));
		m_joints[COU_D] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// COU_G
		jointDef.Initialize(m_bodies[TRONC_D],m_bodies[TETE_D],m_bodies[TRONC_D]->GetWorldCenter()+b2Vec2(0.4f,0.6f));
		m_joints[COU_G] = (b2RevoluteJoint*) m_world->CreateJoint(&jointDef);

		// Controleur
		// ==========
		m_PDControllers[CHEVILLE] = new PDController(2.0,1.0);
		m_PDControllers[HANCHE_G] = new PDController(2.0,1.0);
		m_PDControllers[HANCHE_D] = new PDController(2.0,1.0);
		m_PDControllers[EPAULE_GD] = new PDController(2.0,1.0);
		m_PDControllers[EPAULE_GG] = new PDController(2.0,1.0);
		m_PDControllers[EPAULE_DD] = new PDController(2.0,1.0);
		m_PDControllers[POIGNET_GG] = new PDController(2.0,1.0);
		m_PDControllers[POIGNET_GD] = new PDController(2.0,1.0);
		m_PDControllers[POIGNET_DD] = new PDController(2.0,1.0);
		m_PDControllers[COU_D] = new PDController(2.0,1.0);
		m_PDControllers[COU_G] = new PDController(2.0,1.0);

		// Creation du mouvement de reference a suivre
		m_motion = new Motion("motion.txt");

}

Creature::~Creature() { // Destructor
		for (int i = 0; i < NB_ARTICULATIONS; ++i) {
			delete m_PDControllers[i]; m_PDControllers[i] = NULL;
		}
		delete m_motion;
}

void Creature::update(bool balanceControl, bool motionTracking, bool fightMode, const b2Vec2& duelTargetLeft, const b2Vec2& duelTargetRight, const float& duelForceBalance) {
    // Remise a zero des moments articulaires
    for (int j = 0; j < NB_ARTICULATIONS; ++j) m_motorTarget[j] = 0.0;
    // Calcule et met a jour les moments articulaires necessaires a equilibrer la creature
    if (balanceControl) balanceController();
    // Calcule et met a jour les moments articulaires pour suivre le mouvement de reference
    if (motionTracking) motionTracker();
    else m_isTracking = false;

    // Controle duel : les mains cherchent a atteindre les cibles
    if (fightMode) duelController(duelTargetLeft, duelTargetRight, duelForceBalance);

    // Applique les moments articulaires en tant que "motor speed"
    for (int j = 0; j < NB_ARTICULATIONS; ++j) m_joints[j]->SetMotorSpeed(m_motorTarget[j]);
}

void Creature::duelController(const b2Vec2& duelTargetLeft, const b2Vec2& duelTargetRight, const float& duelForceBalance) {

    // MAIN_DD -> cible gauche (à droite sur l'écran)
    {
        b2Vec2 handPos = m_bodies[MAIN_DD]->GetWorldCenter();
        b2Vec2 error = duelTargetLeft - handPos;

		float gain = 0.1;
		if(duelForceBalance > 0) gain += duelForceBalance * 7.0;
        b2Vec3 force(error.x * gain, error.y * gain, 0.0f);
		b2Vec3 targetPos(handPos.x, handPos.y, 0.0f);

        b2Vec3 axis(0.0f, 0.0f, 1.0f);

		float hipTorque = jacobianTranspose(
            b2Vec3(0.3f,1.0f,0.0f),
            axis,
            targetPos,
            JAMBE,
            force
        );

        float shoulderTorque = jacobianTranspose(
            b2Vec3(0.53f,0.40f,0.0f),
            axis,
            targetPos,
            TRONC_D,
            force
        );

        float wristTorque = jacobianTranspose(
            b2Vec3(0.6f,-0.4f,0.0f),
            axis,
            targetPos,
            BRAS_DD,
            force
        );

        m_motorTarget[HANCHE_D] += hipTorque;
        m_motorTarget[EPAULE_DD] += shoulderTorque;
        m_motorTarget[POIGNET_DD] += wristTorque;
    }

    // MAIN_GG -> cible droite (à gauche sur l'écran)
    {
        b2Vec2 handPos = m_bodies[MAIN_GG]->GetWorldCenter();
        b2Vec2 error = duelTargetRight - handPos;

		float gain = 0.1;
		if(duelForceBalance < 0) gain += -duelForceBalance * 7.0;
        b2Vec3 force(error.x * gain, error.y * gain, 0.0f);
		b2Vec3 targetPos(handPos.x, handPos.y, 0.0f);

        b2Vec3 axis(0.0f, 0.0f, 1.0f);

	    float hipTorque = jacobianTranspose(
            b2Vec3(-0.3f,1.0f,0.0f),
            axis,
            targetPos,
            JAMBE,
            force
        );

        float shoulderTorque = jacobianTranspose(
            b2Vec3(-0.58f,0.52f,0.0f),
            axis,
            targetPos,
            TRONC_G,
            force
        );

        float wristTorque = jacobianTranspose(
            b2Vec3(-0.6f,-0.4f,0.0f),
            axis,
            targetPos,
            BRAS_GG,
            force
        );

        m_motorTarget[HANCHE_G] += hipTorque;
        m_motorTarget[EPAULE_GG] += shoulderTorque;
        m_motorTarget[POIGNET_GG] += wristTorque;
    }
}

void Creature::balanceController() {

	// BALANCE CONTROLLER
	// ==================

	// Calcul du CdM dans le repere du monde
	m_positionCOM = computeCenterOfMass();

	// Mettre a jour la pose seulement si la creature est debout
	if (m_hasFallen) return;

	// Etape 1.1: Decrire le CPS dans le repere du monde
	// definir la position du CPS localement a un corps rigide bien choisi
	// utiliser b2Body::GetTransform pour optenir la transformation decrivant position+orientation du corps rigide dans le monde
	// utiliser la transformation pour convertir la position locale du CPS en sa position globale
	b2Vec2 cpsMonde = b2Mul(m_bodies[PIED]->GetTransform(),b2Vec2(0.0f,-0.2f));
	// Etape 1.2: Calculer la force d'equilibre, en 3D, a appliquer a partir de la distance entre les CPS et CdM projetes au sol
	b2Vec3 forceToApply (cpsMonde.x - m_positionCOM.x,0.0f,0.0f);

	// // Etape 2.1: decrire la position, en 3D, de la cheville dans le repere du pied
	// b2Vec3 positionOfAxisLocal(0.0f,0.2f,0.0f);
	// // Etape 2.2: decrire l'axe de rotation, en 3D, de la cheville dans le repere du pied : z
    // b2Vec3 axisOfRotationLocal (0.0f,0.0f,1.0f);
    // // Etape 2.3: appeller jacobianTranspose afin d'estimer le moment necessaire a la cheville pour simuler l'effet de la force
    // float jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),PIED,forceToApply);
    // // Etape 2.4: mettre a l'echelle l'erreur en moment articulaire
    // jointTorque *= 1.0f;
    // // Etape 2.5: ajouter le resultat dans le tableau m_motorTarget
    // m_motorTarget[CHEVILLE] += jointTorque;

    // // Etape 3.1 to 3.5: faire de meme pour la hanche
	// positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	// axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	// jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),JAMBE,forceToApply);
	// jointTorque *= 1.0f;
    // m_motorTarget[HANCHE] += jointTorque;

	//ETAPES PRECEDENTES POUR TOUTES LES ARTICULATIONS
	b2Vec3 positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	b2Vec3 axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	float jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),PIED,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[CHEVILLE] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),JAMBE,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[HANCHE_G] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),JAMBE,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[HANCHE_D] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),EPAULE_GD,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[BRAS_GD] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),EPAULE_GG,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[BRAS_GG] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),EPAULE_DD,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[BRAS_DD] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),BRAS_GD,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[POIGNET_GD] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),BRAS_GG,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[POIGNET_GG] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),BRAS_DD,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[POIGNET_DD] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
 	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),TRONC_G,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[COU_D] += jointTorque;

	positionOfAxisLocal = b2Vec3(0.0f,1.0f,0.0f);
	axisOfRotationLocal = b2Vec3(0.0f,0.0f,1.0f);
 	jointTorque = jacobianTranspose(positionOfAxisLocal,axisOfRotationLocal,b2Vec3(m_positionCOM.x,m_positionCOM.y,0.0f),TRONC_D,forceToApply);
	jointTorque *= 1.0f;
    m_motorTarget[COU_G] += jointTorque;

}

void Creature::motionTracker() {

    // Activation du suivi
    if (!m_isTracking) {m_isTracking=true;m_motion->setStartTime(GetTickCount());}
    // Calculer le temps depuis le debut du suivi (en ms)
    DWORD elapsedTime = GetTickCount() - m_motion->getStartTime();
    // Calculer l'indice dans le mouvement
    unsigned int frameIndex = (unsigned int)(elapsedTime / (100 * m_motion->getFrequency())) % m_motion->getNbFrames();
    // Recuperer les donnees correspondant a l'indice
    std::vector<float> frameData = m_motion->getMotionDataAtFrame(frameIndex);
    // Calculer le moment pour chaque articulation
    for (int j = 0; j < NB_ARTICULATIONS; ++j) {
        // Lire l'angle pour l'articulation j
        float targetAngle = frameData[j];
        // Affecter l'angle cible pour le regulateur PD
        m_PDControllers[j]->setTarget(targetAngle);
        // Lire l'angle actuel
        float32 currentAngle = m_joints[j]->GetJointAngle();
        // Calculer le moment (appel a PDController::compute)
        float trackingMotor = m_PDControllers[j]->compute(currentAngle);
        // Ajouter le resultat dans le tableau m_motorTarget
        m_motorTarget[j] += trackingMotor;
    }

}

bool Creature::hasFallen() {
	if (m_hasFallen) return m_hasFallen; // vrai si deja a terre
	if (m_bodies[TRONC_G]->GetWorldCenter().y < 1.22 ) {
            // detection que la creature est tombee (le CdM du tronc est au niveau de la plateforme)
            for (int j = 0; j < NB_ARTICULATIONS; ++j) {
                    m_joints[j]->SetMotorSpeed(0.0f);
                    m_joints[j]->EnableMotor(false);
            }
            m_hasFallen = true;
	}
	return m_hasFallen;
}

b2Vec2 Creature::computeCenterOfMass() {
    float32 total_mass = 0.0f;
    b2Vec2 sum_COMs(0.0f,0.0f);
    for (int i = 0; i < NB_CORPS; ++i) {
        float32 massBody = m_bodies[i]->GetMass();
        b2Vec2 comBody = m_bodies[i]->GetWorldCenter();
        sum_COMs += massBody * comBody;
        total_mass += massBody;
    }
    return (1.0f / total_mass) * sum_COMs;
}

float Creature::jacobianTranspose(b2Vec3 positionOfAxisLocal, b2Vec3 axisOfRotationLocal, b2Vec3 positionApplyForce, int ID_RIGIDBODY, b2Vec3 forceToApply) {
    // Convertir la position locale de l'articulation en position dans le monde
    b2Vec2 positionOfAxisLocal2D (positionOfAxisLocal.x,positionOfAxisLocal.y);
    b2Vec2 positionOfAxisInWorld2D = b2Mul(m_bodies[ID_RIGIDBODY]->GetTransform(),positionOfAxisLocal2D);
    b2Vec3 positionOfAxisInWorld (positionOfAxisInWorld2D.x,positionOfAxisInWorld2D.y,0.0f);
	// Convertir l'orientation de l'axe de rotation locale dans le monde (rien a faire en 2D)
	b2Vec3 axisOfRotationWorld = axisOfRotationLocal;
	// Calculer le moment articulaire le long de l'axe de rotation (formule de la transposee de Jacobienne)
	float jointTorque = b2Dot(b2Cross(axisOfRotationWorld,(positionApplyForce - positionOfAxisInWorld)),forceToApply);
	// Retourner le moment articulaire
	return jointTorque;
}


void Creature::applyJump(float strength, float duelForceBalance) {
    b2Body* body = m_bodies[PIED];

    b2Vec2 v = body->GetLinearVelocity();
    body->SetLinearVelocity(b2Vec2(duelForceBalance, strength));
}

void Creature::setDuelForce(float f) {
    m_duelForce = f;
}