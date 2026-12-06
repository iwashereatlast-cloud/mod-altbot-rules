/*
 * mod-altbot-rules - AltbotRulesStrategy.cpp
 */

#include "AltbotRulesStrategy.h"
#include "AltbotRulesAction.h"

std::vector<NextAction> AltbotRulesStrategy::getDefaultActions()
{
    return { NextAction("altbot rules", ACTION_NORMAL) };
}

void AltbotRulesStrategy::InitTriggers([[maybe_unused]] std::vector<TriggerNode*>& triggers)
{
}

void AltbotRulesStrategy::InitMultipliers([[maybe_unused]] std::vector<Multiplier*>& multipliers)
{
}
