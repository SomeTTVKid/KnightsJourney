#pragma once
#include "raylib.h"
#include "raymath.h"
#include "classes/player/player.h"
#include "classes/utilities/globalVariables.h"
#include "classes/utilities/events.h"

// KEEP IN MIND: Future spells must have static member variable to access mana cost...sorry future me :P
// TODO Change the sizes to remove the need of another static inlined variable?
// Maybe when we instantiate we can add some sort of spell size modifier to the spell
// Somehow would have to know the player member variables...which we are importing player into this class?
// And we have a local pointer to player obj...viable then
// Starts off at 0 and player can increase in slight increments

class Projectile{
	public:
		Projectile(Vector3 pos, Vector3 aimTarget) 
			: m_Position(pos){
				Vector2 aimOffset = { aimTarget.x - pos.x, aimTarget.z - pos.z };
				m_Direction = Vector2Normalize(aimOffset);
				m_Position.x += m_Direction.x * 0.25f;
				m_Position.z += m_Direction.y * 0.25f;
		}
		virtual ~Projectile(){
			std::cout << "Projectile Deleted!" << std::endl;
			PlaySound(m_HitSound);
		};
		KillCause GetKillCause() const { return ProjectileCause{m_ProjectileType, m_ElementEffect};}
		void Update(float& dT);
		void Draw(Camera3D& camera);
		Vector2& GetVector();
		Vector3& GetPos();
		bool& GetState();
		BoundingBox& GetCollider();
		Texture2D& GetTexture();
		const float& ManaCost() const;
		const float& GetDamage() const;
		const float& SpellCooldown() const;
		//
		static inline Player* m_Player = nullptr;
		static void SetPlayer(Player* Player);
		//
		Sound m_CastingSound{};
		Sound m_HitSound{};
	protected:
		Vector3 m_Position;
		Vector2 m_Direction;
		Vector2 m_Size{};
		BoundingBox m_Collider;
		Texture2D m_Texture;
		Color m_Color = WHITE;
		bool m_Alive = true;
		int m_Frame{};
		int m_MaxFrames { 4 };
		float m_LifeTime{};
		float m_CoolDown{};
		float m_Timer { 0.0f };
		float m_Speed { 1.0f };
		float m_Damage { 1.0f };
		float m_UpdateTime = 1.0 / 4.0;
		float m_RunningTime{};
		float m_ManaCost{};
		GlobalVariables::DamageTypes m_DamageType = GlobalVariables::DamageTypes::PROJECTILE;
		GlobalVariables::ProjectileTypes m_ProjectileType = GlobalVariables::ProjectileTypes::SPELL;
		GlobalVariables::Elements m_ElementEffect = GlobalVariables::Elements::NONE;
		
};

class Fireball : public Projectile{
	public:
		Fireball(Vector3 pos, Vector3 aimTarget) 
			: Projectile(pos, aimTarget){
				m_Size = { 0.65f, 0.65f };
				m_Texture = m_Fireball;
				m_LifeTime = 2.0f; 
				m_Speed = 2.5f; 
				m_Damage = 2.0f;
				m_Color = WHITE;
				m_ManaCost = m_SpellCost;
				m_CoolDown = 1.0f;
				m_CastingSound = m_FireballSound;
				m_HitSound = m_FireballExplosionSound;
				m_ElementEffect = GlobalVariables::Elements::FIRE;
		}
		~Fireball(){}
		
		static inline Sound m_FireballSound;
		static inline Sound m_FireballExplosionSound;
		static inline Texture2D m_Fireball;

		static inline float m_SpellCost = 1.0f;

};

class FrostOrb : public Projectile{
	public:
		FrostOrb(Vector3 pos, Vector3 aimTarget) 
			: Projectile(pos, aimTarget){
				m_Size = { 0.75f, 0.75f };
				m_Texture = m_FrostOrb;
				m_LifeTime = 3.5f; 
				m_Speed = 1.2f; 
				m_Damage = 2.5f;
				m_Color = WHITE;
				m_ManaCost = m_SpellCost;
				m_CoolDown = 2.5f;
				m_CastingSound = m_FrostOrbSound;
				m_HitSound = m_FrostOrbHitSound;
				m_ElementEffect = GlobalVariables::Elements::FROST;
		}
		~FrostOrb(){}
		
		static inline Sound m_FrostOrbSound;
		static inline Sound m_FrostOrbHitSound;
		static inline Texture2D m_FrostOrb;

		static inline float m_SpellCost = 1.5f;

};

class LightningBolt : public Projectile{
	public:
		LightningBolt(Vector3 pos, Vector3 aimTarget) 
			: Projectile(pos, aimTarget){
				m_Size = { 0.55f, 0.55f };
				m_Texture = m_LightningBolt;
				m_LifeTime = 1.0f;
				m_Speed = 3.5f;
				m_Damage = 1.5f;
				m_Color = YELLOW;
				m_ManaCost = m_SpellCost;
				m_CoolDown = 0.5f;
				m_CastingSound = m_LightningBoltSound;
				m_HitSound = m_LightningBoltZapSound;
				m_ElementEffect = GlobalVariables::Elements::SHOCK;
			}
			~LightningBolt(){}

			static inline Sound m_LightningBoltSound;
			static inline Sound m_LightningBoltZapSound;
			static inline Texture2D m_LightningBolt;

			static inline float m_SpellCost = 0.5f;

};
