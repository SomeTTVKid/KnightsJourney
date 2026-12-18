#include "scene.h"
#include "raylib.h"
#include "classes/entities/entity.h"
#include "classes/player/player.h"
#include "classes/utilities/sceneManager.h"
#include "classes/utilities/globalVariables.h"
#include "classes/utilities/levelLoader.h"
#include "classes/scenes/levelStates.h"
#include "rlgl.h"
#include <algorithm>
#include <format>
#include <iostream>


// For testing quests states and requirements
namespace {
const char* ToString(GlobalVariables::EnemyTypes enemyType) {
	switch (enemyType) {
		case GlobalVariables::EnemyTypes::GOBLIN: return "Goblin";
		case GlobalVariables::EnemyTypes::KNIGHT: return "Knight";
	}
	return "Unknown enemy";
}

const char* ToString(GlobalVariables::ProjectileTypes projectileType) {
	switch (projectileType) {
		case GlobalVariables::ProjectileTypes::SPELL: return "Spell";
		case GlobalVariables::ProjectileTypes::ARROW: return "Arrow";
	}
	return "Unknown projectile";
}

const char* ToString(GlobalVariables::Elements element) {
	switch (element) {
		case GlobalVariables::Elements::NONE: return "None";
		case GlobalVariables::Elements::FIRE: return "Fire";
		case GlobalVariables::Elements::FROST: return "Frost";
		case GlobalVariables::Elements::SHOCK: return "Shock";
	}
	return "Unknown element";
}

const char* ToString(Item::ItemID itemID) {
	switch (itemID) {
		case Item::ItemID::HEALTH_POTION: return "Health Potion";
		case Item::ItemID::MANA_POTION: return "Mana Potion";
		case Item::ItemID::HELMET: return "Helmet";
		case Item::ItemID::CHEST: return "Chest";
		case Item::ItemID::LEGS: return "Legs";
		case Item::ItemID::WEAPON: return "Weapon";
	}
	return "Unknown item";
}

const char* ToString(QuestStatus status) {
	switch (status) {
		case QuestStatus::Available: return "Available";
		case QuestStatus::Active: return "Active";
		case QuestStatus::Complete: return "Complete";
		case QuestStatus::Failed: return "Failed";
		case QuestStatus::Locked: return "Locked";
	}
	return "Unknown status";
}
}

void Scene::SetInteractText(){
	G_VARS.DISPLAY_TEXT = true;
	Vector2 interactTextSize = MeasureTextEx(G_VARS.FONT, G_VARS.INTERACT_TEXT.c_str(), 28 * G_VARS.WIDTH_SCALE, G_VARS.FONT_SPACING);
	m_WorldSpace = GetWorldToScreen(Scene::m_Player->GetPos(), Scene::m_Camera);
	m_WorldSpace.x = m_WorldSpace.x - interactTextSize.x / 3.0f;
	m_WorldSpace.y = m_WorldSpace.y - 130.0f * G_VARS.HEIGHT_SCALE;
}

void Scene::DrawPopupMessages(){
    for (auto& message : m_PopupMessages) {
        message.Draw(m_Camera);
    }
}

void Scene::DisplayInteractText(){
	DrawTextEx(G_VARS.FONT, G_VARS.INTERACT_TEXT.c_str(), m_WorldSpace, 28 * G_VARS.WIDTH_SCALE, G_VARS.FONT_SPACING, ORANGE);
}

