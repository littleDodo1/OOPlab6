#pragma once
#include "npc.hpp"

class Werewolf: public NPC {
    public: 
        Werewolf(const std::string& name, int x, int y);
        std::string get_type() const override;
        void accept(Visitor& visitor) override;
};