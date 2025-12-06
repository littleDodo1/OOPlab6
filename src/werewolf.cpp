#include "../include/werewolf.hpp"
#include "../include/visitor.hpp"

Werewolf::Werewolf(const std::string& name, int x, int y) : NPC(name, x, y) {}
std::string Werewolf::get_type() const {return "Werewolf";}
void Werewolf::accept(Visitor& visitor) {visitor.Visit(*this);}