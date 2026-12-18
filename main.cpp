#include "raylib.h"
#include "classes/player/player.h"
#include "classes/scenes/scene.h"
#include "classes/utilities/sceneManager.h"
#include "classes/utilities/globalVariables.h"
#include "classes/utilities/levelLoader.h"
#include "classes/utilities/renderResources.h"
#include "classes/projectiles/projectile.h"
#include "classes/items/healthPotion.h"
#include "classes/items/manaPotion.h"
#include "classes/items/weapon.h"
 
// For VerySleepy Profiling
// mingw32-make clean
// mingw32-make BUILD_MODE=PROFILE

// Fix npc interact rect

// Flesh out weapon swing and attack
// Make sure to emit event of enemy killed when doing melee

// Finish inventory interactions:
// Unequip items
// Check for click collision on other equipment slots

// Fix level loader out positions for level 3

// Change health and mana potions to be prefabs within consumables?

// Make maps bigger

// Enemeies need a inventory of dropped items
// My guess is roll on enemy death an inventory 
// Each enemy type will have a drop table
// Weight the loot 
// Randomoly roll for loot at death
// Use on EnemyKilled event to spawn a corpse version at the location
// Need UI for dead enemy inventory

// Look into cleanup for corpses
// If a corpse is empty, remove it from the game
 
// What if its not empty? keep it until level unload?
// Probably fine to use this method tbh

// TODO NEXT

// Create a vector for completed quests
// Create a journel UI for looking at quests
// Allow setting a quest active
// Update scenemanager active quest drawing to reflect

// QUEST JOURNAL
// Active quest should be white
// Completed quest should be grey or darker

// Create event system and tie everything into it
// EVENTS:
//		EnemyKilled(EnemyType, DamageType)
//		ItemPickedUp(Item ID)
//		LevelLoad(Level)
//		NpcInteraction / Dialogue Index?
//		LevelUp(Current player level)

// QUEST SYSTEM

// First Quest
// QuestID: SaveBlacksmith
// Name: A knight is needed

// Objectives:
//	Kill the three goblins
// 	Talk to the Blacksmith

// Reward: 
//	1 Health Potion
//	1 Gold Coin???

// Emit events at the actual game actions.
// Send a kill event when an enemy changes from alive to dead, exactly once. Send a pickup event only after the inventory accepts the item. Melee and spell hits both need to pass along their damage type; the current damage calls only pass an amount.

// Represent quests as objectives with progress.
// Each objective needs a type, a target count, current progress, and optional filters like “fire damage” or “health potion.” A quest can contain one or more objectives. Start with count-based objectives; add more complicated rules only when you need them.

// Add a quest manager to connect events and objectives.
// It should hold the quests and their states, receive events, and update every matching objective in active quests. Keep this logic out of the enemy, item, and player classes.

// Handle completion once.
// When all objectives are done, mark the quest complete and trigger its reward or other completion effect once—not every frame. Decide how quests become active and whether completed quests can be repeated.

// Add the UI and save/load afterward.
// First verify progress internally or with temporary debug output. Once the rules work, show quest status in the UI. Save/load can come later; it will need to store quest states and objective progress.

// Useful checks as you build
// A hit that doesn’t kill an enemy doesn’t count as a kill.
// One enemy death counts only once, including if more damage is applied afterward.
// A fire-kill objective doesn’t count melee or frost kills.
// A full inventory doesn’t produce an item-pickup event.
// Two active quests can both progress from the same event, but only when their filters match.
// Inactive or already-completed quests don’t progress.

// Add state to structures
// Create fake light source?
// Look into scaling alpha of textures higher??

// Change inventory rec and character panel to properly account for fullscreen
// Change all UI widths and heights to get a good looking fullscreen

// Create new UI artwork that looks more simple, less flashy

// Think of a theme

// Flesh out MiniMap
// This is going to suck

// Create artwork for scene floors
// Implement drawing this texture in place of the current ground implementation

// Create a enum class for holding scenes that should NOT be effected by day/night
// Check if current scene is not in enum class?
// Render day night cycle properly
// Else just keep incrementing time

// Move Action bars to be:
//		G_VARS.WIDTH / 2.0f (+/-) offSet (+/-) m_ActionBar.width * G_VARS.WIDTH_SCALE;?:
// I think, might be wonky with scaling but we will see

// Remove magic numbers from SceneManager

// Bind MINIMAP display to key press

// Remove all spells from player and set them to a locked state
// Later on change locked state to unlock

// Change Action Bar sizes and location
// Change artwork to easily include ui element effects on the "card" 

