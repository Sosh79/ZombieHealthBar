enum ZombieHealthRPC
{
    REQUEST = 998273,
    RESPONSE
};


class ZombieHealthEvents
{
    static ref ScriptInvoker OnHealthReceived = new ScriptInvoker();
}

