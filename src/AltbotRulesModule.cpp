/*
 * mod-altbot-rules - AltbotRulesModule.cpp
 *
 * Module glue against STOCK mod-playerbots (no playerbots source edits):
 *  1. WorldScript  - logs "mod-altbot-rules loaded" at worldserver startup.
 *  2. CommandScript - `.altbot list` prints every online bot that currently
 *     has a real player as master, iterating playerbots' own bot registry
 *     (sRandomPlayerbotMgr) and applying the IsRealPlayer(GetMaster()) gate.
 *
 * Registered through the generated module script loader, which calls
 * Addmod_altbot_rulesScripts() (modules/CMakeLists.txt, ConfigureScriptLoader).
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Config.h"
#include "Log.h"
#include "Player.h"

#include "PlayerbotAI.h"
#include "PlayerbotMgr.h"
#include "Playerbots.h"
#include "RandomPlayerbotMgr.h"

#include "AltbotRulesGate.h"

using namespace Acore::ChatCommands;

class AltbotRulesWorldScript : public WorldScript
{
public:
    AltbotRulesWorldScript() : WorldScript("AltbotRulesWorldScript") {}

    void OnStartup() override
    {
        LOG_INFO("module.altbotrules", "mod-altbot-rules loaded");

        if (!sConfigMgr->GetOption<bool>("AltbotRules.Enabled", true))
            LOG_INFO("module.altbotrules", "mod-altbot-rules: AltbotRules.Enabled = 0, module inert");
    }
};

class AltbotRulesCommandScript : public CommandScript
{
public:
    AltbotRulesCommandScript() : CommandScript("AltbotRulesCommandScript") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable altbotTable = {
            { "list", HandleAltbotListCommand, SEC_PLAYER, Console::No },
        };

        static ChatCommandTable commandTable = {
            { "altbot", altbotTable },
        };

        return commandTable;
    }

    static bool HandleAltbotListCommand(ChatHandler* handler, char const* /*args*/)
    {
        if (!sConfigMgr->GetOption<bool>("AltbotRules.Enabled", true))
        {
            handler->PSendSysMessage("mod-altbot-rules is disabled (AltbotRules.Enabled = 0)");
            return true;
        }

        uint32 count = 0;
        for (auto const& [guid, bot] : sRandomPlayerbotMgr.GetAllBots())
        {
            PlayerbotAI* botAI = sPlayerbotsMgr.GetPlayerbotAI(bot);
            if (!AltbotRulesHasRealPlayerMaster(botAI))
                continue;

            handler->PSendSysMessage("|cff00ff00{}|r (guid {})", bot->GetName(), guid.GetCounter());
            ++count;
        }

        handler->PSendSysMessage("{} online bot(s) with a real player master", count);
        return true;
    }
};

void Addmod_altbot_rulesScripts()
{
    new AltbotRulesWorldScript();
    new AltbotRulesCommandScript();
}
