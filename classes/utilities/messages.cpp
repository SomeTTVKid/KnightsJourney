#include "messages.h"
#include "globalVariables.h"

void Message::Update(float& dT){
    if(m_Active){
        m_Timer += dT;
        if(m_Timer >= m_TimeLimit){
            m_Active = false;
        }
    }
}

void Message::Draw(Camera3D& camera){
    if(m_Active){
        const Vector2 screenPos = GetWorldToScreen(m_WorldPos, camera);
        DrawTextEx(G_VARS.FONT, m_Text.c_str(), screenPos, 38 * G_VARS.WIDTH_SCALE, G_VARS.FONT_SPACING, WHITE);
    }
}