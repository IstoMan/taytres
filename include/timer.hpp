#pragma once

class Timer
{
  private:
    float m_Duration;
    float m_CurrentTime = 0;
    bool m_Done = false;

  public:
    Timer(float duration) : m_Duration(duration)
    {
    }

    void Step(float dt)
    {
        m_CurrentTime += dt;
        if (m_CurrentTime >= m_Duration)
        {
            m_CurrentTime -= m_Duration;
            m_Done = true;
        }
    }

    bool isDone()
    {
        return m_Done;
    }

    void Reset()
    {
        m_CurrentTime = 0;
        m_Done = false;
    }

    float getDuration()
    {
        return m_Duration;
    }

    void SetDuration(float duration)
    {
        m_Duration = duration;
    }
};