// Build our frame 
void Scene::BuildFrame(){
	m_DrawList.clear();

	// Entities
	for(auto& entity : m_Entities){
		if(entity->GetState()){
			m_DrawList.push_back((DrawableVariant)entity);
		} 	
	}

	// Structures
	if(!m_Structures.empty()){
		for( auto& structure : m_Structures){
			if(structure->GetState()){
				m_DrawList.push_back(structure.get());
			}
		}
	}

	// Level Loaders
	for( auto& loader : m_LevelLoaders){
		m_DrawList.push_back((DrawableVariant)loader);
	}
	
	// Npcs
	if(!m_Npcs.empty()){
		for( auto& npc : m_Npcs){
			if(npc && npc->GetState()){
				m_DrawList.push_back(npc.get());
			}
		}
	}

	// Enemies
	if(!m_Enemies.empty()){
		for( auto& enemy : m_Enemies){
			if(enemy && enemy->GetState()){
				m_DrawList.push_back(enemy.get());
			}	
		}
	}

	// Items
	if(!m_Items.empty()){
		for( auto& item : m_Items){
			if(item && item->GetState()){
				m_DrawList.push_back(item.get());
			}
		}
	}

	// Player
	// Checking if current scene isnt Main Menu
	if(SceneManager::GetInstance().GetSceneID() != 0){
		m_DrawList.push_back((DrawableVariant)m_Player);
	} 

	// Projectiles
	if(!m_Projectiles.empty()){ 
		for(const auto& projectile : m_Projectiles){
			if(projectile && projectile->GetState()){
				m_DrawList.push_back(projectile.get());
			} 
		}
	} 

	// Sort
	SceneManager::DepthBuffer(m_DrawList);
}

void Scene::SetPlayer(Player* Player){
	m_Player = Player;
}

void Scene::Load(){
	if(IsMusicValid(m_LevelMusic)){
		SetMusicVolume(m_LevelMusic, G_VARS.VOLUME);
	}
}

