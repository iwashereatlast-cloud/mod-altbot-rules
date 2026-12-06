/*
 * mod-altbot-rules - AltbotRulesAction.cpp
 */

#include "AltbotRulesAction.h"
#include "AltbotRulesGate.h"
#include "PlayerbotAI.h"

bool AltbotRulesAction::isUseful()
{
    return AltbotRulesHasRealPlayerMaster(botAI);
}

bool AltbotRulesAction::Execute([[maybe_unused]] Event event)
{
    if (!AltbotRulesHasRealPlayerMaster(botAI))
        return false;

    return true;
}
