modded class ZombieBase
{
    override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
    {
        super.OnRPC(sender, rpc_type, ctx);

        if (rpc_type == ZombieHealthRPC.REQUEST && GetGame().IsServer())
        {
            if (!sender) return;

            PlayerBase player = PlayerBase.Cast(sender.GetPlayer());
            if (!player) return;

            if (vector.DistanceSq(player.GetPosition(), this.GetPosition()) > 3600)
                return;

            if (!IsAlive()) return;

            float health = GetHealth("", "");
            float maxHealth = GetMaxHealth("", "");
            auto params = new Param2<float, float>(health, maxHealth);
            GetGame().RPCSingleParam(this, ZombieHealthRPC.RESPONSE, params, true, sender);
        }
        else if (rpc_type == ZombieHealthRPC.RESPONSE && GetGame().IsClient())
        {
            Param2<float, float> data;
            if (!ctx.Read(data)) return;
            
            // Trigger the global event so Mission layer can see it
            ZombieHealthEvents.OnHealthReceived.Invoke(this, data.param1, data.param2);
        }
    }
}
