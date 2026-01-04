modded class MissionGameplay
{
    protected Widget m_ZombieHealthBarRoot;
    protected ProgressBarWidget m_ZombieHealthBar;
    protected TextWidget m_ZombieHealthText;
    
    protected string m_LayoutPath = "ZombieHealthBar/gui/layouts/ZombieHealthBar.layout";

    protected Object m_CurrentTarget;
    protected float m_LastRequestTime = 0;

    override void OnUpdate(float timeslice)
    {
        super.OnUpdate(timeslice);

        if (GetGame().IsDedicatedServer()) return;

        // Don't show UI if in menu or inventory
        if (GetGame().GetUIManager().GetMenu())
        {
            if (m_ZombieHealthBarRoot && m_ZombieHealthBarRoot.IsVisible())
                m_ZombieHealthBarRoot.Show(false);
            return;
        }

        PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
        if (!player) return;

        // Lazy Init UI
        if (!m_ZombieHealthBarRoot)
        {
            m_ZombieHealthBarRoot = GetGame().GetWorkspace().CreateWidgets(m_LayoutPath);
            if (m_ZombieHealthBarRoot)
            {
                m_ZombieHealthBar = ProgressBarWidget.Cast(m_ZombieHealthBarRoot.FindAnyWidget("HealthBar"));
                m_ZombieHealthText = TextWidget.Cast(m_ZombieHealthBarRoot.FindAnyWidget("HealthText"));
                m_ZombieHealthBarRoot.Show(false);
            }
        }

        if (!m_ZombieHealthBarRoot) return;

        // Raycast
        vector rayStart = GetGame().GetCurrentCameraPosition();
        vector rayEnd = rayStart + GetGame().GetCurrentCameraDirection() * 50; 
        
        vector contactPos, contactDir;
        int contactComponent;
        set<Object> results = new set<Object>;

        Object targetObj = null;
        if (DayZPhysics.RaycastRV(rayStart, rayEnd, contactPos, contactDir, contactComponent, results, null, player, false, false, ObjIntersectView))
        {
            float closestDist = 99999;
            for (int i = 0; i < results.Count(); i++)
            {
                Object result = results.Get(i);
                if (result.IsInherited(ZombieBase))
                {
                    float dist = vector.Distance(rayStart, result.GetPosition());
                    if (dist < closestDist)
                    {
                        closestDist = dist;
                        targetObj = result;
                    }
                }
            }
        }

        if (targetObj)
        {
            ZombieBase infected = ZombieBase.Cast(targetObj);
            if (infected && infected.IsAlive())
            {
                m_CurrentTarget = infected;
                
                // --- Position Logic ---
                vector headPos = infected.GetPosition();
                headPos[1] = headPos[1] + 1.85; // Offset above head (approx 1.85 meters)
                
                vector screenPos = GetGame().GetScreenPos(headPos);
                
                // Only show if on screen
                if (screenPos[2] > 0) 
                {
                    m_ZombieHealthBarRoot.Show(true);
                    
                    int sx, sy;
                    GetScreenSize(sx, sy);
                    
                    // Convert screen pixels to normalized Widget coordinates (0..1)
                    float finalX = screenPos[0] / sx;
                    float finalY = screenPos[1] / sy;
                    
                    // Center the widget on the target (offset by half size)
                    m_ZombieHealthBarRoot.SetPos(finalX - 0.075, finalY - 0.02); // 0.15 width / 2, 0.04 height / 2
                }
                else
                {
                    m_ZombieHealthBarRoot.Show(false);
                }

                if (GetGame().GetTime() > m_LastRequestTime + 100)
                {
                    infected.RPCSingleParam(ZombieHealthRPC.REQUEST, null, true);
                    m_LastRequestTime = GetGame().GetTime();
                }
            }
            else
            {
                m_CurrentTarget = null;
                m_ZombieHealthBarRoot.Show(false);
            }
        }
        else
        {
            m_CurrentTarget = null;
            m_ZombieHealthBarRoot.Show(false);
        }
    }

    override void OnInit()
    {
        super.OnInit();
        ZombieHealthEvents.OnHealthReceived.Insert(OnZombieHealthResponse);
    }

    void OnZombieHealthResponse(Object zombie, float health, float maxHealth)
    {
        if (zombie != m_CurrentTarget || !m_ZombieHealthBarRoot || !m_ZombieHealthBarRoot.IsVisible())
            return;

        float healthPercent = 0;
        if (maxHealth > 0)
            healthPercent = (health / maxHealth) * 100;

        if (m_ZombieHealthBar) 
            m_ZombieHealthBar.SetCurrent(healthPercent);

        if (m_ZombieHealthText)
        {
            string hpText = Math.Round(healthPercent).ToString() + "% | " + Math.Round(health).ToString() + " / " + Math.Round(maxHealth).ToString() + " HP";
            m_ZombieHealthText.SetText(hpText);
        }
    }
}

