#include "quests.h"
#include <algorithm>

void Quest::On(const EnemyKilled& event){
    if(m_QuestStatus != QuestStatus::Active){
        return;
    }

    for(auto& objective : m_Objectives){
        if(objective.progress >= objective.targetCount){
            continue;
        }

        const auto* requirement = std::get_if<KillRequirement>(&objective.requirements);

        if(!requirement){
            continue;
        }

        if(requirement->enemyType && *requirement->enemyType != event.GetEnemyType()){
            continue;
        }

        objective.progress = std::min(objective.progress + 1, objective.targetCount);

    }

    if(!m_Objectives.empty() && std::all_of(m_Objectives.begin(), m_Objectives.end(), [](const QuestObjective& objective){
        return objective.progress >= objective.targetCount;
    })){
        m_QuestStatus = QuestStatus::Complete;
    }
}

void Quest::On(const ItemPickedup& event){
    if(m_QuestStatus != QuestStatus::Active){
        return;
    }

    for(auto& objective : m_Objectives){
        if(objective.progress >= objective.targetCount){
            continue;
        }

        const auto* requirement = std::get_if<PickupRequirement>(&objective.requirements);

        if(!requirement || requirement->itemID != event.GetItemID()){
            continue;
        }

        objective.progress = std::min(objective.progress + event.GetQuantity(), objective.targetCount);

    }

    if(!m_Objectives.empty() && std::all_of(m_Objectives.begin(), m_Objectives.end(), [](const QuestObjective& objective){
        return objective.progress >= objective.targetCount;
    })){
        m_QuestStatus = QuestStatus::Complete;
    }
}