#pragma once
#include "raylib.h"
#include <string>

class Message{
    public:
        Message(std::string message, Vector3 position, float timeLimit = 2.0f) : 
            m_Text(message), m_WorldPos(position), m_TimeLimit(timeLimit){}

        void Update(float& dT);
        void Draw(Camera3D& camera);
        bool& IsActive(){ return m_Active;}
        void SetActive(bool state){ m_Active = state;}

    private:
        std::string m_Text;
        Vector3 m_WorldPos;
        float m_TimeLimit;
        float m_Timer = 0.0f;
        bool m_Active = true;
};