void Scene::Update(float& dT){
	if(IsMusicValid(m_LevelMusic)){
		UpdateMusicStream(m_LevelMusic);
	}

	// TODO: REMOVE TESTING KEYBIND LATER
	if(IsKeyPressed(KEY_L)){
		std::cout << m_PopupMessages.size() << std::endl;
	}

	if(IsKeyPressed(KEY_E)){
		for( auto& loader : Scene::m_LevelLoaders){
			if(CheckCollisionBoxes(Scene::m_Player->GetCollider(), loader->GetInteractCollider())){
				m_Player->GetSpawnPoint() = loader->GetOutPos();
				loader->MoveScene();
				return;
			}
		}

		for( auto& npc : Scene::m_Npcs){
			if(CheckCollisionBoxes(Scene::m_Player->GetCollider(), npc->GetInteractCollider())){
				G_VARS.IN_DIALOGUE = true;
				Scene::npcInDialogue = npc.get();
				return;
			}
		}
	}

	// Setting Camera Position Out of Main Menu
	if(SceneManager::GetInstance().GetSceneID() != 0){
		Vector3 cameraOffset = { 0.0f, 10.0f, 10.0f }; 
		m_Camera.position = Vector3Add(m_Player->GetPos(), cameraOffset);
		m_Camera.target = m_Player->GetPos();
		// Opacity RayCast
		m_OpacityRay.position = m_Camera.position;
		Vector3 m_RayTarget = Vector3Subtract(m_Camera.target, m_Camera.position);
		// m_RayTarget.x += 0.5f;
		m_OpacityRay.direction = Vector3Normalize(m_RayTarget);
	}else{
		m_Camera.target = {0.0f, 0.0f, 0.0f};
		m_Camera.position = { 0.0f, 10.0f, 10.0f };
		m_Camera.up = { 0.0f, 1.0f, 0.0f };         
		m_Camera.fovy = 35.0f;                         
		m_Camera.projection = CAMERA_PERSPECTIVE;    
	}

// Updating Vectors & Collision Checks
	if(!m_PopupMessages.empty()){
		std::erase_if(m_PopupMessages, [](Message& message){
			return !message.IsActive();
		});

		for( auto& message : m_PopupMessages){
			if(message.IsActive()){
				message.Update(dT);
			}
		}
	}
	// Entities
	// TODO Make sure to update this when done with refactor
	if(!m_Entities.empty()){
		std::erase_if(m_Entities, [](const auto& entity) {
			return !entity->GetState();
		});

		for( auto& entity : m_Entities){
			if(entity && entity->GetState()){
				entity->Update(dT);
				// Turn objects transparent
				m_StructureCollision = GetRayCollisionBox(m_OpacityRay, entity->GetCollider());
				if(m_StructureCollision.hit){
					entity->m_Color.a = 100;
				}else{
					if(entity->m_Color.a != 255){
						entity->m_Color.a = 255;
					}
				}
				// Collision Checks
				if(entity->HasCollider()){
					if(CheckCollisionBoxes(m_Player->GetCollider(), entity->GetCollider())){
						m_Player->GetPos() = m_Player->GetLastPos();
						break;
					}
				}
			}
		}
	}

	if(!m_Structures.empty()){
		std::erase_if(m_Structures, [](const auto& structure) {
			return !structure->GetState();
		});

		for( auto& structure : m_Structures){
			if(structure && structure->GetState()){
				structure->Update(dT);
				// Turn objects transparent
				if(structure->HasCollider()){
					// Collision Checks
					if(CheckCollisionBoxes(m_Player->GetCollider(), structure->GetCollider())){
						m_Player->GetPos() = m_Player->GetLastPos();
					}

					// Ray collision detection
					m_StructureCollision = GetRayCollisionBox(m_OpacityRay, structure->GetCollider());
					m_LeavesCollision = GetRayCollisionBox(m_OpacityRay, structure->GetCurrentLeavesCollider());
					if(m_StructureCollision.hit || m_LeavesCollision.hit){
						// Opacity level
						structure->m_Color.a = 80;
					}else{
						if(structure->m_Color.a != 255){
							structure->m_Color.a = 255;
						}
					}

					if(CheckCollisionBoxes(m_Player->GetCollider(), structure->GetInteractCollider()) && (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))){
						if(m_Player->m_ToolSwung != true){
							// Woodcutting Section
							if(m_Player->m_AxeEquipped && static_cast<int>(structure->GetID()) == 0){
								if(structure->IsDepleted() != true && structure->GetHealth() > 0 && m_Player->m_AxeTier >= structure->GetTier()){
									// 10 is the max axeTier achievable...maybe a secret later could increase it or a quest
									// TODO combine all of this into a function perhaps?
									// Would look a lot cleaner than what we have right now
									structure->TakeDamage(m_Player->m_AxeTier + 10.0f / 10.0f);
									m_Player->m_ToolSwung = true;

									std::string popupText = std::format("{:.2f}/{:.2f}", structure->GetHealth(), structure->GetMaxHealth());
									Vector3 popupPosition = structure->GetPos();
									m_PopupMessages.emplace_back(popupText, popupPosition);
									
								}
								else if(m_Player->m_AxeTier < structure->GetTier()){
									std::string popupText = "Axe tier is not high enough.";
									Vector3 popupPosition = structure->GetPos();
									m_PopupMessages.emplace_back(popupText, popupPosition);	
								}
								else{
									std::string popupText = "This resource is depleted!";
									Vector3 popupPosition = structure->GetPos();
									m_PopupMessages.emplace_back(popupText, popupPosition);	
								}
								break;
							}
							// TODO Mining Section 
						} 
					}
				}
			}
		}
	}

	// Level Loaders
	for( auto& loader : m_LevelLoaders){
		loader->Update(dT);

		if(CheckCollisionBoxes(Scene::m_Player->GetCollider(), loader->GetInteractCollider())){
			SetInteractText();
			break;
		}else{
			G_VARS.DISPLAY_TEXT = false;
		}

	}

	// Enemies
	if(!m_Enemies.empty()){
		std::erase_if(m_Enemies, [](const auto& enemy) {
			return !enemy->GetState();
		});

		for( auto& enemy : m_Enemies){
			if(enemy && enemy->GetState()){
				enemy->Update(dT);
			}
		}
	}

	// Npcs
	if(!m_Npcs.empty()){
		std::erase_if(m_Npcs, [](const auto& npc) {
			return !npc->GetState();
		});

		for( auto& npc : m_Npcs){
			if(npc && npc.get()->GetState()){
				npc->Update(dT);
				if(CheckCollisionBoxes(m_Player->GetCollider(), npc->GetInteractCollider())){
					SetInteractText();
					G_VARS.DISPLAY_TEXT = true;
				}

				if(CheckCollisionBoxes(m_Player->GetCollider(), npc->GetCollider())){
					m_Player->GetPos() = m_Player->GetLastPos();
					break;	
				}
			}
		}
	}

	// Projectiles
	if(!m_Projectiles.empty()){
		std::erase_if(m_Projectiles, [](const auto& projectile) {
			return !projectile->GetState();
		});
		
		for (auto& projectile : m_Projectiles){
			if(projectile->GetState()){
				projectile->Update(dT);

				// Collision with enemies
				for( auto& enemy : m_Enemies){
					if(enemy->GetState()){
						if(CheckCollisionBoxes(projectile->GetCollider(), enemy->GetCollider())){
							const bool wasAlive = enemy->GetState();
							const Vector3 enemyLastPos = enemy->GetPos();

							enemy->TakeDamage(projectile->GetDamage());
							enemy->GetPos().x += projectile->GetVector().x * 10.0f * dT;
							enemy->GetPos().z += projectile->GetVector().y * 10.0f * dT;

							if(wasAlive && !enemy->GetState()){
								EnemyKilledInfo info{
									enemy->GetEnemyType(),
									enemyLastPos,
									projectile->GetKillCause()
								};

								m_Events.push_back(std::make_unique<EnemyKilled>(info));
							}

							projectile->GetState() = false;

							std::string popupText = std::format("{:.2f}", projectile->GetDamage());
							Vector3 popupPosition = enemy->GetPos();
							m_PopupMessages.emplace_back(popupText, popupPosition);
							break;
						}
					}

				}

				// Collision with structures
				// for( auto& structure : m_Structures){
				// 	if(CheckCollisionBoxes(projectile->GetCollider(), structure->GetCollider())){
				// 		projectile->GetState() = false;
				// 		break;
				// 	}
				// }

				// Collision with npcs
				for( auto& npc : m_Npcs){
					if(CheckCollisionBoxes(projectile->GetCollider(), npc->GetCollider())){
						projectile->GetState() = false;
						break;
					}
				}
			}
		}
	}

	// Items
	if(!m_Items.empty()){
		for(auto& item : m_Items){
			if(item && item->GetState()){
				if(CheckCollisionBoxes(m_Player->GetCollider(), item->GetCollider())){
					SetInteractText();
					if(IsKeyPressed(KEY_E)){
						if(m_Player->GetInventory().size() < m_Player->GetInventoryMaxSize()){
							const ItemPickedupInfo pickupInfo{
								item->GetID(),
								item->GetPos(),
								1
							};

							item->GetState() = false;
							m_Player->AddToInventory(item);
							m_Events.push_back(
								std::make_unique<ItemPickedup>(pickupInfo)
							);

							auto itemToRemove = std::find(m_Items.begin(), m_Items.end(), item);
							m_Items.erase(itemToRemove);
							PlaySound(m_PickUpAudio);
							break;
						}else{
							// Setup check here so we can still pick up items that stack that we already have
							std::string popupText = "Inventory is full!";
							Vector3 popupPosition = m_Player->GetPos();
							m_PopupMessages.emplace_back(popupText, popupPosition);
							break;
						}
					}
				}
			}
		}
	}

	// Inventory Interaction
	if(G_VARS.INVENTORY_OPEN && !m_Player->GetInventory().empty()){
		if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			// TEMP
			// TODO Update this later after we update the use and dlt buttons into scenemanager header
			Rectangle UseBtn = {
				G_VARS.WIDTH / 2.0f - ((350 * G_VARS.WIDTH_SCALE) / 2.0f) + 30 * G_VARS.WIDTH_SCALE, 
				G_VARS.HEIGHT / 1.8f + 250 * (G_VARS.HEIGHT_SCALE / 2.0f) - 60 * G_VARS.HEIGHT_SCALE, 
				75 * G_VARS.WIDTH_SCALE, 
				60 * G_VARS.HEIGHT_SCALE
			};

			Rectangle DltBtn = {
				G_VARS.WIDTH / 2.0f - ((350 * G_VARS.WIDTH_SCALE) / 2.0f) + 350 * G_VARS.WIDTH_SCALE - 120 * G_VARS.WIDTH_SCALE, 
				G_VARS.HEIGHT / 1.8f + 250 * G_VARS.HEIGHT_SCALE / 2.0f - 60 * G_VARS.HEIGHT_SCALE,
				75 * G_VARS.WIDTH_SCALE, 
				60 * G_VARS.HEIGHT_SCALE
			};

			// Check for collisionPointRec here
			Vector2 mousePos = GetMousePosition();
			for( auto& [item, itemCount] : m_Player->GetInventory()){
				// TODO Make sure to check for buttons later before breaking
				// So that we dont clear selectedItem pointer before interacting!
				if(CheckCollisionPointRec(mousePos, item->GetRect())) {
					G_VARS.ITEM_SELECTED = true;
					// Might need to make selected item a vector? and just clear it after unselecting an item???
					// Might need a shared pointer to make this work?
					m_SelectedItem = item; 
					// TODO Maybe remove this break call and seperate the checks for the buttons?
					break;
				}else if(CheckCollisionPointRec(mousePos, UseBtn)){
					// Use the currently selected item (may be null)
					m_Player->UseItem(m_SelectedItem);
					break;
				}else if(CheckCollisionPointRec(mousePos, DltBtn)){
					if(m_SelectedItem){
						m_Player->RemoveFromInventory(m_SelectedItem);
					}
					break;
				}else{
					m_SelectedItem = nullptr;
				}
			}
		}
	}

	if(G_VARS.CHARACTER_PANEL){
		// TODO Implement interactions here while also checking if items are in correct slots....
		if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			// Create a function that takes an item
			// Make the function draw an ui interface for interacting
			// We want two buttons to show
			// Unequip
			// Inspect
			// Inspect will set our scene m_SelectedItem ptr to the item
			// Unequip will just move the ptr from the slot to the inventory
			// Want border to show around slot we have clicked on just like selecting item in inventory

			Vector2 mousePos = GetMousePosition();
			if(CheckCollisionPointRec(mousePos, SceneManager::GetInstance().GetMeleeSlotRec()) && m_Player->GetMeleeWeapon()){
				std::cout << "Clicked on melee weapon slot" << std::endl;
			}else if(CheckCollisionPointRec(mousePos, SceneManager::GetInstance().GetWandSlotRec()) && m_Player->GetWandWeapon()){
				std::cout << "Clicked on wand slot" << std::endl;
			}else if(CheckCollisionPointRec(mousePos, SceneManager::GetInstance().GetNecklaceSlotRec()) && m_Player->GetNecklaceSlot()){
				std::cout << "Clicked on necklace slot" << std::endl;
			}else if(CheckCollisionPointRec(mousePos, SceneManager::GetInstance().GetRing01SlotRec()) && m_Player->GetRing01Slot()){
				std::cout << "Clicked on ring01 slot" << std::endl;
			}else if(CheckCollisionPointRec(mousePos, SceneManager::GetInstance().GetRing02SlotRec()) && m_Player->GetRing02Slot()){
				std::cout << "Clicked on ring02 slot" << std::endl;
			}
		}
		
	}

	// Regeneration
	if(Scene::m_Player->GetHealth() < Scene::m_Player->GetMaxHealth()){
		Scene::m_Player->GetHealth() = std::clamp(Scene::m_Player->GetHealth() += Scene::m_Player->GetHealthRegen() * dT, 0.0f, Scene::m_Player->GetMaxHealth());
	}

	if(Scene::m_Player->GetMana() < Scene::m_Player->GetMaxMana()){
		Scene::m_Player->GetMana() = std::clamp(Scene::m_Player->GetMana() += Scene::m_Player->GetManaRegen() * dT, 0.0f, Scene::m_Player->GetMaxMana());
	}

	Scene::m_Player->Update(dT);

	// Quest event handler
	if(!m_Events.empty()){
		for(const auto& event : m_Events){
			for(auto& quest : Scene::m_Player->GetQuests()){
				std::vector<int> previousProgress;
				previousProgress.reserve(quest.GetObjectives().size());
				for (const auto& objective : quest.GetObjectives()) {
					previousProgress.push_back(objective.progress);
				}
				const QuestStatus previousStatus = quest.GetStatus();

				event->Dispatch(quest);

				bool loggedQuestHeader = false;
				const auto& objectives = quest.GetObjectives();
				for (size_t i = 0; i < objectives.size(); ++i) {
					const auto& objective = objectives[i];
					if (objective.progress == previousProgress[i]) {
						continue;
					}

					if (!loggedQuestHeader) {
						std::cout << "[Quest] " << quest.GetName()
							<< " (ID " << quest.GetID() << ")\n";
						loggedQuestHeader = true;
					}

					std::cout << "  " << objective.description << ": "
						<< objective.progress << "/" << objective.targetCount << '\n';
				}

				if (quest.GetStatus() != previousStatus) {
					if (!loggedQuestHeader) {
						std::cout << "[Quest] " << quest.GetName()
							<< " (ID " << quest.GetID() << ")\n";
					}
					std::cout << "  Status: " << ToString(previousStatus)
						<< " -> " << ToString(quest.GetStatus()) << '\n';
				}
			}
		}
		m_Events.clear();
	}
}

