/*
 * mod-altbot-rules - AltbotRulesStrategy.h
 *
 * Subclass of mod-playerbots' Strategy base class, defined entirely in this
 * module (zero edits to modules/mod-playerbots).
 */

#ifndef MOD_ALTBOT_RULES_STRATEGY_H
#define MOD_ALTBOT_RULES_STRATEGY_H

#include "Strategy.h"

class PlayerbotAI;

class AltbotRulesStrategy : public Strategy
{
public:
    AltbotRulesStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "altbot rules"; }
    uint32 GetType() const override { return STRATEGY_TYPE_NONCOMBAT; }
    std::vector<NextAction> getDefaultActions() override;
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;
};

#endif
