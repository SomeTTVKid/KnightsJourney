#pragma once
#include "classes/utilities/globalVariables.h"
#include "classes/utilities/events.h"
#include "classes/items/item.h"
#include <optional>

struct KillRequirement{
    std::optional<GlobalVariables::EnemyTypes> enemyType;
};

struct PickupRequirement{
    Item::ItemID itemID;
};

using ObjectiveRequirements = std::variant<KillRequirement, PickupRequirement>;

struct QuestObjective{
    std::string description;
    ObjectiveRequirements requirements;
    int targetCount{1};
    int progress{0};
};

enum class QuestStatus{
    Available,
    Active,
    Complete,
    Failed,
    Locked
};

class Quest : public EventHandler{
    public:
        Quest(int id, std::string name, std::vector<QuestObjective> objectives)
            : m_QuestID(id),
            m_QuestName(std::move(name)),
            m_QuestStatus(QuestStatus::Available),
            m_Objectives(std::move(objectives)) {}

        int GetID() const { return m_QuestID; }
        const std::string& GetName() const { return m_QuestName; }
        QuestStatus& GetStatus() { return m_QuestStatus; }
        const std::vector<QuestObjective>& GetObjectives() const { return m_Objectives; }
        void On(const EnemyKilled& event) override;
        void On(const ItemPickedup& event) override;

    private:
        int m_QuestID;
        std::string m_QuestName;
        QuestStatus m_QuestStatus = QuestStatus::Locked;
        std::vector<QuestObjective> m_Objectives;


};