void Scene::Draw(){
	BuildFrame();

	// Draw
	for(const auto& drawable : m_DrawList) {
		std::visit([&](auto* obj) {
			obj->Draw(Scene::m_Camera);
		}, drawable);
	}
}

void Scene::Unload(){
    for( auto& entity : m_Entities){
        delete entity;
    }

	if(npcInDialogue != nullptr){
		npcInDialogue = nullptr;
	}

	if(m_SelectedItem != nullptr){
		m_SelectedItem = nullptr;
	}

	for( auto& loader : m_LevelLoaders){
		delete loader;
	}

	if(IsSoundValid(m_LevelEnterAudio)){
		UnloadSound(m_LevelEnterAudio);
		m_LevelEnterAudio = {};
	}
	if(IsSoundValid(m_LevelExitAudio)){
		UnloadSound(m_LevelExitAudio);
		m_LevelExitAudio = {};
	}

	if(IsMusicValid(m_LevelMusic)){
		UnloadMusicStream(m_LevelMusic);
		m_LevelMusic = {};
	}

	m_WorldSpace = {};
	G_VARS.INVENTORY_OPEN = false;
	G_VARS.IN_DIALOGUE = false;
	G_VARS.DISPLAY_TEXT = false;
	G_VARS.ITEM_SELECTED = false;
	G_VARS.CHARACTER_PANEL = false;
	m_Player->m_AxeEquipped = false;

    m_Entities.clear(); 
	m_DrawList.clear();
	m_LevelLoaders.clear();
	m_Projectiles.clear();
	m_Enemies.clear();
	m_Npcs.clear();
	m_Items.clear();
	m_Structures.clear();
	m_PopupMessages.clear();
	m_Events.clear();
}