// Add on hover effect to equiped spell and weapon on action bar
// Take into account stats + base_damage for stat display
// Show cooldown on that card + player_spellCooldown

// Move ALL artwork to main artwork folder
// On github, create new branch that only has artwork and the executable
// in gitignore, ignore all files that are NOT .exe and the artwork folder
// MAYBE? would be very annoying keeping track of two?

// Add cooldown time and currentCooldown timer as DrawText on Spell Action Bar

// Think about adding identifier to spell effects
// Implement explosion, shock, freeze, and fire
// Explosion:
//		Create a bounding box that is thin and wide
//		Secondary check for damage on that bounding box somewhere somehow
// Shock:
//		Freeze enemy ai for a duration based on tier?
// Freeze:
//		Modify enemy attack speed and movement speed
// Fire:
//		Apply state to enemy, causing damage for duration

// Create a rect for the items in our inventory to interact with 
// Check for collision on click in scene.cpp 
// Create new gui for unequipping items
// Call move on pointers BACK into inventory 

// TODO Add more debug keybinds PUH-LEASE!
// Unbind chicken mode from down key
// Make downkey lower whatever up key increases
// Rename and create new player variables,

// What does this mean???
// We need a base value variable for player stats
// We also need changing variables for our player stats

// TODO Fix level 3 from using player height with level loader

// TODO Create new controls and update control list/readme :D

// TODO Redo our shared pointers BACK into unique pointers since we do NOT need no shared pointers
// We need some other way of creating a duplicate of items for selected item...
// Unless we can call move on the item in inventory to move it into the selected item
// I dont know how that would effect our inventory though since its a map...
// For now shared pointers work without introducing too much overhead but will look into

// TODO Remove public member variables from player class and add in getters/setters

// TODO Add in the ability to unequip items/weapons
// TODO Add in the ability to equip equipment and auto un-equip currently equipped items
// Add checks for clicking on an item when that slot is already taken up
// Prompt to equip new item
// If so, move the currently equipped item back to inventory and move the selected item to the slot

// TODO Make a stat for spell cooldown? for jewelry pieces to effect
// Think more about how we want stats to be effected by what slots?

// TODO Create two functions for the rendering of melee weapons and wands
// Make sure to include them when calling swing/cast 
// Each one will need a timer for rendering the image of the weapon
// Melee weapon will need a swing while its being rendered
// Make sure to use the vector from player->cursor when rendering to have it look like its 'rotated' properly

// TODO Make weapon class for real ;-;
// Weapon should rotate around player fixed distance
// Weapon should have a facing direction based off of mouse on right or left
// Weapon should swing
// On swing we should create the hitbox where the weapon is...BE GENEROUS

// TODO Break up entity class so enemys can be prefabs and same with npcs

// TODO Add npc interaction into each scene individually so we can force certain interactions
// Maybe add in an extra button press to accept a 'quest' so that you cant spam through and miss instructions
// Dunno if we really need this tbh, with ActiveQuest in now

// TODO Fix our structure ids for trees and mine-able stone at least
// Do we need another enum class for resource vs non-resource?
// should be using that id later to give resources

// TODO Fix all collider creations to use colliderMin inside of colliderMax, refactor how we calculate our sizes (HOUSE CLASS NEEDS THIS CURRENTLY)
// Probably need to fix this with entity class once we refactor it whenever that will be

// TODO When doing quest system, create a pointer to the active quest to display it in sceneManager
// Might not do this, could have something more simple instead...idk

// TODO Create player textures
// Resize player && || Trees for better sizes

// TODO New main menu artwork :D add in new trees and hopefully new enemy models

// TODO Think about how to add enemy sounds,
// How would we have multiple enemy audios in a scene with the easy method though?
// Option 1.) EASY - Add a sound parameter to enemy class for audio
// 		  1a.) Create static sounds in scene loading and pass by reference
// Option 2.) HARD - Break-up entity class like items and projectiles
//		  2a.) Create enemy prefabs that come with their own sounds and stats

// TODO Think about our wall situation
// Make Bottom wall half height roughly, little bit taller than map offset
// Needs to be billboard/entity, could make a new class for it
// Needs a textures that will stretch nicely
// Needs to look good from ORTHOGRPAHIC and PERSPECTIVE

void LoadGlobalTexturesAndAudio();

