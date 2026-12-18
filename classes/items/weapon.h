#pragma once
#include "item.h"

class Weapon : public Item{
	public:
		Weapon(Vector3& pos)
			: Item(true, pos){}
		virtual ~Weapon(){
			std::cout << "Weapon Destroyed!" << std::endl;
		}

    private:

};

class WoodenSword : public Weapon{
	public:
		WoodenSword(Vector3& pos) : Weapon(pos){
			m_Texture = m_WoodenSword;
			m_Damage = 1.0f;
			m_ID = ItemID::WEAPON;
			m_TAG = ItemTag::EQUIPMENT;
			m_ItemName = "Wooden Sword";
			m_ItemDescription = "Deals 1 point of damage.";
		};
		~WoodenSword(){
			std::cout << "Wooden Sword Destroyed!" << std::endl;
		};

		static inline Texture2D m_WoodenSword;

};