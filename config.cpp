class CfgPatches {
  class ZombieHealthBar {
    units[] = {};
    weapons[] = {};
    requiredVersion = 0.1;
    requiredAddons[] = {"DZ_Data", "DZ_Scripts", "DZ_Characters"};
  };
};

class CfgMods {
  class ZombieHealthBar {
    dir = "ZombieHealthBar";
    picture = "";
    action = "";
    hideName = 1;
    hidePicture = 1;
    name = "ZombieHealthBar";
    credits = "SOSH79";
    author = "SOSH79";
    authorID = "0";
    version = "1.0";
    extra = 0;
    type = "mod";
    dependencies[] = {"Game", "World", "Mission"};
    class defs {
      class gameScriptModule {
        value = "";
        files[] = {"ZombieHealthBar/scripts/3_Game"};
      };
      class worldScriptModule {
        value = "";
        files[] = {"ZombieHealthBar/scripts/4_World"};
      };
      class missionScriptModule {
        value = "";
        files[] = {"ZombieHealthBar/scripts/5_Mission"};
      };
    };
  };
};