int main(){
	SetConfigFlags(FLAG_VSYNC_HINT);
	InitWindow(G_VARS.WIDTH, G_VARS.HEIGHT, "Knight's Journey!");
	InitAudioDevice();
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);

	G_VARS.MONITOR = GetCurrentMonitor();
	G_VARS.FULLSCREEN_WIDTH = GetMonitorWidth(G_VARS.MONITOR);
	G_VARS.FULLSCREEN_HEIGHT = GetMonitorHeight(G_VARS.MONITOR);

	LoadGlobalTexturesAndAudio();

	// Player Variables
	Texture2D playerTex = LoadTexture("classes/player/artwork/player_idle.png");
	// Texture2D playerTex = LoadTexture("classes/player/artwork/Phin_Player_W.png");
	Vector3 playerPos = { 0.0f, 1.0f, 4.9f };

	// Player Instantiation
	Player* player = new Player(playerTex, G_VARS.PLAYER_SIZE, playerPos, G_VARS.RIGHT, true, G_VARS.PLAYER_ID);

	//-------------------------------------SCENE SETUP---------------------------------
	Scene::SetPlayer(player);
	Projectile::SetPlayer(player);

	SceneManager::GetInstance().ChangeScene(G_VARS.MAIN_MENU);

//-------------------------------------MAIN LOOP-----------------------------------
	while(G_VARS.RUNNING){
		float dT = GetFrameTime();

		if(WindowShouldClose()){
			G_VARS.RUNNING = false;

		}

		// Update
		SceneManager::GetInstance().Update(dT);

		// Draw
		SceneManager::GetInstance().Draw();

	}

	CloseAudioDevice();

	RenderResources::UnloadAlphaCutoutShader();
	CloseWindow();

}

void LoadGlobalTexturesAndAudio(){
	// These are 'Permanent' member variables that are used through the game lifetime
// Create a function/manager class to load in all of these textures{
// Weapons
	WoodenSword::m_WoodenSword = LoadTexture("classes/weapons/artwork/woodSword.png");

// Spells
	// Fireball
	Fireball::m_Fireball = LoadTexture("classes/projectiles/artwork/fireball_animated.png");
	Fireball::m_FireballSound = LoadSound("audio/spells/fireball.wav");
	Fireball::m_FireballExplosionSound = LoadSound("audio/spells/fireball_explosion.wav");

	// ForstOrb
	FrostOrb::m_FrostOrb = LoadTexture("classes/projectiles/artwork/frostorb_animated.png");
	FrostOrb::m_FrostOrbSound = LoadSound("audio/spells/frostorb.wav");
	FrostOrb::m_FrostOrbHitSound = LoadSound("audio/spells/frostorb_hit.wav");

	// LightningBolt
	LightningBolt::m_LightningBolt = LoadTexture("classes/projectiles/artwork/lightningbolt_animated.png");
	LightningBolt::m_LightningBoltSound = LoadSound("audio/spells/lightningorb.wav");
	LightningBolt::m_LightningBoltZapSound = LoadSound("audio/spells/lightningbolt_zap.wav");

	// Items
	HealthPotion::m_HealthPotionTex = LoadTexture("classes/items/artwork/healthPotion.png");
	ManaPotion::m_ManaPotionTex = LoadTexture("classes/items/artwork/manaPotion.png");

	// SceneManager
	SceneManager::m_ItemCardTex = LoadTexture("classes/utilities/artwork/ui/ItemCardBackground.png");
	SceneManager::m_InventoryTex = LoadTexture("classes/utilities/artwork/ui/InventoryBackground.png");
	SceneManager::m_DialogueTex = LoadTexture("classes/utilities/artwork/ui/DialogueBackground.png");
	SceneManager::m_ActionBarTex = LoadTexture("classes/utilities/artwork/ui/ActionBarBackground.png");
	SceneManager::m_CharacterPanelTex = LoadTexture("classes/utilities/artwork/ui/CharacterPanelBackground.png");
	SceneManager::m_BorderTex = LoadTexture("classes/utilities/artwork/ui/Border.png");

	// Scene
	Scene::m_PickUpAudio = LoadSound("audio/interaction/item_pickup.wav");

	// Level Loader
	LevelLoader::m_TransitionSound = LoadSound("audio/levelChange/levelExit.wav");

	// Player 
	// TODO add new sounds for using/equipping items
	Player::m_InventoryOpen = LoadSound("audio/ui/inventory_open.wav");
	Player::m_InventoryClose = LoadSound("audio/ui/inventory_close.wav");
	Player::m_WalkingSound = LoadSound("audio/player/walking.wav");
	Player::m_RunningSound = LoadSound("audio/player/running.wav");
	RenderResources::LoadAlphaCutoutShader();

	// GLOBAL STATIC VARIABLE
	G_VARS.FONT = LoadFont("font/ladyRadical.ttf");

//}
}