#pragma once
#include "globalVariables.h"
#include "classes/items/item.h"
#include <variant>

class EnemyKilled;
class ItemPickedup;

class EventHandler{
    public:
        virtual ~EventHandler() = default;

        virtual void On(const EnemyKilled&){}
        virtual void On(const ItemPickedup&){}
};

class Event {
    public:
        explicit Event(Vector3 position) : m_Pos(position) {}
        virtual ~Event() = default;

        virtual void Dispatch(EventHandler& handler) const = 0;

        Vector3 GetPosition() const { return m_Pos; }

    private:
        Vector3 m_Pos;
};

struct MeleeCause {};

struct ProjectileCause {
    GlobalVariables::ProjectileTypes type;
    GlobalVariables::Elements element{GlobalVariables::Elements::NONE};
};

using KillCause = std::variant<MeleeCause, ProjectileCause>;

struct EnemyKilledInfo {
    GlobalVariables::EnemyTypes enemyType;
    Vector3 enemyPos;
    KillCause cause;
};

class EnemyKilled : public Event {
    public:
        explicit EnemyKilled(const EnemyKilledInfo& info)
            : Event(info.enemyPos),
            m_EnemyType(info.enemyType),
            m_Cause(info.cause) {}

        GlobalVariables::EnemyTypes GetEnemyType() const { return m_EnemyType; }
        const KillCause& GetCause() const { return m_Cause; }
        void Dispatch(EventHandler& handler) const override { handler.On(*this); }

    private:
        GlobalVariables::EnemyTypes m_EnemyType;
        KillCause m_Cause;
};

struct ItemPickedupInfo {
    Item::ItemID itemID;
    Vector3 itemPos;
    int quantity{1};
};

class ItemPickedup : public Event {
    public:
        explicit ItemPickedup(const ItemPickedupInfo& info)
            : Event(info.itemPos),
            m_ItemID(info.itemID),
            m_Quantity(info.quantity) {}

        Item::ItemID GetItemID() const { return m_ItemID; }
        int GetQuantity() const { return m_Quantity; }
        void Dispatch(EventHandler& handler) const override { handler.On(*this); }

    private:
        Item::ItemID m_ItemID;
        int m_Quantity;
};

// We need to get the
// Npc talked to
// The level it was in
// The dialogue index?
struct DialogueInfo{

};

class NpcDialogue : public Event{
    public:
    private:
};
