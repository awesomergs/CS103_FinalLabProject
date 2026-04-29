#include "Card.h"

std::string Card::display() const {
    if (color == Color::Wild) return value;
    return colorName(color) + " " + value;
}

bool Card::isPlayable(Color activeColor, const Card* top) const {
    if (color == Color::Wild) return true;
    if (color == activeColor) return true;
    if (value == top->value) return true;
    return false;
}
