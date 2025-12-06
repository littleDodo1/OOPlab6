#pragma once
#include "npc.hpp"

class Squirrel: public NPC {
    public: 
        Squirrel(const std::string& name, int x, int y);

        std::string get_type() const override;
        void accept(Visitor& visitor) override;
};