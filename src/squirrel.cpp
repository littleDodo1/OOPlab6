#include "../include/squirrel.hpp"
#include "../include/visitor.hpp"

Squirrel::Squirrel(const std::string& name, int x, int y) : NPC(name, x, y) {}
std::string Squirrel::get_type() const {return "Squirrel";}
void Squirrel::accept(Visitor& visitor) {visitor.Visit(*this);}